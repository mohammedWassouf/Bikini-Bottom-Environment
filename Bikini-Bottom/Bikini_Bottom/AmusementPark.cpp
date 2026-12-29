// AmusementPark.cpp - see AmusementPark.h
// Drawn with the same hand-built primitives as the restaurant (KrabDetail).
#include "Common.h"
#include "AmusementPark.h"
#include "Shapes.h"
#include "WorldConfig.h"
#include "KrabDetails.h"
#include <cstring>

static const float PARK_X = 0.0f, PARK_Z = 112.0f;	// centre of the park in the world
static const float HALF_W = 42.0f, HALF_D = 28.0f;
static const float PI_F = 3.14159265f;
static const float BODY = 0.6f;						// camera radius (same as the port)
static const float DEG = 57.29578f;

// ===================== palette (close to the restaurant) =====================
static void Paint(float r, float g, float b) { glDisable(GL_TEXTURE_2D); glColor3f(r, g, b); }
static void Teal()     { Paint(0.09f, 0.46f, 0.47f); }
static void DarkTeal() { Paint(0.05f, 0.29f, 0.33f); }
static void Cream()    { Paint(0.97f, 0.90f, 0.70f); }
static void Red()      { Paint(0.72f, 0.13f, 0.12f); }
static void Gold()     { Paint(0.98f, 0.70f, 0.16f); }
static void Wood()     { Paint(0.72f, 0.43f, 0.19f); }
static void DarkWood() { Paint(0.40f, 0.21f, 0.09f); }
static void Coral()    { Paint(0.93f, 0.33f, 0.38f); }

static void Candy(int i)
{
	static const float C[4][3] = {
		{0.80f,0.16f,0.15f}, {0.98f,0.68f,0.14f}, {0.08f,0.58f,0.58f}, {0.55f,0.30f,0.70f} };
	Paint(C[i % 4][0], C[i % 4][1], C[i % 4][2]);
}

// ===================== shorthands =====================
static void Beam(float x1, float y1, float z1, float x2, float y2, float z2, float r)
{
	KrabDetail::Rod(x1, y1, z1, x2, y2, z2, r);
}
static void Ball(float x, float y, float z, float r, int n)
{
	KrabDetail::Sphere(x, y, z, r, r, r, n);
}
static void Box(float x, float y, float z, float w, float h, float d)	// y = bottom
{
	KrabDetail::Box(x, y, z, w, h, d);
}

// A wooden deck made of planks in three tones, with a dark rim
static void Deck(float x, float y, float z, float w, float d, float h)
{
	DarkWood();
	Box(x, y, z, w, h * 0.7f, d);
	int n = (int)(w / 0.9f);
	float step = w / n;
	for (int i = 0; i < n; i++)
	{
		float t = 0.05f * (i % 3);
		Paint(0.66f + t, 0.39f + t, 0.17f + t * 0.5f);
		Box(x - w * 0.5f + step * (i + 0.5f), y + h * 0.7f, z, step - 0.08f, h * 0.3f, d - 0.3f);
	}
}

// A stone footing under a post
static void Footing(float x, float z, float r)
{
	Paint(0.42f, 0.45f, 0.62f);
	KrabDetail::Cylinder(x, 0.0f, z, r * 1.5f, r * 1.2f, 0.35f, 10);
	Paint(0.62f, 0.66f, 0.80f);
	KrabDetail::Cylinder(x, 0.35f, z, r, r * 0.8f, 0.25f, 10);
}

static void Rock(float x, float z, float r, int seed)
{
	float t = 0.03f * (seed % 4);
	Paint(0.40f + t, 0.40f + t, 0.60f + t);
	KrabDetail::Sphere(x, r * 0.35f, z, r * 1.25f, r * 0.8f, r, 8);
	Paint(0.50f + t, 0.50f + t, 0.70f + t);
	KrabDetail::Sphere(x + r * 0.7f, r * 0.2f, z + r * 0.4f, r * 0.6f, r * 0.45f, r * 0.6f, 7);
}

// Striped conical roof with a scalloped edge
static void Canopy(float x, float y, float z, float r, float h, int parts)
{
	for (int i = 0; i < parts; i++)
	{
		float a = i * 2.0f * PI_F / parts, b = (i + 1) * 2.0f * PI_F / parts;
		if (i % 2) Cream(); else Red();
		glBegin(GL_TRIANGLES);
		glNormal3f(cosf((a + b) * 0.5f) * h, r, sinf((a + b) * 0.5f) * h);
		glVertex3f(x, y + h, z);
		glVertex3f(x + r * cosf(b), y, z + r * sinf(b));
		glVertex3f(x + r * cosf(a), y, z + r * sinf(a));
		glEnd();
		Ball(x + r * cosf((a + b) * 0.5f), y, z + r * sinf((a + b) * 0.5f), r * 1.6f / parts, 7);
	}
	Gold();
	Beam(x, y + h - 0.1f, z, x, y + h + r * 0.3f, z, r * 0.035f);
	Ball(x, y + h + r * 0.3f, z, r * 0.11f, 8);
}
// A scallop shell standing on its hinge at (0,0,0), facing -Z
static void Shell(float x, float y, float z, float r)
{
	const int RIBS = 10;
	glPushMatrix();
	glTranslatef(x, y, z);
	glDisable(GL_TEXTURE_2D);
	glBegin(GL_TRIANGLES);
	for (int i = 0; i < RIBS; i++)
	{
		float a = i * PI_F / RIBS, b = (i + 1) * PI_F / RIBS, m = (a + b) * 0.5f;
		if (i % 2) glColor3f(0.95f, 0.80f, 0.70f); else glColor3f(0.94f, 0.90f, 0.78f);
		glNormal3f((i % 2) ? 0.3f : -0.3f, 0.9f, -0.5f);	// tilted up to catch the sun
		glVertex3f(0.0f, 0.0f, -0.25f * r);
		glVertex3f(1.12f * r * cosf(m), 1.12f * r * sinf(m), -0.1f * r);
		glVertex3f(r * cosf(a), r * sinf(a), 0.0f);
		glVertex3f(0.0f, 0.0f, -0.25f * r);
		glVertex3f(r * cosf(b), r * sinf(b), 0.0f);
		glVertex3f(1.12f * r * cosf(m), 1.12f * r * sinf(m), -0.1f * r);
	}
	glEnd();
	Ball(0.0f, 0.0f, -0.2f * r, 0.18f * r, 8);
	glPopMatrix();
}

// A flat five-arm starfish lying in the XZ plane
static void Starfish(float x, float y, float z, float r, float turn)
{
	glDisable(GL_TEXTURE_2D);
	glColor3f(0.88f, 0.50f, 0.28f);
	glNormal3f(0.0f, 1.0f, 0.0f);
	glBegin(GL_TRIANGLE_FAN);
	glVertex3f(x, y + 0.15f * r, z);
	for (int i = 10; i >= 0; i--)
	{
		float a = turn + i * PI_F / 5.0f, d = (i % 2) ? 0.4f * r : r;
		glVertex3f(x + d * cosf(a), y, z + d * sinf(a));
	}
	glEnd();
}

// Push the camera out of a "capsule" (a segment with a radius). a == b gives a sphere.
static void PushCapsule(float p[3], float ax, float ay, float az,
						float bx, float by, float bz, float radius)
{
	float dx = bx - ax, dy = by - ay, dz = bz - az;
	float len2 = dx * dx + dy * dy + dz * dz;
	float t = 0.0f;
	if (len2 > 0.0001f) t = ((p[0] - ax) * dx + (p[1] - ay) * dy + (p[2] - az) * dz) / len2;
	if (t < 0.0f) t = 0.0f;
	if (t > 1.0f) t = 1.0f;

	float cx = ax + dx * t, cy = ay + dy * t, cz = az + dz * t;
	float ox = p[0] - cx, oy = p[1] - cy, oz = p[2] - cz;
	float d = sqrtf(ox * ox + oy * oy + oz * oz), minD = radius + BODY;
	if (d >= minD || d < 0.001f) return;
	float k = minD / d;
	p[0] = cx + ox * k;  p[1] = cy + oy * k;  p[2] = cz + oz * k;
}

