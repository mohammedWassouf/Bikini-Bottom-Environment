#include "Common.h"
#include "Underwater.h"
#include "WorldConfig.h"

static const float TWO_PI = 6.2831853f;

Underwater::Underwater()
{
	time = 0.0f;
}

void Underwater::Update(float dt)
{
	time += dt;
}

static float Lerp(float a, float b, float t)
{
	return a + (b - a) * t;
}

void Underwater::ColorAtHeight(float y, float outColor[3])
{
	// t = 0 at the sand, 1 at the surface
	float t = (y - World::FLOOR_Y) / (World::SURFACE_Y - World::FLOOR_Y);
	if (t < 0.0f) t = 0.0f;
	if (t > 1.0f) t = 1.0f;

	const World::Color3& deep = World::WATER_DEEP;
	const World::Color3& mid  = World::WATER_MID;
	const World::Color3& top  = World::WATER_TOP;

	if (t < 0.6f)
	{
		float k = t / 0.6f;
		outColor[0] = Lerp(deep.r, mid.r, k);
		outColor[1] = Lerp(deep.g, mid.g, k);
		outColor[2] = Lerp(deep.b, mid.b, k);
	}
	else
	{
		float k = (t - 0.6f) / 0.4f;
		outColor[0] = Lerp(mid.r, top.r, k);
		outColor[1] = Lerp(mid.g, top.g, k);
		outColor[2] = Lerp(mid.b, top.b, k);
	}
}

void Underwater::GetClearColor(float outColor[3]) const
{
	ColorAtHeight(World::FLOOR_Y, outColor);
}

// ---------------------------------------------------------------------------
// FOG  (lecture 10)
// ---------------------------------------------------------------------------
void Underwater::ApplyFog(float cameraY)
{
	// The fog colour follows the camera height, but only in the lower part of the
	// water. This way the far sand always fades into the same deep colour that the
	// backdrop has at the sea floor, and no edge can be seen.
	float fogY = cameraY;
	if (fogY > World::FOG_COLOR_MAX_Y) fogY = World::FOG_COLOR_MAX_Y;
	if (fogY < World::FLOOR_Y)         fogY = World::FLOOR_Y;

	float c[3];
	ColorAtHeight(fogY, c);
	GLfloat fogColor[4] = { c[0], c[1], c[2], 1.0f };

	glEnable(GL_FOG);
	glFogi(GL_FOG_MODE, GL_LINEAR);
	glFogfv(GL_FOG_COLOR, fogColor);
	glFogf(GL_FOG_START, World::FOG_START);
	glFogf(GL_FOG_END, World::FOG_END);
	glHint(GL_FOG_HINT, GL_NICEST);
}

// ---------------------------------------------------------------------------
// BACKDROP: gradient walls + surface + sun
// ---------------------------------------------------------------------------
void Underwater::DrawBackdrop(float camX, float camY, float camZ, const float sunDirection[3])
{
	glPushAttrib(GL_ENABLE_BIT | GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT | GL_CURRENT_BIT);

	glDisable(GL_FOG);
	glDisable(GL_LIGHTING);
	glDisable(GL_TEXTURE_2D);
	glDisable(GL_BLEND);
	glDisable(GL_DEPTH_TEST);		// the backdrop is "infinitely far", everything draws over it
	glDepthMask(GL_FALSE);

	// The backdrop follows the camera in X and Z, so we can never walk out of it
	glPushMatrix();
	glTranslatef(camX, 0.0f, camZ);
		DrawWalls();
		DrawSurface(camX, camZ);
	glPopMatrix();

	DrawSun(camX, camY, camZ, sunDirection);

	glPopAttrib();
}

