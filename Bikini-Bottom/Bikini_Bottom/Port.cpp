// [ADDED] Port.cpp - see Port.h
#include "Common.h"
#include "Port.h"
#include "Shapes.h"
#include "WorldConfig.h"


static const float SEA_LEVEL = 1.2f;
static const float DECK_Y    = 2.4f;
static const float DEG       = 57.29578f;
// [CHANGED] the sea now goes as far as the camera can ever see (open sea, not a lake)
static const float SEA_MIN_X  = 112.0f;
static const float SEA_MAX_X  = World::PLAY_HALF_SIZE + World::FOG_END;
static const float SEA_HALF_Z = World::PLAY_HALF_SIZE + World::FOG_END;

// The wooden platforms: { minX, minZ, maxX, maxZ }. Add a row to add a platform.
static const int DECK_COUNT = 3;
static const float DECKS[DECK_COUNT][4] = {
	{ 108, -3, 136,  3 },		// main pier
	{ 118,  3, 122, 14 },		// south finger
	{ 128,-14, 132, -3 }		// north finger
};

float Port::WaveHeight(float x, float z) const
{
	return SEA_LEVEL + 0.25f * sinf(x * 0.5f + time * 2.0f) + 0.15f * sinf(z * 0.7f + time * 1.4f);
}

void Port::DrawOpaque(TextureLibrary& textures)
{
	glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LINE_BIT);
	glEnable(GL_NORMALIZE);		// keeps lighting correct after glScalef

	DrawDecks(textures);
	DrawStall(textures);
	DrawCrane(textures);

	DrawBarrel(textures, 110.0f, DECK_Y,  1.8f, 1.0f);
	DrawBarrel(textures, 111.6f, DECK_Y,  2.0f, 0.8f);
	DrawBarrel(textures, 107.0f, 0.0f,  -14.0f, 1.3f);

	// [CHANGED] boats 1 and 3 (sailing): drawing and collision now share SailPosition()
	for (int b = 0; b < 2; b++)
	{
		float x, z, yaw;
		SailPosition(b, x, z, yaw);
		glPushMatrix();
		glTranslatef(x, WaveHeight(x, z) - 0.5f, z);
		glRotatef(yaw, 0, 1, 0);
		glRotatef(4.0f * sinf(time * (b ? 1.4f : 1.7f)), 1, 0, 0);
		DrawBoat(textures, 8.0f, true);
		glPopMatrix();
	}
	// boat 2: tied next to the pier, only floats
	glPushMatrix();
	glTranslatef(122.0f, WaveHeight(122.0f, -8.0f) - 0.4f, -8.0f);
	glRotatef(3.0f * sinf(time * 1.3f), 1, 0, 0);
	DrawBoat(textures, 7.0f, false);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(129.0f, WaveHeight(129.0f, 9.0f) + 0.8f, 9.0f);
	glRotatef(-60.0f + 10.0f * sinf(time * 0.8f), 0, 1, 0);
	DrawPuffer();
	glPopMatrix();

	glPushMatrix();
	glTranslatef(107.0f, 0.0f, 15.0f);
	glRotatef(-60.0f, 0, 1, 0);
	DrawShell();
	glPopMatrix();

	DrawBuoy(140.0f,  12.0f);
	DrawBuoy(138.0f, -16.0f);
	DrawBuoy(116.0f,  22.0f);
	DrawBuoy(150.0f,   2.0f);
	// rock border around the sea (also hides the edge of the water)

		// [CHANGED] rocks along the shore only, the other sides are open sea
	int i = 0;
	for (float rz = -SEA_HALF_Z; rz <= SEA_HALF_Z; rz += 2.8f, i++){
		if (fabsf(rz) > 4.0f) DrawRock(SEA_MIN_X, rz, 1.8f, i);
		DrawRock(SEA_MAX_X, rz, 2.0f, i + 7);

	}
	for (float rx = SEA_MIN_X; rx <= SEA_MAX_X; rx += 2.8f, i++)
	{
		DrawRock(rx, -SEA_HALF_Z, 2.0f, i);
		DrawRock(rx,  SEA_HALF_Z, 2.0f, i + 3);
	}
	DrawRock(108.0f, 21.0f, 2.6f, 5);
	DrawRock(106.0f, -22.0f, 1.5f, 9);

	glPopAttrib();
}