static void PushBox(float p[3], float x1, float y1, float z1, float x2, float y2, float z2)
{
	x1 -= BODY; y1 -= BODY; z1 -= BODY;
	x2 += BODY; y2 += BODY; z2 += BODY;
	if (p[0] <= x1 || p[0] >= x2 || p[1] <= y1 || p[1] >= y2 || p[2] <= z1 || p[2] >= z2) return;

	float d[6] = { p[0] - x1, x2 - p[0], p[1] - y1, y2 - p[1], p[2] - z1, z2 - p[2] };
	int n = 0;
	for (int i = 1; i < 6; i++)
		if (i != 2 && d[i] < d[n]) n = i;		// never leave downwards (sand)

	if (n == 0) p[0] = x1;      else if (n == 1) p[0] = x2;
	else if (n == 3) p[1] = y2; else if (n == 4) p[2] = z1;
	else p[2] = z2;
}

// ===================== FERRIS WHEEL =====================
static const float WX = 0.0f, WZ = 13.0f, HUB = 14.0f, RADIUS = 11.0f;
static const int CABINS = 8;

void FerrisWheel::Update(float dt)
{
	angle += 12.0f * dt;
	if (angle >= 360.0f) angle -= 360.0f;
}

void FerrisWheel::CabinPivot(int i, float& x, float& y) const
{
	float a = angle / DEG + i * 2.0f * PI_F / CABINS;
	x = WX + RADIUS * cosf(a);
	y = HUB + RADIUS * sinf(a);
}

void FerrisWheel::Draw(TextureLibrary&) const
{
	Deck(WX, 0.0f, WZ, 17.0f, 7.4f, 0.45f);				// boarding deck and step
	Deck(WX, 0.0f, WZ - 4.2f, 5.0f, 1.0f, 0.25f);
	for (int s = -1; s <= 1; s += 2)						// deck railing
	{
		Cream();
		for (int i = 0; i < 5; i++)
			Beam(WX + s * (3.2f + i * 1.25f), 0.45f, WZ - 3.5f, WX + s * (3.2f + i * 1.25f), 1.5f, WZ - 3.5f, 0.07f);
		Teal();
		Beam(WX + s * 3.2f, 1.5f, WZ - 3.5f, WX + s * 8.2f, 1.5f, WZ - 3.5f, 0.12f);
	}

	// supports: tapered double A-frames with cross bracing
	for (int s = -1; s <= 1; s += 2)
	{
		float z = WZ + s * 2.4f;
		for (int k = -1; k <= 1; k += 2)
		{
			Teal();
			Beam(WX + k * 7.0f, 0.4f, z, WX, HUB, z, 0.42f);
			Cream();
			Ball(WX + k * 3.5f, HUB * 0.5f + 0.2f, z, 0.55f, 10);	// joint
			Footing(WX + k * 7.0f, z, 0.7f);
		}
		DarkTeal();
		Beam(WX - 3.5f, HUB * 0.5f + 0.2f, z, WX + 3.5f, HUB * 0.5f + 0.2f, z, 0.22f);
		Beam(WX - 5.4f, 3.6f, z, WX + 3.5f, HUB * 0.5f, z, 0.11f);
		Beam(WX + 5.4f, 3.6f, z, WX - 3.5f, HUB * 0.5f, z, 0.11f);
	}
	DarkTeal();
	Beam(WX, HUB, WZ - 2.9f, WX, HUB, WZ + 2.9f, 0.45f);

	// ---- turning part ----
	glPushMatrix();
	glTranslatef(WX, HUB, WZ);
	glRotatef(angle, 0.0f, 0.0f, 1.0f);
	for (int s = -1; s <= 1; s += 2)
	{
		float z = s * 1.3f;
		Coral();
		KrabDetail::Torus(0.0f, 0.0f, z, RADIUS, 0.22f, 48);
		Cream();
		KrabDetail::Torus(0.0f, 0.0f, z, RADIUS * 0.6f, 0.12f, 40);
		for (int i = 0; i < CABINS * 2; i++)				// spokes, struts and lights
		{
			float a = i * PI_F / CABINS, b = (i + 1) * PI_F / CABINS;
			Cream();
			if (i % 2 == 0)
				Beam(0.0f, 0.0f, z, RADIUS * cosf(a), RADIUS * sinf(a), z, 0.11f);
			Beam(RADIUS * 0.6f * cosf(a), RADIUS * 0.6f * sinf(a), z,
				 RADIUS * cosf(b), RADIUS * sinf(b), z, 0.05f);
			glPushAttrib(GL_ENABLE_BIT);
			glDisable(GL_LIGHTING);
			glColor3f(1.0f, (i % 2) ? 0.92f : 0.75f, 0.35f);
			Ball(RADIUS * cosf(a + 0.19f), RADIUS * sinf(a + 0.19f), z + s * 0.22f, 0.17f, 6);
			glPopAttrib();
		}
		Gold();											// hub discs and bolts
		KrabDetail::Torus(0.0f, 0.0f, s * 1.5f, 1.25f, 0.22f, 24);
		Red();
		Beam(0.0f, 0.0f, s * 1.3f, 0.0f, 0.0f, s * 1.75f, 1.1f);
		Cream();
		for (int i = 0; i < 8; i++)
			Ball(0.75f * cosf(i * PI_F / 4), 0.75f * sinf(i * PI_F / 4), s * 1.8f, 0.13f, 6);
	}
	DarkTeal();
	for (int i = 0; i < CABINS; i++)
	{
		float a = i * 2.0f * PI_F / CABINS;
		Beam(RADIUS * cosf(a), RADIUS * sinf(a), -1.5f, RADIUS * cosf(a), RADIUS * sinf(a), 1.5f, 0.16f);
	}
	glPopMatrix();
	Gold();
	for (int s = -1; s <= 1; s += 2)
		Ball(WX, HUB, WZ + s * 2.95f, 0.65f, 12);

	// ---- cabins: placed without rotation, so they always hang upright ----
	for (int i = 0; i < CABINS; i++)
	{
		float x, y;
		CabinPivot(i, x, y);
		Cream();
		Beam(x, y, WZ, x, y - 0.45f, WZ, 0.09f);
		DarkWood();
		Box(x, y - 2.55f, WZ, 2.0f, 0.2f, 1.7f);			// floor
		Candy(i);
		Box(x, y - 2.35f, WZ - 0.82f, 2.1f, 0.8f, 0.14f);	// walls
		Box(x, y - 2.35f, WZ + 0.82f, 2.1f, 0.8f, 0.14f);
		Box(x - 1.0f, y - 2.35f, WZ, 0.14f, 0.8f, 1.7f);
		Box(x + 1.0f, y - 2.35f, WZ, 0.14f, 0.8f, 1.7f);
		Cream();											// trim, door and posts
		Box(x, y - 1.55f, WZ - 0.84f, 2.25f, 0.13f, 0.18f);
		Box(x, y - 1.55f, WZ + 0.84f, 2.25f, 0.13f, 0.18f);
		Box(x - 0.32f, y - 2.3f, WZ - 0.91f, 0.07f, 0.75f, 0.04f);
		Box(x + 0.32f, y - 2.3f, WZ - 0.91f, 0.07f, 0.75f, 0.04f);
		for (int c = 0; c < 4; c++)
		{
			float px = x + ((c & 1) ? 0.95f : -0.95f), pz = WZ + ((c & 2) ? 0.78f : -0.78f);
			Beam(px, y - 1.5f, pz, px, y - 0.75f, pz, 0.06f);
		}
		Wood();
		Box(x, y - 2.0f, WZ + 0.45f, 1.7f, 0.15f, 0.5f);	// seat
		Canopy(x, y - 0.75f, WZ, 1.35f, 0.6f, 10);
	}
}

