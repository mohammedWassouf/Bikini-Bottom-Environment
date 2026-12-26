// Shapes.h
// Tiny helpers for drawing the basic shapes we use everywhere.
// Everything here uses plain glBegin/glEnd, like in the lectures.

#ifndef SHAPES_H
#define SHAPES_H

namespace Shapes
{
	// A box standing on the ground. Centred on X and Z, its bottom is at Y = 0.
	void DrawBox(float width, float height, float depth);

	// A flat rectangle lying on the ground at height y (normal points up).
	// "tileSize" = how many world units one texture repeat covers.
	void DrawGroundRect(float minX, float minZ, float maxX, float maxZ, float y, float tileSize);

	// Same, but for any 4 corners (x, z) - used by the roads.
	void DrawGroundQuad(const float corners[4][2], float y, float tileSize);

	// [ADDED] reusable 3D shapes, bottom at Y = 0 (sphere is centred). They set normals + texture coords.
	void DrawBox3D(float width, float height, float depth);
	void DrawCylinder(float bottomRadius, float topRadius, float height, int slices);
	void DrawSphere(float radius, int slices);
}

#endif
