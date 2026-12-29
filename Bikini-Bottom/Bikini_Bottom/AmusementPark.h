// AmusementPark.h
// The amusement park and coral reef. Self-contained: it only reads Shapes, Textures and WorldConfig.
// It stands on the empty sand south of South Avenue: X -42..42, Z 84..140.
// Only C++03 and the fixed-function OpenGL pipeline.
#ifndef AMUSEMENT_PARK_H
#define AMUSEMENT_PARK_H

#include "Textures.h"

// All positions inside these classes are in PARK space:
// (0,0,0) = middle of the park, -Z = the gate (towards the road), +Z = the reef.

class FerrisWheel
{
public:
	FerrisWheel() : angle(0.0f) {}
	void Update(float dt);
	void Draw(TextureLibrary& textures) const;
	void Collide(float p[3]) const;
private:
	void CabinPivot(int i, float& x, float& y) const;
	float angle;		// degrees
};

class SwingSet
{
public:
	SwingSet();
	void Update(float dt);			// real pendulum: a = -(g / L) * sin(angle)
	void Draw(TextureLibrary& textures) const;
	void Collide(float p[3]);		// touching a seat gives it a push
private:
	float angle[3];		// radians
	float speed[3];		// radians per second
};

class WaterSlide
{
public:
	WaterSlide() : time(0.0f) {}
	void Update(float dt) { time += dt; }
	void Draw(TextureLibrary& textures) const;
	void DrawWater() const;			// transparent
	void Collide(float p[3]) const;
private:
	void PathPoint(float t, float& x, float& y, float& z) const;
	void Strip(float u1, float v1, float u2, float v2) const;
	float time;
};

class CoralReef
{
public:
	CoralReef() : list(0), time(0.0f) {}
	void Build();					// compiles the corals into a display list
	void Update(float dt) { time += dt; }
	void Draw() const;
	void DrawBubbles() const;		// transparent
	void Collide(float p[3]) const;
private:
	GLuint list;
	float time;
};

class ParkGate
{
public:
	ParkGate() : open(0.0f) {}
	void Update(float dt, float px, float pz);	// doors open when the camera is near
	void Draw(TextureLibrary& textures) const;
	void Collide(float p[3]) const;
private:
	float open;		// 0 = closed, 1 = fully open
};

class AmusementPark
{
public:
	AmusementPark() : clock(0.0f) {}
	void Build();		// once, after the OpenGL context and textures exist
	void Update(float dt, float camX, float camY, float camZ);
	void DrawOpaque(TextureLibrary& textures);
	void DrawTransparent();		// after all opaque objects
	void Collide(float& x, float& y, float& z);
private:
	void DrawGround(TextureLibrary& textures) const;
	void DrawFence(TextureLibrary& textures) const;
	void DrawLamps() const;
	void DrawClam() const;
	float clock;

	FerrisWheel wheel;
	SwingSet    swings;
	WaterSlide  slide;
	CoralReef   reef;
	ParkGate    gate;
};

#endif
