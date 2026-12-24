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
