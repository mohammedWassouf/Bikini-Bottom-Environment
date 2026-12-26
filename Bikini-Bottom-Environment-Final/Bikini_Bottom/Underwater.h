// Underwater.h
// Everything that makes the scene feel like we are INSIDE the water:
//
//   1. FOG        - far things fade into the water colour.
//   2. BACKDROP   - a huge gradient cylinder around us (dark at the sand, bright
//                   at the surface), the shimmering water surface above us and
//                   the glow of the sun shining through it.
//
// The fog colour is picked to match the backdrop at the horizon, so there is
// no visible line where the world ends.
//
// FUTURE: the sea port will sit INSIDE this water, in the area World::PORT_ZONE.
// Nothing here needs to change for it - the port is just more objects in the scene.

#ifndef UNDERWATER_H
#define UNDERWATER_H

class Underwater
{
public:
	Underwater();

	void Update(float dt);

	// Gives the water colour at a given height (dark near the sand, light near the surface)
	static void ColorAtHeight(float y, float outColor[3]);

	// Turns the fog on and sets it up. Call every frame (the colour depends on the camera height).
	void ApplyFog(float cameraY);

	// Draws the gradient, the surface and the sun glow. Call FIRST, right after camera.Apply().
	// It switches off fog / lighting / depth by itself and restores everything after.
	void DrawBackdrop(float camX, float camY, float camZ, const float sunDirection[3]);

	// Colour to clear the screen with (the deep water colour)
	void GetClearColor(float outColor[3]) const;

private:
	void DrawWalls();
	void DrawSurface(float camX, float camZ);
	void DrawSun(float camX, float camY, float camZ, const float sunDirection[3]);
	void DrawGlow(float cx, float y, float cz, float radius, float r, float g, float b, float centerAlpha, float edgeAlpha);

	float time;
};

#endif
