#include "Common.h"
#include "SeaFloor.h"
#include "WorldConfig.h"

void SeaFloor::Draw(TextureLibrary& textures)
{
	const float TILE_SIZE = 20.0f;		// size of one small quad of ground
	float half = World::GROUND_HALF_SIZE;

	glEnable(GL_TEXTURE_2D);
	textures.sand.Use();
	glColor3f(1.0f, 1.0f, 1.0f);
	glNormal3f(0.0f, 1.0f, 0.0f);

	glBegin(GL_QUADS);
	for (float x = -half; x < half; x += TILE_SIZE)
	{
		for (float z = -half; z < half; z += TILE_SIZE)
		{
			float x2 = x + TILE_SIZE;
			float z2 = z + TILE_SIZE;
			float s = World::SAND_TILE;

			glTexCoord2f(x / s,  z / s);   glVertex3f(x,  World::FLOOR_Y, z);
			glTexCoord2f(x / s,  z2 / s);  glVertex3f(x,  World::FLOOR_Y, z2);
			glTexCoord2f(x2 / s, z2 / s);  glVertex3f(x2, World::FLOOR_Y, z2);
			glTexCoord2f(x2 / s, z / s);   glVertex3f(x2, World::FLOOR_Y, z);
		}
	}
	glEnd();

	glDisable(GL_TEXTURE_2D);
}