// A big cylinder whose colour goes from deep blue (bottom) to bright (top).
void Underwater::DrawWalls()
{
	const int RINGS = 12;
	const int SEGMENTS = 36;
	float R = World::BACKDROP_RADIUS;
	float height = World::SURFACE_Y - World::FLOOR_Y;

	for (int i = 0; i < RINGS; i++)
	{
		float yLow  = World::FLOOR_Y + height * i / RINGS;
		float yHigh = World::FLOOR_Y + height * (i + 1) / RINGS;

		float cLow[3], cHigh[3];
		ColorAtHeight(yLow, cLow);
		ColorAtHeight(yHigh, cHigh);

		glBegin(GL_QUAD_STRIP);
		for (int s = 0; s <= SEGMENTS; s++)
		{
			float angle = TWO_PI * s / SEGMENTS;
			float px = R * cosf(angle);
			float pz = R * sinf(angle);

			glColor3fv(cLow);   glVertex3f(px, yLow,  pz);
			glColor3fv(cHigh);  glVertex3f(px, yHigh, pz);
		}
		glEnd();
	}
}

// The water surface seen from below: bright, with a slow shimmer.
void Underwater::DrawSurface(float camX, float camZ)
{
	const int RINGS = 6;
	const int SEGMENTS = 36;
	float radius[RINGS + 1] = { 0.0f, 30.0f, 70.0f, 120.0f, 200.0f, 320.0f, World::BACKDROP_RADIUS };

	for (int i = 0; i < RINGS; i++)
	{
		glBegin(GL_QUAD_STRIP);
		for (int s = 0; s <= SEGMENTS; s++)
		{
			float angle = TWO_PI * s / SEGMENTS;

			for (int k = 0; k < 2; k++)
			{
				float r = radius[i + k];
				float px = r * cosf(angle);
				float pz = r * sinf(angle);

				// The shimmer uses WORLD positions, so the ripples stay in place when we move
				float wx = camX + px;
				float wz = camZ + pz;
				float wave = sinf(wx * 0.045f + time * 0.7f) * sinf(wz * 0.040f - time * 0.5f)
						   + 0.5f * sinf((wx + wz) * 0.09f + time * 1.1f);
				float shimmer = wave * 0.045f;

				float red   = World::WATER_TOP.r + shimmer;
				float green = World::WATER_TOP.g + shimmer;
				float blue  = World::WATER_TOP.b + shimmer;
				if (red > 1.0f) red = 1.0f;
				if (green > 1.0f) green = 1.0f;
				if (blue > 1.0f) blue = 1.0f;

				glColor3f(red, green, blue);
				glVertex3f(px, World::SURFACE_Y, pz);
			}
		}
		glEnd();
	}
}

// The sun seen THROUGH the surface: a soft glow with a bright cartoon disc in the middle.
void Underwater::DrawSun(float camX, float camY, float camZ, const float sunDirection[3])
{
	if (sunDirection[1] < 0.05f) return;		// sun is not above us

	// Where does the line from the camera towards the sun cross the surface?
	float t = (World::SURFACE_Y - camY) / sunDirection[1];
	float sx = camX + sunDirection[0] * t;
	float sz = camZ + sunDirection[2] * t;
	float y  = World::SURFACE_Y - 0.1f;

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE);			// additive: adds light

	DrawGlow(sx, y, sz, t * 0.45f, 1.0f, 1.0f, 0.85f, 0.55f, 0.0f);	// big soft halo
	DrawGlow(sx, y, sz, t * 0.10f, 1.0f, 1.0f, 0.90f, 1.0f, 0.9f);	// bright disc
}

void Underwater::DrawGlow(float cx, float y, float cz, float radius,
						  float r, float g, float b, float centerAlpha, float edgeAlpha)
{
	const int SEGMENTS = 32;

	glBegin(GL_TRIANGLE_FAN);
	glColor4f(r, g, b, centerAlpha);
	glVertex3f(cx, y, cz);
	glColor4f(r, g, b, edgeAlpha);
	for (int i = 0; i <= SEGMENTS; i++)
	{
		float angle = TWO_PI * i / SEGMENTS;
		glVertex3f(cx + radius * cosf(angle), y, cz + radius * sinf(angle));
	}
	glEnd();
}