// Lecture 9 (blending) + lecture 6 (repeating texture)
void Port::DrawWater(TextureLibrary& textures)
{
	const float STEP = 2.0f, TILE = 10.0f;	// [CHANGED] STEP was 1.25f
	glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glDepthMask(GL_FALSE);
	textures.sea.Use();
	glColor4f(0.8f, 0.95f, 1.0f, 0.75f);

	for (float x = SEA_MIN_X; x < SEA_MAX_X; x += STEP)
	{
		glBegin(GL_QUAD_STRIP);
		for (float z = -SEA_HALF_Z; z <= SEA_HALF_Z; z += STEP)
		{
			for (int k = 0; k < 2; k++)
			{
				float px = x + k * STEP;
				// normal from the slope of the wave, so the light moves with it
				glNormal3f(-0.125f * cosf(px * 0.5f + time * 2.0f), 1.0f,
						   -0.105f * cosf(z * 0.7f + time * 1.4f));
				glTexCoord2f(px / TILE + time * 0.03f, z / TILE + time * 0.02f);	// flowing
				glVertex3f(px, WaveHeight(px, z), z);
			}
		}
		glEnd();
	}
	glPopAttrib();
}

static bool OnDeck(float x, float z, int skip)
{
	for (int i = 0; i < DECK_COUNT; i++)
		if (i != skip && x >= DECKS[i][0] - 0.5f && x <= DECKS[i][2] + 0.5f
					  && z >= DECKS[i][1] - 0.5f && z <= DECKS[i][3] + 0.5f)
			return true;
	return false;
}

void Port::DrawDecks(TextureLibrary& textures)
{
	textures.darkWood.Use();
	glColor3f(1.0f, 1.0f, 1.0f);

	// ramp from the road up to the pier
	glBegin(GL_QUADS);
		glNormal3f(-0.43f, 0.9f, 0.0f);
		glTexCoord2f(0, 0); glVertex3f(103.0f, 0.1f, -3.0f);
		glTexCoord2f(0, 2); glVertex3f(103.0f, 0.1f,  3.0f);
		glTexCoord2f(2, 2); glVertex3f(108.0f, DECK_Y, 3.0f);
		glTexCoord2f(2, 0); glVertex3f(108.0f, DECK_Y, -3.0f);
	glEnd();

	for (int d = 0; d < DECK_COUNT; d++)
	{
		float x1 = DECKS[d][0], z1 = DECKS[d][1], x2 = DECKS[d][2], z2 = DECKS[d][3];
		bool alongX = (x2 - x1) > (z2 - z1);
		float length = alongX ? x2 - x1 : z2 - z1;

		// planks (with small gaps between them)
		textures.darkWood.Use();
		glColor3f(1.0f, 1.0f, 1.0f);
		for (float s = 0.0f; s < length - 0.1f; s += 1.0f)
		{
			glPushMatrix();
			if (alongX) { glTranslatef(x1 + s + 0.5f, DECK_Y - 0.3f, (z1 + z2) * 0.5f); Shapes::DrawBox3D(0.9f, 0.3f, z2 - z1); }
			else        { glTranslatef((x1 + x2) * 0.5f, DECK_Y - 0.3f, z1 + s + 0.5f); Shapes::DrawBox3D(x2 - x1, 0.3f, 0.9f); }
			glPopMatrix();
		}

		// posts and hanging ropes on both long sides
		for (int side = 0; side < 2; side++)
			for (float s = 0.0f; s <= length + 0.1f; s += 4.0f)
			{
				float px = alongX ? x1 + s : (side ? x2 : x1);
				float pz = alongX ? (side ? z2 : z1) : z1 + s;
				if (OnDeck(px, pz, d)) continue;		// keep the junctions open

				textures.darkWood.Use();
				glColor3f(0.8f, 0.7f, 0.6f);
				glPushMatrix();
				glTranslatef(px, 0.0f, pz);
				Shapes::DrawCylinder(0.35f, 0.3f, DECK_Y + 1.2f, 8);
				glPopMatrix();

				float nx = alongX ? px + 4.0f : px, nz = alongX ? pz : pz + 4.0f;
				if (s + 4.0f > length + 0.1f || OnDeck((px + nx) / 2, (pz + nz) / 2, d)) continue;
				glDisable(GL_TEXTURE_2D);
				glColor3f(0.75f, 0.6f, 0.35f);
				glLineWidth(3.0f);
				glBegin(GL_LINE_STRIP);
				for (int i = 0; i <= 8; i++)
				{
					float t = i / 8.0f;
					glVertex3f(px + (nx - px) * t, DECK_Y + 1.0f - 2.0f * t * (1.0f - t), pz + (nz - pz) * t);
				}
				glEnd();
			}
	}
	glDisable(GL_TEXTURE_2D);
}

