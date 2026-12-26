#include "Common.h"
#include "KrabGeometry.h"
#include "Shapes.h"

namespace KrabGeometry
{
    void DrawClosedBoxAt(float x, float y, float z,
                         float width, float height, float depth)
    {
        if (width <= 0.0f || height <= 0.0f || depth <= 0.0f)
            return;
        glPushMatrix();
        glTranslatef(x, y, z);
        Shapes::DrawBox(width, height, depth);
        // The shared DrawBox is open on its bottom: add that face because
        // window headers and roof beams can be seen from below.
        const float w = width * 0.5f;
        const float d = depth * 0.5f;
        glBegin(GL_QUADS);
        glNormal3f(0.0f, -1.0f, 0.0f);
        glVertex3f(-w, 0.0f, -d);
        glVertex3f( w, 0.0f, -d);
        glVertex3f( w, 0.0f,  d);
        glVertex3f(-w, 0.0f,  d);
        glEnd();
        glPopMatrix();
    }

    static void ArchPoint(float x, float springY, float radiusZ,
                          float rise, float angle)
    {
        glVertex3f(x, springY + rise * sinf(angle), radiusZ * cosf(angle));
    }

    static void ArchNormal(float radiusZ, float rise, float angle, bool reverse)
    {
        float ny = sinf(angle) / rise;
        float nz = cosf(angle) / radiusZ;
        const float len = sqrtf(ny * ny + nz * nz);
        const float sign = reverse ? -1.0f : 1.0f;
        glNormal3f(0.0f, sign * ny / len, sign * nz / len);
    }

    void DrawArchSurface(float x0, float x1, float springY,
                         float radiusZ, float rise, float angle0, float angle1,
                         int segments, bool reverse)
    {
        if (segments <= 0 || radiusZ <= 0.0f || rise <= 0.0f)
            return;

        glBegin(GL_QUADS);
        for (int i = 0; i < segments; ++i)
        {
            const float a = angle0 + (angle1 - angle0) * i / segments;
            const float b = angle0 + (angle1 - angle0) * (i + 1) / segments;
            ArchNormal(radiusZ, rise, a, reverse);
            ArchPoint(reverse ? x1 : x0, springY, radiusZ, rise, a);
            ArchPoint(reverse ? x0 : x1, springY, radiusZ, rise, a);
            ArchNormal(radiusZ, rise, b, reverse);
            ArchPoint(reverse ? x0 : x1, springY, radiusZ, rise, b);
            ArchPoint(reverse ? x1 : x0, springY, radiusZ, rise, b);
        }
        glEnd();
    }

    void DrawArchEnd(float x, float springY,
                     float outerR, float outerH, float innerR, float innerH,
                     int segments, bool positiveX)
    {
        if (segments <= 0) return;
        glBegin(GL_QUADS);
        glNormal3f(positiveX ? 1.0f : -1.0f, 0.0f, 0.0f);
        for (int i = 0; i < segments; ++i)
        {
            const float a = PI * i / segments;
            const float b = PI * (i + 1) / segments;
            const float first = positiveX ? a : b;
            const float last = positiveX ? b : a;
            ArchPoint(x, springY, outerR, outerH, first);
            ArchPoint(x, springY, innerR, innerH, first);
            ArchPoint(x, springY, innerR, innerH, last);
            ArchPoint(x, springY, outerR, outerH, last);
        }
        glEnd();
    }

    void DrawArchEaves(float x0, float x1, float springY,
                       float outerR, float innerR)
    {
        glBegin(GL_QUADS);
        glNormal3f(0.0f, -1.0f, 0.0f);
        glVertex3f(x0, springY, innerR);
        glVertex3f(x1, springY, innerR);
        glVertex3f(x1, springY, outerR);
        glVertex3f(x0, springY, outerR);

        glVertex3f(x0, springY, -outerR);
        glVertex3f(x1, springY, -outerR);
        glVertex3f(x1, springY, -innerR);
        glVertex3f(x0, springY, -innerR);
        glEnd();
    }
}