void FerrisWheel::Collide(float p[3]) const
{
	PushBox(p, WX - 8.0f, -5.0f, WZ - 3.5f, WX + 8.0f, 0.4f, WZ + 3.5f);
	for (int s = -1; s <= 1; s += 2)
	{
		float z = WZ + s * 2.4f;
		PushCapsule(p, WX - 7.0f, 0.0f, z, WX, HUB, z, 0.4f);
		PushCapsule(p, WX + 7.0f, 0.0f, z, WX, HUB, z, 0.4f);
	}
	PushCapsule(p, WX, HUB, WZ - 2.9f, WX, HUB, WZ + 2.9f, 0.8f);
	for (int i = 0; i < CABINS; i++)
	{
		float x, y;
		CabinPivot(i, x, y);
		PushCapsule(p, x, y - 1.9f, WZ, x, y - 0.8f, WZ, 1.3f);
	}
}

// ===================== SWINGS =====================
static const float SX = -25.0f, SZ = -2.0f, BAR_Y = 8.0f, ROPE = 6.5f;
static const float SWING_AMPLITUDE = 0.55f;		// radians

SwingSet::SwingSet()
{
	angle[0] = SWING_AMPLITUDE;  angle[1] = -0.35f;  angle[2] = 0.15f;
	speed[0] = 0.0f;             speed[1] = 0.6f;    speed[2] = -0.6f;
}

void SwingSet::Update(float dt)
{
	const float G = 9.8f;
	const float target = G / ROPE * (1.0f - cosf(SWING_AMPLITUDE));
	for (int i = 0; i < 3; i++)
	{
		speed[i] -= G / ROPE * sinf(angle[i]) * dt;
		// friction of the water and a small motor keep the energy near the target
		float energy = 0.5f * speed[i] * speed[i] + G / ROPE * (1.0f - cosf(angle[i]));
		speed[i] *= 1.0f + (energy < target ? 0.25f : -0.25f) * dt;
		angle[i] += speed[i] * dt;
		if (angle[i] >  1.0f) { angle[i] =  1.0f; speed[i] = 0.0f; }
		if (angle[i] < -1.0f) { angle[i] = -1.0f; speed[i] = 0.0f; }
	}
}

void SwingSet::Draw(TextureLibrary&) const
{
	for (int s = -1; s <= 1; s += 2)						// wooden A-frames
	{
		float x = SX + s * 7.0f;
		for (int k = -1; k <= 1; k += 2)
		{
			Wood();
			Beam(x, 0.3f, SZ + k * 3.5f, x, BAR_Y, SZ, 0.36f);
			Gold();
			Beam(x, 1.4f, SZ + k * 2.98f, x, 1.8f, SZ + k * 2.75f, 0.44f);	// bands
			Footing(x, SZ + k * 3.5f, 0.55f);
		}
		DarkWood();
		Beam(x, 3.2f, SZ - 2.15f, x, 3.2f, SZ + 2.15f, 0.2f);
		Red();
		Ball(x, BAR_Y, SZ, 0.65f, 12);
		Shell(x, BAR_Y + 0.55f, SZ, 0.85f);
	}
	Teal();
	Beam(SX - 7.6f, BAR_Y, SZ, SX + 7.6f, BAR_Y, SZ, 0.3f);
	Gold();
	for (int s = -1; s <= 1; s += 2)
		Ball(SX + s * 7.75f, BAR_Y, SZ, 0.4f, 10);

	for (int i = 0; i < 3; i++)
	{
		glPushMatrix();
		glTranslatef(SX + (i - 1) * 4.0f, BAR_Y, SZ);
		Cream();											// collars on the bar
		for (int s = -1; s <= 1; s += 2)
			KrabDetail::Cylinder(s * 0.9f, -0.4f, 0.0f, 0.13f, 0.13f, 0.8f, 8);
		glRotatef(angle[i] * DEG, 1.0f, 0.0f, 0.0f);
		for (int s = -1; s <= 1; s += 2)					// chains made of links
		{
			Paint(0.70f, 0.76f, 0.80f);
			Beam(s * 0.9f, -0.3f, 0.0f, s * 0.9f, -ROPE, 0.0f, 0.045f);
			for (int k = 1; k < 16; k++)
				KrabDetail::Sphere(s * 0.9f, -0.3f - k * 0.38f, 0.0f,
					(k % 2) ? 0.14f : 0.07f, 0.17f, (k % 2) ? 0.07f : 0.14f, 6);
		}
		for (int k = -1; k <= 1; k++)						// slatted seat
		{
			Wood();
			Box(0.0f, -ROPE - 0.2f, k * 0.36f, 2.1f, 0.18f, 0.3f);
		}
		Candy(i);
		Box(-1.08f, -ROPE - 0.25f, 0.0f, 0.18f, 0.3f, 1.15f);
		Box( 1.08f, -ROPE - 0.25f, 0.0f, 0.18f, 0.3f, 1.15f);
		Box(0.0f, -ROPE + 0.45f, 0.52f, 2.1f, 0.4f, 0.12f);	// back rest
		for (int s = -1; s <= 1; s += 2)
			Beam(s * 0.9f, -ROPE, 0.52f, s * 0.9f, -ROPE + 0.6f, 0.52f, 0.07f);
		glPopMatrix();
	}
}

void SwingSet::Collide(float p[3])
{
	for (int s = -1; s <= 1; s += 2)
	{
		float x = SX + s * 7.0f;
		PushCapsule(p, x, 0.0f, SZ - 3.5f, x, BAR_Y, SZ, 0.3f);
		PushCapsule(p, x, 0.0f, SZ + 3.5f, x, BAR_Y, SZ, 0.3f);
	}
	PushCapsule(p, SX - 7.0f, BAR_Y, SZ, SX + 7.0f, BAR_Y, SZ, 0.3f);

	for (int i = 0; i < 3; i++)
	{
		float x = SX + (i - 1) * 4.0f;
		// rotation about +X moves a hanging point towards -Z
		float y = BAR_Y - ROPE * cosf(angle[i]), z = SZ - ROPE * sinf(angle[i]);
		float oldZ = p[2];
		PushCapsule(p, x - 0.8f, y, z, x + 0.8f, y, z, 0.5f);
		float moved = p[2] - oldZ;
		if (moved > 0.0001f && speed[i] > -1.0f) speed[i] -= 0.15f;
		if (moved < -0.0001f && speed[i] < 1.0f) speed[i] += 0.15f;
	}
}

// ===================== WATER SLIDE =====================
static const float LX = 25.0f, TOWER_Z = -14.0f, TOP_Y = 9.0f;
static const int SLIDE_STEPS = 40;

// t = 0 at the top of the tower, t = 1 above the pool
void WaterSlide::PathPoint(float t, float& x, float& y, float& z) const
{
	x = LX + 4.0f * sinf(t * 2.0f * PI_F);
	y = TOP_Y - (TOP_Y - 1.6f) * t * t * (3.0f - 2.0f * t);
	z = TOWER_Z + 2.0f + 22.0f * t;
}

// One ribbon along the path. (u, v) = sideways offset and height of each edge.
void WaterSlide::Strip(float u1, float v1, float u2, float v2) const
{
	float len = sqrtf((u2 - u1) * (u2 - u1) + (v2 - v1) * (v2 - v1));
	float nu = -(v2 - v1) / len, nv = (u2 - u1) / len;
	glBegin(GL_QUAD_STRIP);
	for (int i = 0; i <= SLIDE_STEPS; i++)
	{
		float x, y, z;
		PathPoint(i / (float)SLIDE_STEPS, x, y, z);
		glNormal3f(nu, nv, 0.0f);
		glVertex3f(x + u1, y + v1, z);
		glVertex3f(x + u2, y + v2, z);
	}
	glEnd();
}