// A wooden boat, bow towards +X
void Port::DrawBoat(TextureLibrary& textures, float length, bool sail)
{
	const int N = 5;
	const float pos[N]  = { -0.5f, -0.3f, 0.0f, 0.3f, 0.5f };	// along the boat
	const float wide[N] = {  0.6f,  0.95f, 1.0f, 0.75f, 0.02f };	// how wide there
	float half = length * 0.2f, h = 1.6f;

	textures.darkWood.Use();
	for (int i = 0; i < N - 1; i++)
	{
		float x1 = pos[i] * length, x2 = pos[i + 1] * length;
		float w1 = wide[i] * half,  w2 = wide[i + 1] * half;

		glBegin(GL_QUADS);
		for (int s = -1; s <= 1; s += 2)		// left and right sides
		{
			glColor3f(1.0f, 1.0f, 1.0f);
			glNormal3f(0.0f, -0.3f, (float)s);
			glTexCoord2f(x1 / 3, 0); glVertex3f(x1, 0, s * w1 * 0.6f);
			glTexCoord2f(x2 / 3, 0); glVertex3f(x2, 0, s * w2 * 0.6f);
			glTexCoord2f(x2 / 3, 1); glVertex3f(x2, h, s * w2);
			glTexCoord2f(x1 / 3, 1); glVertex3f(x1, h, s * w1);
		}
		glColor3f(0.7f, 0.6f, 0.5f);			// floor inside (above the water)
		glNormal3f(0.0f, 1.0f, 0.0f);
		glTexCoord2f(x1 / 3, 0); glVertex3f(x1, 0.95f, -w1 * 0.8f);
		glTexCoord2f(x1 / 3, 1); glVertex3f(x1, 0.95f,  w1 * 0.8f);
		glTexCoord2f(x2 / 3, 1); glVertex3f(x2, 0.95f,  w2 * 0.8f);
		glTexCoord2f(x2 / 3, 0); glVertex3f(x2, 0.95f, -w2 * 0.8f);
		glEnd();
	}

	glColor3f(0.9f, 0.9f, 0.9f);				// back wall
	glBegin(GL_QUADS);
		glNormal3f(-1.0f, 0.0f, 0.0f);
		glTexCoord2f(0, 0); glVertex3f(-length / 2, 0, -half * 0.36f);
		glTexCoord2f(1, 0); glVertex3f(-length / 2, 0,  half * 0.36f);
		glTexCoord2f(1, 1); glVertex3f(-length / 2, h,  half * 0.6f);
		glTexCoord2f(0, 1); glVertex3f(-length / 2, h, -half * 0.6f);
	glEnd();

	if (sail)
	{
		glPushMatrix();
		glTranslatef(0.0f, 0.9f, 0.0f);
		Shapes::DrawCylinder(0.18f, 0.12f, 6.5f, 8);		// mast
		glPopMatrix();

		glDisable(GL_TEXTURE_2D);
		float wind = 0.5f + 0.2f * sinf(time * 3.0f);
		glBegin(GL_TRIANGLES);
			glNormal3f(0.0f, 0.0f, 1.0f);
			glColor3f(0.95f, 0.93f, 0.85f);
			glVertex3f(-0.1f, 7.2f, 0.0f);
			glVertex3f(-3.2f, 2.6f, wind);
			glVertex3f(-0.1f, 2.4f, 0.0f);
			glColor3f(0.85f, 0.2f, 0.2f);					// flag
			glVertex3f(0.0f, 7.9f, 0.0f);
			glVertex3f(-1.4f, 7.6f, wind * 0.6f);
			glVertex3f(0.0f, 7.3f, 0.0f);
		glEnd();
	}
	glDisable(GL_TEXTURE_2D);
}

