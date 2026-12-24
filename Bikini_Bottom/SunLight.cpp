#include "Common.h"
#include "SunLight.h"

SunLight::SunLight()
{
	// up, and a little bit to the east and the south
	float x = 0.35f, y = 1.0f, z = 0.25f;
	float length = sqrtf(x * x + y * y + z * z);

	direction[0] = x / length;
	direction[1] = y / length;
	direction[2] = z / length;
}

void SunLight::Init()
{
	GLfloat ambient[]  = { 0.40f, 0.46f, 0.52f, 1.0f };		// bluish fill light (the water)
	GLfloat diffuse[]  = { 0.65f, 0.62f, 0.55f, 1.0f };		// warm sunlight
	GLfloat specular[] = { 0.0f,  0.0f,  0.0f,  1.0f };		// no shiny spots (cartoon look)
	GLfloat globalAmbient[] = { 0.05f, 0.05f, 0.06f, 1.0f };

	glLightfv(GL_LIGHT0, GL_AMBIENT,  ambient);
	glLightfv(GL_LIGHT0, GL_DIFFUSE,  diffuse);
	glLightfv(GL_LIGHT0, GL_SPECULAR, specular);
	glLightModelfv(GL_LIGHT_MODEL_AMBIENT, globalAmbient);

	glEnable(GL_LIGHT0);
	glEnable(GL_LIGHTING);

	// glColor() decides the material colour (so we can colour things without materials)
	glEnable(GL_COLOR_MATERIAL);
	glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);

	// Keeps lighting correct even if a model is scaled
	glEnable(GL_NORMALIZE);
}

void SunLight::Apply()
{
	// w = 0 means "directional light". The position is transformed by the current
	// modelview matrix, so this must be called after the camera is applied.
	GLfloat position[] = { direction[0], direction[1], direction[2], 0.0f };
	glLightfv(GL_LIGHT0, GL_POSITION, position);

	glEnable(GL_LIGHTING);
	glEnable(GL_LIGHT0);
}

void SunLight::GetDirection(float out[3]) const
{
	out[0] = direction[0];
	out[1] = direction[1];
	out[2] = direction[2];
}