void WaterSlide::Draw(TextureLibrary&) const
{
	// ---- tower: footings, braced posts, plank deck, railing, roof ----
	for (int c = 0; c < 4; c++)
	{
		float x = LX + ((c & 1) ? 1.9f : -1.9f), z = TOWER_Z + ((c & 2) ? 1.9f : -1.9f);
		Wood();
		Beam(x, 0.3f, z, x, TOP_Y + 3.1f, z, 0.28f);
		Gold();
		Beam(x, TOP_Y - 0.9f, z, x, TOP_Y - 0.6f, z, 0.36f);
		Footing(x, z, 0.45f);
	}
	DarkWood();
	for (int s = -1; s <= 1; s += 2)
	{
		float x = LX + s * 1.9f;
		Beam(x, 0.8f, TOWER_Z - 1.9f, x, TOP_Y - 1.0f, TOWER_Z + 1.9f, 0.12f);
		Beam(x, 0.8f, TOWER_Z + 1.9f, x, TOP_Y - 1.0f, TOWER_Z - 1.9f, 0.12f);
		Beam(LX - 1.9f, 4.4f, TOWER_Z + s * 1.9f, LX + 1.9f, 4.4f, TOWER_Z + s * 1.9f, 0.14f);
	}
	Deck(LX, TOP_Y - 0.5f, TOWER_Z, 4.8f, 4.8f, 0.4f);
	for (int s = -1; s <= 1; s += 2)						// side railings with balusters
	{
		float x = LX + s * 2.15f;
		Cream();
		for (int i = 0; i <= 5; i++)
			Beam(x, TOP_Y - 0.1f, TOWER_Z - 2.0f + i * 0.8f, x, TOP_Y + 1.1f, TOWER_Z - 2.0f + i * 0.8f, 0.07f);
		Teal();
		Beam(x, TOP_Y + 1.1f, TOWER_Z - 2.1f, x, TOP_Y + 1.1f, TOWER_Z + 2.1f, 0.13f);
	}
	Canopy(LX, TOP_Y + 3.1f, TOWER_Z, 3.7f, 2.4f, 16);
	Teal();
	Box(LX + 0.6f, TOP_Y + 6.4f, TOWER_Z, 1.2f, 0.55f, 0.06f);	// flag

	// ---- stairs with side boards and hand rails ----
	for (int i = 0; i < 9; i++)
	{
		float z = TOWER_Z - 8.0f + i * 0.7f;
		Wood();
		Box(LX, i + 0.6f, z, 2.7f, 0.25f, 0.85f);
		Cream();
		Box(LX, i + 0.85f, z - 0.36f, 2.7f, 0.06f, 0.12f);
	}
	for (int s = -1; s <= 1; s += 2)
	{
		float x = LX + s * 1.5f;
		DarkWood();
		Beam(x, 0.4f, TOWER_Z - 8.3f, x, 9.1f, TOWER_Z - 2.2f, 0.22f);
		Cream();
		for (int i = 0; i < 9; i += 2)
			Beam(x, i + 0.8f, TOWER_Z - 8.0f + i * 0.7f, x, i + 2.3f, TOWER_Z - 8.0f + i * 0.7f, 0.08f);
		Teal();
		Beam(x, 2.3f, TOWER_Z - 8.0f, x, 10.3f, TOWER_Z - 2.4f, 0.13f);
		Footing(x, TOWER_Z - 8.3f, 0.3f);
	}

	// ---- chute: bed, walls, rounded rims and joint ribs ----
	Paint(0.20f, 0.72f, 0.78f);
	Strip(1.2f, 0.0f, -1.2f, 0.0f);
	Gold();
	Strip(-1.2f, 0.0f, -1.6f, 0.9f);
	Strip( 1.6f, 0.9f,  1.2f, 0.0f);
	float px, py, pz;
	PathPoint(0.0f, px, py, pz);
	for (int i = 1; i <= 24; i++)
	{
		float x, y, z;
		PathPoint(i / 24.0f, x, y, z);
		Red();
		for (int s = -1; s <= 1; s += 2)
			Beam(px + s * 1.62f, py + 0.92f, pz, x + s * 1.62f, y + 0.92f, z, 0.18f);
		if (i % 4 == 0)
		{
			Cream();
			Beam(x - 1.65f, y + 0.9f, z, x - 1.2f, y - 0.08f, z, 0.13f);
			Beam(x - 1.2f, y - 0.08f, z, x + 1.2f, y - 0.08f, z, 0.13f);
			Beam(x + 1.2f, y - 0.08f, z, x + 1.65f, y + 0.9f, z, 0.13f);
		}
		px = x;  py = y;  pz = z;
	}
	for (int i = 1; i <= 3; i++)							// forked supports
	{
		float x, y, z;
		PathPoint(i * 0.25f, x, y, z);
		Teal();
		Beam(x, 0.3f, z, x, y - 0.9f, z, 0.26f);
		Beam(x, y - 0.9f, z, x - 1.0f, y - 0.1f, z, 0.16f);
		Beam(x, y - 0.9f, z, x + 1.0f, y - 0.1f, z, 0.16f);
		Footing(x, z, 0.4f);
	}

	// ---- pool: tiled floor and a rim of stone blocks ----
	for (int i = 0; i < 8; i++)
		for (int j = 0; j < 7; j++)
		{
			if ((i + j) % 2) Paint(0.10f, 0.52f, 0.66f); else Paint(0.16f, 0.66f, 0.76f);
			Box(LX - 5.25f + i * 1.5f, 0.02f, 8.75f + j * 1.42f, 1.48f, 0.1f, 1.4f);
		}
	for (int side = 0; side < 4; side++)
	{
		bool alongX = side < 2;
		int n = alongX ? 8 : 7;
		float len = alongX ? 12.6f : 9.4f;
		for (int i = 0; i < n; i++)
		{
			float o = -len * 0.5f + (i + 0.5f) * len / n;
			float x = alongX ? LX + o : LX + ((side == 2) ? -6.0f : 6.0f);
			float z = alongX ? ((side == 0) ? 8.0f : 18.0f) : 13.0f + o;
			float t = 0.05f * (i % 3);
			Paint(0.46f + t, 0.52f + t, 0.72f + t);
			Box(x, 0.0f, z, alongX ? len / n - 0.08f : 0.7f, 1.05f, alongX ? 0.7f : len / n - 0.08f);
			Cream();
			Box(x, 1.05f, z, alongX ? len / n - 0.04f : 0.95f, 0.2f, alongX ? 0.95f : len / n - 0.04f);
		}
	}
	Paint(0.80f, 0.86f, 0.90f);								// pool ladder
	for (int s = -1; s <= 1; s += 2)
	{
		Beam(LX + 6.6f, 0.0f, 13.0f + s * 0.6f, LX + 6.6f, 2.1f, 13.0f + s * 0.6f, 0.09f);
		Beam(LX + 6.6f, 2.1f, 13.0f + s * 0.6f, LX + 5.6f, 2.1f, 13.0f + s * 0.6f, 0.09f);
	}
	for (int i = 1; i < 4; i++)
		Beam(LX + 6.6f, i * 0.4f, 12.4f, LX + 6.6f, i * 0.4f, 13.6f, 0.06f);

	// ---- ring float riding the slide ----
	float k = fmodf(time, 5.0f) / 3.5f;
	float x, y, z;
	if (k < 1.0f) PathPoint(k * k, x, y, z);
	else { PathPoint(1.0f, x, y, z); y = 1.2f + 0.15f * sinf(time * 4.0f); z += (k - 1.0f) * 6.0f; }
	glPushMatrix();
	glTranslatef(x, y + 0.4f, z);
	glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
	Red();
	KrabDetail::Torus(0.0f, 0.0f, 0.0f, 0.7f, 0.3f, 24);
	Cream();
	for (int i = 0; i < 4; i++)
		Ball(0.7f * cosf(i * PI_F / 2), 0.7f * sinf(i * PI_F / 2), 0.0f, 0.34f, 8);
	glPopMatrix();
}