void Port::DrawBarrel(TextureLibrary& textures, float x, float y, float z, float size)
{
	glPushMatrix();
	glTranslatef(x, y, z);
	glScalef(size, size, size);

	textures.darkWood.Use();
	glColor3f(1.0f, 0.9f, 0.8f);
	Shapes::DrawCylinder(0.65f, 0.85f, 0.8f, 14);		// lower half
	glTranslatef(0.0f, 0.8f, 0.0f);
	Shapes::DrawCylinder(0.85f, 0.65f, 0.8f, 14);		// upper half
	glDisable(GL_TEXTURE_2D);

	glColor3f(0.3f, 0.3f, 0.35f);						// iron ring
	glTranslatef(0.0f, -0.1f, 0.0f);
	Shapes::DrawCylinder(0.88f, 0.88f, 0.2f, 14);
	glPopMatrix();
}

// Barrel-shaped kiosk with a striped awning
void Port::DrawStall(TextureLibrary& textures)
{
	const float X = 107.5f, Z = -9.0f;
	DrawBarrel(textures, X, 0.0f, Z, 2.6f);

	glPushMatrix();
	glTranslatef(X, 4.2f, Z);
	textures.darkWood.Use();
	glColor3f(1.0f, 1.0f, 1.0f);
	for (int i = 0; i < 4; i++)							// four poles
	{
		glPushMatrix();
		glTranslatef((i & 1) ? 1.3f : -1.3f, 0.0f, (i & 2) ? 1.3f : -1.3f);
		Shapes::DrawCylinder(0.12f, 0.12f, 2.2f, 6);
		glPopMatrix();
	}
	glDisable(GL_TEXTURE_2D);

	for (int i = 0; i < 12; i++)						// cone roof, two colours
	{
		float a = i * 0.5236f, b = a + 0.5236f;
		if (i % 2) glColor3f(0.1f, 0.65f, 0.6f); else glColor3f(1.0f, 0.95f, 0.85f);
		glBegin(GL_TRIANGLES);
			glNormal3f(cosf(a + 0.26f), 1.0f, sinf(a + 0.26f));
			glVertex3f(0.0f, 3.8f, 0.0f);
			glVertex3f(2.9f * cosf(b), 2.2f, 2.9f * sinf(b));
			glVertex3f(2.9f * cosf(a), 2.2f, 2.9f * sinf(a));
		glEnd();
	}
	glPopMatrix();
}

