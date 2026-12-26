#include "Common.h"
#include "Shapes.h"

void Shapes::DrawBox(float width, float height, float depth)
{
	float x = width * 0.5f;
	float z = depth * 0.5f;
	float h = height;

	glBegin(GL_QUADS);

	// front (+Z)
	glNormal3f(0.0f, 0.0f, 1.0f);
	glVertex3f(-x, 0, z);  glVertex3f(x, 0, z);  glVertex3f(x, h, z);  glVertex3f(-x, h, z);

	// back (-Z)
	glNormal3f(0.0f, 0.0f, -1.0f);
	glVertex3f(x, 0, -z);  glVertex3f(-x, 0, -z);  glVertex3f(-x, h, -z);  glVertex3f(x, h, -z);

	// right (+X)
	glNormal3f(1.0f, 0.0f, 0.0f);
	glVertex3f(x, 0, z);  glVertex3f(x, 0, -z);  glVertex3f(x, h, -z);  glVertex3f(x, h, z);

	// left (-X)
	glNormal3f(-1.0f, 0.0f, 0.0f);
	glVertex3f(-x, 0, -z);  glVertex3f(-x, 0, z);  glVertex3f(-x, h, z);  glVertex3f(-x, h, -z);

	// top (+Y)
	glNormal3f(0.0f, 1.0f, 0.0f);
	glVertex3f(-x, h, z);  glVertex3f(x, h, z);  glVertex3f(x, h, -z);  glVertex3f(-x, h, -z);

	glEnd();
}

void Shapes::DrawGroundRect(float minX, float minZ, float maxX, float maxZ, float y, float tileSize)
{
	glNormal3f(0.0f, 1.0f, 0.0f);
	glBegin(GL_QUADS);
		glTexCoord2f(minX / tileSize, minZ / tileSize);  glVertex3f(minX, y, minZ);
		glTexCoord2f(minX / tileSize, maxZ / tileSize);  glVertex3f(minX, y, maxZ);
		glTexCoord2f(maxX / tileSize, maxZ / tileSize);  glVertex3f(maxX, y, maxZ);
		glTexCoord2f(maxX / tileSize, minZ / tileSize);  glVertex3f(maxX, y, minZ);
	glEnd();
}

void Shapes::DrawGroundQuad(const float corners[4][2], float y, float tileSize)
{
	glNormal3f(0.0f, 1.0f, 0.0f);
	glBegin(GL_QUADS);
	for (int i = 0; i < 4; i++)
	{
		glTexCoord2f(corners[i][0] / tileSize, corners[i][1] / tileSize);
		glVertex3f(corners[i][0], y, corners[i][1]);
	}
	glEnd();
}

// [ADDED] box with texture coordinates on every face (1 texture repeat = 3 units)
static void Face(float nx, float ny, float nz, const float p[4][3], float u, float v)
{
	glNormal3f(nx, ny, nz);
	glTexCoord2f(0, 0); glVertex3fv(p[0]);
	glTexCoord2f(u, 0); glVertex3fv(p[1]);
	glTexCoord2f(u, v); glVertex3fv(p[2]);
	glTexCoord2f(0, v); glVertex3fv(p[3]);
}

void Shapes::DrawBox3D(float w, float h, float d)
{
	float x = w * 0.5f, z = d * 0.5f;
	const float f[4][3] = { {-x,0, z}, { x,0, z}, { x,h, z}, {-x,h, z} };
	const float b[4][3] = { { x,0,-z}, {-x,0,-z}, {-x,h,-z}, { x,h,-z} };
	const float r[4][3] = { { x,0, z}, { x,0,-z}, { x,h,-z}, { x,h, z} };
	const float l[4][3] = { {-x,0,-z}, {-x,0, z}, {-x,h, z}, {-x,h,-z} };
	const float t[4][3] = { {-x,h, z}, { x,h, z}, { x,h,-z}, {-x,h,-z} };

	glBegin(GL_QUADS);
		Face( 0, 0, 1, f, w / 3, h / 3);
		Face( 0, 0,-1, b, w / 3, h / 3);
		Face( 1, 0, 0, r, d / 3, h / 3);
		Face(-1, 0, 0, l, d / 3, h / 3);
		Face( 0, 1, 0, t, w / 3, d / 3);
	glEnd();
}

// [ADDED] cylinder (or cone when topRadius = 0), with a closed top
void Shapes::DrawCylinder(float bottom, float top, float height, int slices)
{
	glBegin(GL_QUAD_STRIP);
	for (int i = 0; i <= slices; i++)
	{
		float a = 6.2831853f * i / slices;
		glNormal3f(cosf(a), (bottom - top) / height, sinf(a));
		glTexCoord2f(2.0f * i / slices, 0);             glVertex3f(bottom * cosf(a), 0, bottom * sinf(a));
		glTexCoord2f(2.0f * i / slices, height / 3.0f); glVertex3f(top * cosf(a), height, top * sinf(a));
	}
	glEnd();

	glBegin(GL_TRIANGLE_FAN);
	glNormal3f(0, 1, 0);
	glTexCoord2f(0.5f, 0.5f); glVertex3f(0, height, 0);
	for (int i = slices; i >= 0; i--)
	{
		float a = 6.2831853f * i / slices;
		glTexCoord2f(0.5f + 0.5f * cosf(a), 0.5f + 0.5f * sinf(a));
		glVertex3f(top * cosf(a), height, top * sinf(a));
	}
	glEnd();
}

// [ADDED] sphere made of rings (sin / cos like lecture 2)
void Shapes::DrawSphere(float radius, int slices)
{
	for (int i = 0; i < slices; i++)
	{
		glBegin(GL_QUAD_STRIP);
		for (int j = 0; j <= slices; j++)
		{
			float a = 6.2831853f * j / slices;
			for (int k = 0; k < 2; k++)
			{
				float b = -1.5707963f + 3.1415927f * (i + k) / slices;
				float x = cosf(b) * cosf(a), y = sinf(b), z = cosf(b) * sinf(a);
				glNormal3f(x, y, z);
				glVertex3f(radius * x, radius * y, radius * z);
			}
		}
		glEnd();
	}
}