void WaterSlide::DrawWater() const
{
	// flowing water inside the chute: moving light and dark bands
	glBegin(GL_QUAD_STRIP);
	for (int i = 0; i <= SLIDE_STEPS; i++)
	{
		float x, y, z;
		PathPoint(i / (float)SLIDE_STEPS, x, y, z);
		float wave = 0.5f + 0.5f * sinf(i * 1.1f - time * 9.0f);
		glColor4f(0.45f + 0.4f * wave, 0.85f, 1.0f, 0.45f + 0.25f * wave);
		glNormal3f(0.0f, 1.0f, 0.0f);
		glVertex3f(x + 1.25f, y + 0.25f, z);
		glVertex3f(x - 1.25f, y + 0.25f, z);
	}
	glEnd();

	glColor4f(0.3f, 0.75f, 0.95f, 0.55f);
	float level = 0.9f + 0.08f * sinf(time * 2.0f);
	glNormal3f(0.0f, 1.0f, 0.0f);
	glBegin(GL_QUADS);
		glVertex3f(LX - 5.7f, level,  8.3f);
		glVertex3f(LX - 5.7f, level, 17.7f);
		glVertex3f(LX + 5.7f, level, 17.7f);
		glVertex3f(LX + 5.7f, level,  8.3f);
	glEnd();
}

void WaterSlide::Collide(float p[3]) const
{
	PushBox(p, LX - 2.1f, -5.0f, TOWER_Z - 2.1f, LX + 2.1f, TOP_Y - 0.1f, TOWER_Z + 2.1f);
	for (int i = 0; i < 9; i++)
	{
		float z = TOWER_Z - 8.0f + i * 0.7f;
		PushBox(p, LX - 1.5f, -5.0f, z - 0.4f, LX + 1.5f, i + 1.0f, z + 0.4f);
	}
	float px, py, pz;
	PathPoint(0.0f, px, py, pz);
	for (int i = 1; i <= 20; i++)
	{
		float x, y, z;
		PathPoint(i / 20.0f, x, y, z);
		PushCapsule(p, px, py, pz, x, y, z, 1.3f);
		px = x;  py = y;  pz = z;
	}
	PushBox(p, LX - 6.3f, -5.0f,  7.7f, LX + 6.3f, 1.2f, 18.3f);
}

// ===================== CORAL REEF =====================
// { x, z, size, type }  type: 0 branching, 1 brain, 2 tubes, 3 fan
static const float CORALS[][4] = {
	{-37,22,1.5f,0}, {-31,24,1.2f,2}, {-25,21,1.4f,1}, {-19,24,1.6f,3}, {-13,22,1.0f,0},
	{ -7,24,1.3f,2}, {  0,22,1.7f,0}, {  7,24,1.2f,1}, { 13,22,1.5f,3}, { 37,22,1.5f,0},
	{ 37,13,1.1f,2}, { 36, 3,1.3f,1}, { 37,-8,1.2f,3}, { 36,-20,1.4f,0}, {-37,12,1.3f,2},
	{-36, 1,1.5f,3}, {-37,-10,1.1f,1}, {-35,-21,1.5f,0}, {-22,17,0.9f,2}, {-14,-23,1.0f,1},
	{ 13,-23,1.0f,2} };
static const int CORAL_COUNT = sizeof(CORALS) / sizeof(CORALS[0]);

// Fractal branch: each one grows three smaller ones
static void Branch(float length, float radius, int depth, float r, float g, float b)
{
	Shapes::DrawCylinder(radius, radius * 0.7f, length, 7);
	glPushMatrix();
	glTranslatef(0.0f, length, 0.0f);
	if (depth == 0)
	{
		glColor3f(r * 0.5f + 0.5f, g * 0.5f + 0.4f, b * 0.5f + 0.35f);	// pale tips
		Shapes::DrawSphere(radius * 1.4f, 7);
		glColor3f(r, g, b);
	}
	else
		for (int i = 0; i < 3; i++)
		{
			glPushMatrix();
			glRotatef(i * 120.0f + depth * 40.0f, 0.0f, 1.0f, 0.0f);
			glRotatef(35.0f, 0.0f, 0.0f, 1.0f);
			Branch(length * 0.75f, radius * 0.7f, depth - 1, r, g, b);
			glPopMatrix();
		}
	glPopMatrix();
}

void CoralReef::Build()
{
	list = glGenLists(1);
	glNewList(list, GL_COMPILE);
	for (int c = 0; c < CORAL_COUNT; c++)
	{
		float s = CORALS[c][2];
		int type = (int)CORALS[c][3];
		glPushMatrix();
		glTranslatef(CORALS[c][0], 0.0f, CORALS[c][1]);
		glScalef(s, s, s);
		glRotatef(c * 37.0f, 0.0f, 1.0f, 0.0f);

		glColor3f(0.42f, 0.40f, 0.68f);					// rock base
		glPushMatrix(); glScalef(1.5f, 0.45f, 1.3f); Shapes::DrawSphere(1.2f, 8); glPopMatrix();

		if (type == 0)
		{
			float r = 0.95f, g = (c % 2) ? 0.18f : 0.48f, b = (c % 2) ? 0.48f : 0.12f;
			glColor3f(r, g, b);
			Branch(1.6f, 0.35f, 3, r, g, b);
		}
		else if (type == 1)
		{
			glColor3f(1.0f, 0.55f, 0.20f);
			Ball(0.0f, 1.0f, 0.0f, 1.3f, 16);
			glColor3f(0.85f, 0.32f, 0.12f);
			for (int i = 0; i < 4; i++)					// grooves
			{
				glPushMatrix();
				glTranslatef(0.0f, 1.0f, 0.0f);
				glRotatef(i * 45.0f, 0.0f, 1.0f, 0.0f);
				for (int j = 0; j < 16; j++)
				{
					float a = j * PI_F / 8, b = (j + 1) * PI_F / 8;
					Beam(1.3f * cosf(a), 1.3f * sinf(a), 0.0f, 1.3f * cosf(b), 1.3f * sinf(b), 0.0f, 0.07f);
				}
				glPopMatrix();
			}
		}
		else if (type == 2)
		{
			for (int i = 0; i < 6; i++)
			{
				float a = i * 1.05f, h = 1.4f + (i % 3) * 0.7f;
				float x = 0.8f * cosf(a), z = 0.8f * sinf(a);
				glColor3f(0.66f, 0.26f, 0.92f);
				Beam(x * 0.5f, 0.0f, z * 0.5f, x, h, z, 0.28f);
				glColor3f(1.0f, 0.85f, 0.20f);
				Ball(x, h, z, 0.34f, 8);
			}
		}
		else
		{
			glColor3f(0.92f, 0.28f, 0.72f);
			Beam(0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.2f);
			for (int i = 0; i <= 10; i++)
			{
				float a = 0.2f + i * (PI_F - 0.4f) / 10;
				float x = 2.2f * cosf(a), y = 1.0f + 2.2f * sinf(a);
				Beam(0.0f, 1.0f, 0.0f, x, y, 0.0f, 0.1f);
				Ball(x, y, 0.0f, 0.22f, 6);
			}
		}
		glPopMatrix();
	}
	static const float ROCKS[][3] = {		// { x, z, radius }
		{-34,18,0.8f}, {-16,25,0.6f}, {4,25,0.7f}, {18,24,0.9f}, {34,19,0.6f},
		{34,-14,0.8f}, {-33,-16,0.7f}, {-10,-24,0.45f}, {20,-25,0.6f}, {-15,9,0.4f} };
	for (int i = 0; i < 10; i++)
	{
		float r = ROCKS[i][2];
		glColor3f(0.45f + 0.02f * (i % 3), 0.43f, 0.66f);
		glPushMatrix();
		glTranslatef(ROCKS[i][0], 0.3f * r, ROCKS[i][1]);
		glRotatef(i * 47.0f, 0.0f, 1.0f, 0.0f);
		glScalef(1.3f, 0.7f, 1.0f);
		Shapes::DrawSphere(r, 7);			// few slices = rocky look (like the port)
		glPopMatrix();
	}
	// anemones: a short trunk crowned with curved tentacles
	static const float ANEMONES[][2] = { {-30,19}, {30,18}, {-31,-23}, {31,-23}, {17,3}, {-12,19} };
	for (int k = 0; k < 6; k++)
	{
		float x = ANEMONES[k][0], z = ANEMONES[k][1];
		if (k % 2) glColor3f(0.90f, 0.30f, 0.62f); else glColor3f(0.62f, 0.34f, 0.82f);
		KrabDetail::Cylinder(x, 0.0f, z, 0.75f, 0.5f, 1.0f, 10);
		for (int i = 0; i < 14; i++)
		{
			float a = i * 2.0f * PI_F / 14, r = (i % 2) ? 1.2f : 0.8f;
			float mx = x + r * 0.7f * cosf(a), mz = z + r * 0.7f * sinf(a);
			if (k % 2) glColor3f(0.96f, 0.45f, 0.72f); else glColor3f(0.74f, 0.50f, 0.92f);
			Beam(x + 0.3f * cosf(a), 0.9f, z + 0.3f * sinf(a), mx, 1.7f, mz, 0.12f);
			Beam(mx, 1.7f, mz, x + r * cosf(a), 2.1f, z + r * sinf(a), 0.09f);
			glColor3f(1.0f, 0.88f, 0.55f);
			Ball(x + r * cosf(a), 2.1f, z + r * sinf(a), 0.14f, 6);
		}
	}
	glEndList();
}