// Loading crane at the end of the pier, with a swinging crate
void Port::DrawCrane(TextureLibrary& textures)
{
	glPushMatrix();
	glTranslatef(134.5f, DECK_Y, 0.0f);

	glColor3f(0.3f, 0.45f, 0.65f);
	Shapes::DrawCylinder(0.35f, 0.3f, 7.0f, 8);			// mast
	glPushMatrix();
	glTranslatef(0.0f, 7.0f, 2.0f);
	Shapes::DrawBox3D(0.5f, 0.5f, 5.0f);				// arm
	glPopMatrix();

	glTranslatef(0.0f, 7.0f, 4.0f);						// hanging point
	glRotatef(10.0f * sinf(time * 1.5f), 0, 0, 1);		// swing
	glColor3f(0.2f, 0.2f, 0.2f);
	glBegin(GL_LINES);
		glVertex3f(0.0f, 0.0f, 0.0f);
		glVertex3f(0.0f, -3.0f, 0.0f);
	glEnd();
	textures.darkWood.Use();
	glColor3f(1.0f, 0.85f, 0.6f);
	glTranslatef(0.0f, -4.6f, 0.0f);
	Shapes::DrawBox3D(1.6f, 1.6f, 1.6f);
	glDisable(GL_TEXTURE_2D);
	glPopMatrix();
}

// Pufferfish, face towards +X
void Port::DrawPuffer()
{
	float puff = 1.0f + 0.05f * sinf(time * 2.0f);		// breathing
	glPushMatrix();
	glScalef(puff, puff, puff);

	glColor3f(0.93f, 0.68f, 0.2f);
	Shapes::DrawSphere(2.0f, 20);
	glColor3f(1.0f, 0.93f, 0.75f);						// belly
	glPushMatrix(); glTranslatef(0.15f, -0.45f, 0.0f); Shapes::DrawSphere(1.7f, 20); glPopMatrix();

	glColor3f(0.65f, 0.35f, 0.15f);						// spikes (not on the face)
	for (int lat = -20; lat <= 70; lat += 30)
		for (int lon = 60; lon <= 300; lon += 30)
		{
			glPushMatrix();
			glRotatef((float)lon, 0, 1, 0);
			glRotatef(lat - 90.0f, 0, 0, 1);
			glTranslatef(0.0f, 1.9f, 0.0f);
			Shapes::DrawCylinder(0.16f, 0.0f, 0.55f, 6);
			glPopMatrix();
		}

	for (int s = -1; s <= 1; s += 2)					// eyes
	{
		glPushMatrix();
		glTranslatef(1.6f, 0.6f, s * 0.85f);
		glColor3f(1.0f, 1.0f, 1.0f);  Shapes::DrawSphere(0.55f, 12);
		glTranslatef(0.45f, 0.0f, s * 0.1f);
		glColor3f(0.05f, 0.05f, 0.1f); Shapes::DrawSphere(0.22f, 8);
		glPopMatrix();
	}
	glColor3f(0.9f, 0.4f, 0.4f);						// mouth
	glPushMatrix(); glTranslatef(2.0f, -0.2f, 0.0f); Shapes::DrawSphere(0.3f, 10); glPopMatrix();

	float wag = 0.5f * sinf(time * 5.0f);
	glColor3f(0.9f, 0.5f, 0.15f);
	glBegin(GL_TRIANGLES);
		glNormal3f(0.0f, 0.0f, 1.0f);					// tail
		glVertex3f(-1.9f, 0.0f, 0.0f);
		glVertex3f(-3.3f, 1.0f, wag);
		glVertex3f(-3.3f, -0.8f, wag);
		for (int s = -1; s <= 1; s += 2)				// side fins
		{
			glVertex3f(0.3f, -0.2f, s * 1.95f);
			glVertex3f(-0.9f, 0.4f + wag * 0.4f, s * 2.9f);
			glVertex3f(-0.9f, -0.7f, s * 2.7f);
		}
	glEnd();
	glPopMatrix();
}

