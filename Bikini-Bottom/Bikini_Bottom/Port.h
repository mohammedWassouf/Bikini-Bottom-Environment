// [ADDED] Port.h - the sea port (inside World::PORT_ZONE)
// Only lecture tools: glBegin/glEnd, transformations, lighting, texture, blending.
// Every Draw... function can be reused: move with glTranslatef / glRotatef, then call it.
#ifndef PORT_H
#define PORT_H

#include "Textures.h"

class Port
{
public:
	Port() : time(0.0f) {}
	void Update(float dt) { time += dt; }
	void DrawOpaque(TextureLibrary& textures);
	void DrawWater(TextureLibrary& textures);	// transparent: draw AFTER opaque objects
	void Collide(float& x, float& y, float& z) const;	// [ADDED] pushes the camera out of the port
private:
	float WaveHeight(float x, float z) const;	// water and floating things share it

	void DrawDecks(TextureLibrary& textures);
	void DrawBoat(TextureLibrary& textures, float length, bool sail);
	void DrawBarrel(TextureLibrary& textures, float x, float y, float z, float size);
	void DrawStall(TextureLibrary& textures);
	void DrawCrane(TextureLibrary& textures);
	void DrawPuffer();
	void DrawShell();
	void DrawRock(float x, float z, float size, int seed);
	void DrawBuoy(float x, float z);
	void SailPosition(int i, float& x, float& z, float& yaw) const;	// [ADDED]
	float time;
};
#endif