void CoralReef::Draw() const
{
	glDisable(GL_TEXTURE_2D);
	glCallList(list);

	// swaying seaweed between the corals (animated, so not in the list)
	for (int c = 0; c < CORAL_COUNT; c += 2)
	{
		float inward = (CORALS[c][0] > 0.0f) ? -2.2f : 2.2f;
		for (int blade = 0; blade < 2; blade++)
		{
			float x = CORALS[c][0] + inward + blade * 0.55f, z = CORALS[c][1] + blade * 0.3f;
			glColor3f(0.12f, 0.70f - 0.15f * blade, 0.28f);
			glBegin(GL_QUAD_STRIP);
			glNormal3f(0.0f, 0.5f, -0.85f);
			for (int i = 0; i <= 8; i++)
			{
				float h = i * (0.5f - 0.12f * blade);
				float sway = 0.09f * i * sinf(time * 1.6f + i * 0.5f + c + blade);
				float w = 0.25f * (1.0f - i / 9.0f);
				glVertex3f(x + sway - w, h, z);
				glVertex3f(x + sway + w, h, z);
			}
			glEnd();
		}
	}
}

// A few small transparent bubbles rising from the reef (blending is already on)
void CoralReef::DrawBubbles() const
{
	glColor4f(0.85f, 0.97f, 1.0f, 0.35f);
	for (int c = 1; c < CORAL_COUNT; c += 4)
		for (int i = 0; i < 3; i++)
		{
			float h = fmodf(time * 1.2f + i * 3.0f + c, 9.0f);
			Ball(CORALS[c][0] + 0.3f * sinf(time * 2.0f + i), 2.0f + h, CORALS[c][1], 0.14f + 0.04f * i, 8);
		}
}

void CoralReef::Collide(float p[3]) const
{
	for (int c = 0; c < CORAL_COUNT; c++)
	{
		float s = CORALS[c][2];
		PushCapsule(p, CORALS[c][0], 0.0f, CORALS[c][1], CORALS[c][0], 2.2f * s, CORALS[c][1], 1.4f * s);
	}
}

// ===================== GATE AND SIGN =====================
static const float GATE_Z = -HALF_D, GATE_HALF = 6.0f;

void ParkGate::Update(float dt, float px, float pz)
{
	bool near_ = fabsf(px) < 12.0f && fabsf(pz - GATE_Z) < 14.0f;
	open += (near_ ? 0.8f : -0.8f) * dt;
	if (open > 1.0f) open = 1.0f;
	if (open < 0.0f) open = 0.0f;
}

// Points of one coral trunk of the arch: up the side, then curving to the middle
static void ArchPoint(int s, float t, float& x, float& y)
{
	x = s * (GATE_HALF + 0.35f * sinf(t * 9.0f) * (1.0f - t) - GATE_HALF * t * t * t * t);
	y = 14.2f * sinf(t * PI_F * 0.5f);
}

// Lettering with a dark drop shadow, facing the road (-Z)
static void Lettering(const char* text, float y, float z, float pixel)
{
	glPushMatrix();
	glTranslatef(0.0f, y, z);
	glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
	glColor3f(0.30f, 0.07f, 0.06f);
	KrabDetail::Text(text, pixel * 0.6f, -pixel * 0.6f, 0.0f, pixel);
	glColor3f(1.0f, 0.90f, 0.45f);
	KrabDetail::Text(text, 0.0f, 0.0f, 0.03f, pixel);
	glPopMatrix();
}

void ParkGate::Draw(TextureLibrary&) const
{
	for (int s = -1; s <= 1; s += 2)
	{
		Rock(s * (GATE_HALF + 0.4f), GATE_Z, 1.5f, s + 2);
		float px, py, x, y;
		ArchPoint(s, 0.0f, px, py);
		for (int i = 1; i <= 16; i++)						// tapering coral trunk
		{
			ArchPoint(s, i / 16.0f, x, y);
			float r = 0.85f - i * 0.025f;
			Coral();
			Beam(px, py, GATE_Z, x, y, GATE_Z, r);
			Ball(x, y, GATE_Z, r * 1.04f, 10);
			if (i % 3 == 2 && i < 14)						// side branches with pale tips
			{
				float bx = x + s * 1.5f, by = y + 1.0f;
				Coral();
				Beam(x, y, GATE_Z, bx, by, GATE_Z, 0.3f);
				Beam(bx, by, GATE_Z, bx + s * 0.2f, by + 1.0f, GATE_Z, 0.2f);
				Paint(1.0f, 0.72f, 0.62f);
				Ball(bx + s * 0.2f, by + 1.0f, GATE_Z, 0.3f, 8);
				Ball(bx, by, GATE_Z, 0.32f, 8);
			}
			px = x;  py = y;
		}
		// shell lantern on each rock
		Teal();
		Beam(s * 8.3f, 0.0f, GATE_Z - 0.4f, s * 8.3f, 3.4f, GATE_Z - 0.4f, 0.14f);
		Shell(s * 8.3f, 3.9f, GATE_Z - 0.2f, 0.9f);
		glPushAttrib(GL_ENABLE_BIT);
		glDisable(GL_LIGHTING);
		glColor3f(1.0f, 0.95f, 0.65f);
		Ball(s * 8.3f, 3.9f, GATE_Z - 0.55f, 0.42f, 10);
		glPopAttrib();
	}
	Shell(0.0f, 13.6f, GATE_Z - 0.3f, 1.8f);				// crown of the arch

	// sign: layered plaque like the restaurant's, hung from the arch
	Cream();
	for (int s = -1; s <= 1; s += 2)
		Beam(s * 3.0f, 10.8f, GATE_Z, s * 2.2f, 13.4f, GATE_Z, 0.09f);
	Gold();
	Box(0.0f, 7.45f, GATE_Z, 9.9f, 3.5f, 0.35f);
	KrabDetail::Sphere(-4.9f, 9.2f, GATE_Z, 0.8f, 1.5f, 0.17f, 16);
	KrabDetail::Sphere( 4.9f, 9.2f, GATE_Z, 0.8f, 1.5f, 0.17f, 16);
	DarkTeal();
	Box(0.0f, 7.7f, GATE_Z - 0.06f, 9.4f, 3.0f, 0.36f);
	Lettering("AMUSEMENT", 9.35f, GATE_Z - 0.28f, 0.16f);
	Lettering("PARK", 7.9f, GATE_Z - 0.28f, 0.18f);
	Cream();
	for (int i = 0; i < 4; i++)
		Ball((i & 1) ? 4.45f : -4.45f, (i & 2) ? 10.45f : 7.95f, GATE_Z - 0.26f, 0.14f, 8);

	for (int s = -1; s <= 1; s += 2)						// two wooden doors
	{
		glPushMatrix();
		glTranslatef(s * (GATE_HALF - 0.9f), 0.0f, GATE_Z);
		glRotatef(-s * 95.0f * open, 0.0f, 1.0f, 0.0f);
		for (int i = 0; i <= 5; i++)
		{
			float h = 2.6f + 0.9f * sinf(i * PI_F / 10.0f);
			Wood();
			Box(-s * (i * 0.95f + 0.15f), 0.3f, 0.0f, 0.5f, h, 0.18f);
			Gold();
			Ball(-s * (i * 0.95f + 0.15f), h + 0.4f, 0.0f, 0.2f, 8);
		}
		Teal();
		Beam(0.0f, 0.9f, -0.15f, -s * 5.0f, 0.9f, -0.15f, 0.13f);
		Beam(0.0f, 2.4f, -0.15f, -s * 5.0f, 2.4f, -0.15f, 0.13f);
		glPopMatrix();
	}
}