// Spiral shell: spheres that grow while turning
void Port::DrawShell()
{
	for (int i = 0; i < 30; i++)
	{
		float a = i * 0.33f, r = 0.2f + i * 0.055f;
		if (i % 4 < 2) glColor3f(0.95f, 0.85f, 0.8f); else glColor3f(0.75f, 0.35f, 0.4f);
		glPushMatrix();
		glTranslatef(cosf(a) * r, 2.4f + sinf(a) * r, 0.0f);
		Shapes::DrawSphere(r * 0.75f, 10);
		glPopMatrix();
	}
}

void Port::DrawRock(float x, float z, float size, int seed)
{
	float k = 0.8f + 0.2f * sinf(seed * 2.3f);			// every rock a bit different
	glColor3f(0.45f * k + 0.1f, 0.45f * k + 0.1f, 0.55f * k + 0.1f);
	glPushMatrix();
	glTranslatef(x, size * 0.3f, z);
	glRotatef(seed * 47.0f, 0, 1, 0);
	glScalef(1.2f, k, 0.9f);
	Shapes::DrawSphere(size, 7);						// few slices = rocky look
	glPopMatrix();
}

void Port::DrawBuoy(float x, float z)
{
	glPushMatrix();
	glTranslatef(x, WaveHeight(x, z), z);
	glRotatef(10.0f * sinf(time * 2.0f + x), 0, 0, 1);
	glColor3f(0.95f, 0.75f, 0.1f);  Shapes::DrawSphere(0.8f, 12);
	glColor3f(0.85f, 0.15f, 0.1f);  Shapes::DrawCylinder(0.5f, 0.0f, 1.8f, 10);
	glPopMatrix();
}
// ===================== [ADDED] COLLISION =====================
// The camera is a small ball. Every object is a sphere or a box that pushes it out.
static const float BODY = 0.6f;		// size of the camera ball

static void PushSphere(float& x, float& y, float& z, float cx, float cy, float cz, float radius)
{
	float dx = x - cx, dy = y - cy, dz = z - cz;
	if (dy < 0.0f && cy < 3.0f) dy = 0.0f;			// never push down into the sand
	float d = sqrtf(dx * dx + dy * dy + dz * dz), min = radius + BODY;
	if (d >= min || d < 0.001f) return;
	float k = min / d;
	x = cx + dx * k;  y = cy + dy * k;  z = cz + dz * k;
}

static void PushBox(float& x, float& y, float& z, float x1, float y1, float z1, float x2, float y2, float z2)
{
	x1 -= BODY; y1 -= BODY; z1 -= BODY;
	x2 += BODY; y2 += BODY; z2 += BODY;
	if (x <= x1 || x >= x2 || y <= y1 || y >= y2 || z <= z1 || z >= z2) return;

	// leave through the nearest face
	float d[6] = { x - x1, x2 - x, y - y1, y2 - y, z - z1, z2 - z };
	int n = 0;
	for (int i = 1; i < 6; i++) if (d[i] < d[n]) n = i;

	if (n == 0) x = x1; else if (n == 1) x = x2;
	else if (n == 2) y = y1; else if (n == 3) y = y2;
	else if (n == 4) z = z1; else z = z2;
}

// Where sailing boat i is now: { centre x, centre z, radius x, radius z, speed, start }
void Port::SailPosition(int i, float& x, float& z, float& yaw) const
{
	static const float P[2][6] = {
		{ 147.0f,   0.0f,  8.0f, 22.0f, 0.25f, 0.0f },
		{ 185.0f, -30.0f, 12.0f, 25.0f, 0.15f, 2.0f }
	};
	float a = time * P[i][4] + P[i][5];
	x = P[i][0] + P[i][2] * cosf(a);
	z = P[i][1] + P[i][3] * sinf(a);
	yaw = atan2f(-P[i][3] * cosf(a), -P[i][2] * sinf(a)) * DEG;
}

