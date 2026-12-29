#include "Common.h"
#include "RockHouse.h"

namespace
{
    const float Pi = 3.14159265f;
    const float Radius = 4.2f;
    const float Height = 4.0f;

    void DomeVertex(float angle, float elevation)
    {
        const float ring = std::cos(elevation);
        const float x = std::sin(angle) * ring;
        const float y = std::sin(elevation);
        const float z = std::cos(angle) * ring;
        glNormal3f(x, y * Radius / Height, z);
        glVertex3f(Radius * x, Height * y, Radius * z);
    }
}

void RockHouse::Draw() const
{
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LIGHTING_BIT);
    glDisable(GL_TEXTURE_2D);
    glEnable(GL_NORMALIZE);
    glShadeModel(GL_SMOOTH);
    glColor3f(0.52f, 0.41f, 0.31f);

    glPushMatrix();
    glTranslatef(0.0f, 0.075f, 0.0f);

    const int Sides = 64;
    const int Rings = 20;
    glBegin(GL_QUADS);
    for (int ring = 0; ring < Rings; ++ring)
    {
        const float low = (Pi / 2.0f) * ring / Rings;
        const float high = (Pi / 2.0f) * (ring + 1) / Rings;
        for (int side = 0; side < Sides; ++side)
        {
            const float a = 2.0f * Pi * side / Sides;
            const float b = 2.0f * Pi * (side + 1) / Sides;
            DomeVertex(a, low);
            DomeVertex(b, low);
            DomeVertex(b, high);
            DomeVertex(a, high);
        }
    }
    glEnd();

    glPopMatrix();
    glPopAttrib();
}