void ParkGate::Collide(float p[3]) const
{
	for (int s = -1; s <= 1; s += 2)
	{
		float px, py, x, y;
		ArchPoint(s, 0.0f, px, py);
		for (int i = 1; i <= 8; i++)
		{
			ArchPoint(s, i / 8.0f, x, y);
			PushCapsule(p, px, py, GATE_Z, x, y, GATE_Z, 0.8f);
			px = x;  py = y;
		}
		PushCapsule(p, s * 8.3f, 0.0f, GATE_Z - 0.4f, s * 8.3f, 3.9f, GATE_Z - 0.4f, 0.5f);
	}
	PushBox(p, -5.3f, 7.45f, GATE_Z - 0.3f, 5.3f, 10.95f, GATE_Z + 0.3f);
	if (open < 0.7f)
		PushBox(p, -5.1f, -5.0f, GATE_Z - 0.2f, 5.1f, 3.5f, GATE_Z + 0.2f);
}

// ===================== THE PARK =====================
// Boundary as { x1, z1, x2, z2 }, with a gap for the gate
static const float FENCE[5][4] = {
	{ -HALF_W, -HALF_D, -9.0f, -HALF_D }, { 9.0f, -HALF_D, HALF_W, -HALF_D },
	{ -HALF_W,  HALF_D,  HALF_W,  HALF_D }, { -HALF_W, -HALF_D, -HALF_W,  HALF_D },
	{  HALF_W, -HALF_D,  HALF_W,  HALF_D } };

static const float LAMPS[4][2] = { {-7,-20}, {7,-20}, {-12,9}, {12,9} };

static const float CLAM_Z = -10.0f;		// the landmark in the middle

void AmusementPark::Build()
{
	reef.Build();
}

void AmusementPark::Update(float dt, float camX, float, float camZ)
{
	clock += dt;
	wheel.Update(dt);
	swings.Update(dt);
	slide.Update(dt);
	reef.Update(dt);
	gate.Update(dt, camX - PARK_X, camZ - PARK_Z);
}

// An irregular flat stone with a darker outline
static void Stone(float x, float z, float r, int seed, float tone)
{
	for (int layer = 0; layer < 2; layer++)
	{
		if (layer == 0) glColor3f(0.30f, 0.33f, 0.50f);
		else glColor3f(0.66f + tone, 0.69f + tone, 0.82f + tone);
		float scale = layer ? 0.84f : 1.0f;
		float y = World::WALKWAY_Y + layer * 0.03f;
		glNormal3f(0.0f, 1.0f, 0.0f);
		glBegin(GL_TRIANGLE_FAN);
		glVertex3f(x, y, z);
		for (int i = 0; i <= 7; i++)
		{
			float a = i * 2.0f * PI_F / 7.0f;
			float d = r * scale * (0.82f + 0.18f * sinf(seed * 3.1f + (i % 7) * 2.3f));
			glVertex3f(x + d * cosf(a), y, z - d * sinf(a));
		}
		glEnd();
	}
}

// Evenly spaced stones around a circle
static void StoneRing(float x, float z, float ring, float r, int n)
{
	for (int i = 0; i < n; i++)
	{
		float a = i * 2.0f * PI_F / n;
		Stone(x + ring * cosf(a), z + ring * sinf(a), r, i, 0.04f * (i % 3));
	}
}

static void StonePath(float x1, float z1, float x2, float z2)
{
	float dx = x2 - x1, dz = z2 - z1, length = sqrtf(dx * dx + dz * dz);
	float nx = -dz / length, nz = dx / length;
	int n = (int)(length / 2.0f);
	for (int i = 0; i <= n; i++)
		for (int lane = -1; lane <= 1; lane += 2)
		{
			float t = (i + (lane > 0 ? 0.5f : 0.0f)) / (n + 0.5f);
			Stone(x1 + dx * t + nx * lane * 0.95f, z1 + dz * t + nz * lane * 0.95f,
				  0.95f, i * 2 + lane, 0.04f * ((i + lane + 3) % 3));
		}
}

void AmusementPark::DrawGround(TextureLibrary&) const
{
	// No floor of its own: everything rests on SeaFloor's sand.
	glPushAttrib(GL_ENABLE_BIT | GL_POLYGON_BIT | GL_CURRENT_BIT);
	glDisable(GL_TEXTURE_2D);
	glEnable(GL_POLYGON_OFFSET_FILL);
	glPolygonOffset(-1.0f, -1.0f);

	StonePath(0.0f, -HALF_D - 3.5f, 0.0f, -17.0f);		// South Avenue -> plaza
	StoneRing(0.0f, CLAM_Z, 6.2f, 1.0f, 20);			// plaza round the clam
	StonePath(0.0f, -3.0f, 0.0f, 7.0f);					// plaza -> wheel
	StonePath(-7.0f, -9.0f, -21.0f, -6.0f);				// plaza -> swings
	StonePath(7.0f, -11.0f, 21.0f, -20.0f);				// plaza -> slide stairs
	StoneRing(SX, SZ, 9.6f, 0.75f, 34);					// ride areas, edged only
	StoneRing(LX, 13.0f, 9.0f, 0.75f, 32);

	Starfish(-9.0f, 0.1f, -23.0f, 1.0f, 0.3f);
	Starfish(13.0f, 0.1f, 1.0f, 0.9f, 0.8f);
	glPopAttrib();
}