// A boat = 3 spheres along its length
static void PushBoat(float& x, float& y, float& z, float bx, float by, float bz, float yaw, float length)
{
	float fx = cosf(yaw / DEG), fz = -sinf(yaw / DEG);		// bow direction
	for (int i = -1; i <= 1; i++)
	{
		float o = i * length * 0.3f;
		PushSphere(x, y, z, bx + fx * o, by + 0.8f, bz + fz * o, length * 0.2f);
	}
}

void Port::Collide(float& x, float& y, float& z) const
{
	// pier and side docks (solid from the sand up to the ropes)
	for (int i = 0; i < DECK_COUNT; i++)
		PushBox(x, y, z, DECKS[i][0], -10.0f, DECKS[i][1], DECKS[i][2], DECK_Y + 1.2f, DECKS[i][3]);

	// ramp: stay above the slope
	if (x > 103.0f && x < 108.0f && fabsf(z) < 3.0f + BODY)
	{
		float floorY = DECK_Y * (x - 103.0f) / 5.0f + BODY;
		if (y < floorY) y = floorY;
	}

	// barrels and stall
	PushBox(x, y, z, 109.15f, DECK_Y, 0.95f, 110.85f, DECK_Y + 1.6f, 2.65f);
	PushBox(x, y, z, 110.9f,  DECK_Y, 1.3f,  112.3f,  DECK_Y + 1.3f, 2.7f);
	PushBox(x, y, z, 105.9f, -10.0f, -15.1f, 108.1f, 2.1f, -12.9f);
	PushBox(x, y, z, 105.1f, -10.0f, -11.4f, 109.9f, 8.0f, -6.6f);

	// crane: mast, arm, swinging crate
	PushBox(x, y, z, 134.15f, DECK_Y, -0.35f, 134.85f, DECK_Y + 7.0f, 0.35f);
	PushBox(x, y, z, 134.25f, DECK_Y + 7.0f, -0.5f, 134.75f, DECK_Y + 7.5f, 4.5f);
	float swing = 10.0f * sinf(time * 1.5f) / DEG;
	PushSphere(x, y, z, 134.5f + 3.8f * sinf(swing), DECK_Y + 7.0f - 3.8f * cosf(swing), 4.0f, 1.1f);

	// sailing boats (hull + mast and sail)
	for (int b = 0; b < 2; b++)
	{
		float bx, bz, yaw;
		SailPosition(b, bx, bz, yaw);
		float by = WaveHeight(bx, bz) - 0.5f;
		PushBoat(x, y, z, bx, by, bz, yaw, 8.0f);
		PushSphere(x, y, z, bx - cosf(yaw / DEG), by + 4.5f, bz + sinf(yaw / DEG), 1.8f);
	}
	PushBoat(x, y, z, 122.0f, WaveHeight(122.0f, -8.0f) - 0.4f, -8.0f, 0.0f, 7.0f);	// moored boat

	// fish and shell
	PushSphere(x, y, z, 129.0f, WaveHeight(129.0f, 9.0f) + 0.8f, 9.0f, 2.4f);
	PushSphere(x, y, z, 107.0f, 2.4f, 15.0f, 2.5f);

	// buoys (same places as in DrawOpaque)
	static const float BUOY[4][2] = { {140, 12}, {138, -16}, {116, 22}, {150, 2} };
	for (int i = 0; i < 4; i++)
		PushSphere(x, y, z, BUOY[i][0], WaveHeight(BUOY[i][0], BUOY[i][1]) + 0.4f, BUOY[i][1], 0.9f);

	// rocks
	for (float rz = -SEA_HALF_Z; rz <= SEA_HALF_Z; rz += 2.8f)
		if (fabsf(rz) > 4.0f) PushSphere(x, y, z, SEA_MIN_X, 0.54f, rz, 1.8f);
	PushSphere(x, y, z, 108.0f, 0.8f, 21.0f, 2.6f);
	PushSphere(x, y, z, 106.0f, 0.45f, -22.0f, 1.5f);

	if (y < 0.8f) y = 0.8f;		// same lowest height as the camera
}