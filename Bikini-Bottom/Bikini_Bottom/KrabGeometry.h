// Reusable solid geometry, compatible with the lecture's immediate mode API.
#ifndef KRAB_GEOMETRY_H
#define KRAB_GEOMETRY_H

namespace KrabGeometry
{
    const float PI = 3.14159265358979323846f;

    // Centred on X/Z, stands on the specified Y.
    void DrawClosedBoxAt(float x, float y, float z,
                         float width, float height, float depth);

    // Elliptical arch in Y/Z extruded along X, with analytic unit normals.
    // Angles are radians in [0, PI]. Reverse selects the interior surface.
    void DrawArchSurface(float x0, float x1, float springY,
                         float radiusZ, float rise, float angle0, float angle1,
                         int segments, bool reverse);

    // Close the two axial ends and the two eave edges of a thick arch shell.
    void DrawArchEnd(float x, float springY,
                     float outerR, float outerH, float innerR, float innerH,
                     int segments, bool positiveX);
    void DrawArchEaves(float x0, float x1, float springY,
                       float outerR, float innerR);
}

#endif