// Low boundary: short sea posts with pearls, one slack rope, rocks at intervals
void AmusementPark::DrawFence(TextureLibrary&) const
{
	for (int f = 0; f < 5; f++)
	{
		float x1 = FENCE[f][0], z1 = FENCE[f][1], x2 = FENCE[f][2], z2 = FENCE[f][3];
		int n = (int)((fabsf(x2 - x1) + fabsf(z2 - z1)) / 7.0f);
		for (int i = 0; i <= n; i++)
		{
			float x = x1 + (x2 - x1) * i / n, z = z1 + (z2 - z1) * i / n;
			Teal();
			KrabDetail::Cylinder(x, 0.0f, z, 0.45f, 0.26f, 1.3f, 10);
			Gold();
			KrabDetail::Cylinder(x, 1.05f, z, 0.34f, 0.34f, 0.14f, 10);
			Cream();
			Ball(x, 1.55f, z, 0.34f, 10);
			if (i % 2 == 0) Rock(x + 0.3f, z + 0.3f, 0.65f, i + f);
			if (i == n) continue;
			float nx = x1 + (x2 - x1) * (i + 1) / n, nz = z1 + (z2 - z1) * (i + 1) / n;
			Paint(0.86f, 0.68f, 0.40f);
			float ax = x, ay = 1.12f, az = z;
			for (int k = 1; k <= 4; k++)
			{
				float t = k / 4.0f;
				float bx = x + (nx - x) * t, bz = z + (nz - z) * t, by = 1.12f - 2.0f * t * (1.0f - t);
				Beam(ax, ay, az, bx, by, bz, 0.08f);
				ax = bx;  ay = by;  az = bz;
			}
		}
	}
	for (int c = 0; c < 4; c++)							// rock clusters in the corners
	{
		float x = (c & 1) ? HALF_W - 1.2f : 1.2f - HALF_W, z = (c & 2) ? HALF_D - 1.2f : 1.2f - HALF_D;
		Rock(x, z, 1.5f, c);
		Coral();
		Beam(x, 1.0f, z, x, 3.0f, z, 0.25f);
		Beam(x, 1.8f, z, x + 0.9f, 2.9f, z, 0.17f);
		Beam(x, 1.5f, z, x - 0.8f, 2.4f, z, 0.17f);
		Ball(x, 3.0f, z, 0.3f, 8);
		Ball(x + 0.9f, 2.9f, z, 0.22f, 8);
		Ball(x - 0.8f, 2.4f, z, 0.22f, 8);
	}
}

void AmusementPark::DrawLamps() const
{
	for (int i = 0; i < 4; i++)
	{
		float x = LAMPS[i][0], z = LAMPS[i][1];
		Footing(x, z, 0.4f);
		Teal();
		Beam(x, 0.5f, z, x, 5.6f, z, 0.17f);
		Gold();
		KrabDetail::Cylinder(x, 5.5f, z, 0.25f, 0.6f, 0.35f, 10);
		glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
		glDisable(GL_LIGHTING);
		glColor3f(0.85f, 1.0f, 0.95f);
		Ball(x, 6.4f, z, 0.6f, 12);
		glPopAttrib();
		Teal();
		KrabDetail::Cylinder(x, 6.9f, z, 0.45f, 0.05f, 0.4f, 10);
	}
}

// Landmark: a giant open clam holding a pearl, on a stepped stone base
void AmusementPark::DrawClam() const
{
	Paint(0.40f, 0.43f, 0.62f);
	KrabDetail::Cylinder(0.0f, 0.0f, CLAM_Z, 3.6f, 3.3f, 0.45f, 16);
	Paint(0.64f, 0.68f, 0.82f);
	KrabDetail::Cylinder(0.0f, 0.45f, CLAM_Z, 2.8f, 2.5f, 0.45f, 16);

	Shell(0.0f, 1.4f, CLAM_Z + 1.3f, 3.0f);			// raised half
	glPushMatrix();									// lower half, lying open
	glTranslatef(0.0f, 1.4f, CLAM_Z + 1.3f);
	glRotatef(-92.0f, 1.0f, 0.0f, 0.0f);
	Shell(0.0f, 0.0f, 0.0f, 2.6f);
	glPopMatrix();
	Gold();
	Beam(-1.0f, 1.3f, CLAM_Z + 1.3f, 1.0f, 1.3f, CLAM_Z + 1.3f, 0.3f);

	float pulse = 0.5f + 0.5f * sinf(clock * 2.0f);
	glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
	glDisable(GL_LIGHTING);
	glColor3f(0.86f + 0.12f * pulse, 0.95f, 0.98f);
	Ball(0.0f, 2.55f, CLAM_Z - 0.2f, 0.95f, 20);
	glColor3f(1.0f, 1.0f, 1.0f);
	Ball(-0.3f, 2.9f, CLAM_Z - 0.95f, 0.18f, 8);	// highlight
	glPopAttrib();
}

void AmusementPark::DrawOpaque(TextureLibrary& textures)
{
	glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_TEXTURE_BIT | GL_LIGHTING_BIT);
	glEnable(GL_NORMALIZE);
	glDisable(GL_TEXTURE_2D);
	glLightModeli(GL_LIGHT_MODEL_TWO_SIDE, GL_TRUE);
	glPushMatrix();
	glTranslatef(PARK_X, 0.0f, PARK_Z);
	DrawGround(textures);		// before the park lights: lit like the sea floor

	// The fronts face the road, away from the sun. A soft directional fill light
	// (GL_LIGHT5, w = 0) and a warm point light over the plaza (GL_LIGHT6),
	// both switched off again by glPopAttrib.
	GLfloat black[]   = { 0.0f, 0.0f, 0.0f, 1.0f };
	GLfloat fillDir[] = { -0.3f, 0.45f, -0.85f, 0.0f };
	GLfloat fill[]    = { 0.34f, 0.32f, 0.28f, 1.0f };
	GLfloat shine[]   = { 0.22f, 0.22f, 0.22f, 1.0f };
	glLightfv(GL_LIGHT5, GL_POSITION, fillDir);
	glLightfv(GL_LIGHT5, GL_DIFFUSE, fill);
	glLightfv(GL_LIGHT5, GL_SPECULAR, shine);
	glLightfv(GL_LIGHT5, GL_AMBIENT, black);
	glEnable(GL_LIGHT5);
	GLfloat point[] = { 0.0f, 9.0f, CLAM_Z, 1.0f };
	GLfloat warm[]  = { 0.35f, 0.25f, 0.14f, 1.0f };
	glLightfv(GL_LIGHT6, GL_POSITION, point);
	glLightfv(GL_LIGHT6, GL_DIFFUSE, warm);
	glLightfv(GL_LIGHT6, GL_AMBIENT, black);
	glLightf(GL_LIGHT6, GL_LINEAR_ATTENUATION, 0.05f);
	glEnable(GL_LIGHT6);
	glPushAttrib(GL_LIGHTING_BIT);
	glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, shine);
	glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 28.0f);

	DrawFence(textures);
	DrawLamps();
	DrawClam();
	gate.Draw(textures);
	wheel.Draw(textures);
	swings.Draw(textures);
	slide.Draw(textures);
	reef.Draw();

	glPopAttrib();
	glPopMatrix();
	glPopAttrib();
}

void AmusementPark::DrawTransparent()
{
	glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT);
	glDisable(GL_TEXTURE_2D);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glDepthMask(GL_FALSE);
	glPushMatrix();
	glTranslatef(PARK_X, 0.0f, PARK_Z);
	slide.DrawWater();
	reef.DrawBubbles();
	glPopMatrix();
	glPopAttrib();
}

void AmusementPark::Collide(float& x, float& y, float& z)
{
	float p[3] = { x - PARK_X, y, z - PARK_Z };
	if (fabsf(p[0]) > HALF_W + 3.0f || fabsf(p[2]) > HALF_D + 3.0f) return;	// far away

	for (int f = 0; f < 5; f++)
		PushBox(p, FENCE[f][0] - 0.2f, -5.0f, FENCE[f][1] - 0.2f,
				   FENCE[f][2] + 0.2f, 1.8f, FENCE[f][3] + 0.2f);
	for (int i = 0; i < 4; i++)
		PushCapsule(p, LAMPS[i][0], 0.0f, LAMPS[i][1], LAMPS[i][0], 6.5f, LAMPS[i][1], 0.5f);

	PushCapsule(p, 0.0f, 0.0f, CLAM_Z, 0.0f, 2.5f, CLAM_Z, 3.0f);
	gate.Collide(p);
	wheel.Collide(p);
	swings.Collide(p);
	slide.Collide(p);
	reef.Collide(p);

	if (p[1] < World::FLOOR_Y + 0.8f) p[1] = World::FLOOR_Y + 0.8f;
	x = p[0] + PARK_X;  y = p[1];  z = p[2] + PARK_Z;
}
