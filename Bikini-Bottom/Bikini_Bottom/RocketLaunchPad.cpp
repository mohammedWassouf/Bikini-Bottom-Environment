#include "Common.h"
#include "RocketLaunchPad.h"
#include "Shapes.h"
#include "WorldConfig.h"

namespace
{
    const float PadHeight = 1.15f;
    const float AscentSpeed = 4.5f;
    const float Amplitude = 2.4f;
    const float Frequency = 1.45f;
    const float FlightDuration = 19.0f;

    void DrawPad()
    {
        glColor3f(0.20f, 0.26f, 0.31f);
        Shapes::DrawCylinder(6.8f, 6.4f, 0.65f, 32);

        glTranslatef(0.0f, 0.65f, 0.0f);
        glColor3f(0.98f, 0.65f, 0.12f);
        Shapes::DrawCylinder(6.4f, 6.4f, 0.18f, 32);

        glTranslatef(0.0f, 0.18f, 0.0f);
        glColor3f(0.32f, 0.39f, 0.45f);
        Shapes::DrawCylinder(6.2f, 6.2f, 0.32f, 32);

        for (int light = 0; light < 8; ++light)
        {
            glPushMatrix();
            glRotatef(45.0f * light, 0.0f, 1.0f, 0.0f);
            glTranslatef(0.0f, 0.32f, 5.5f);
            glColor3f(1.0f, 0.8f, 0.19f);
            Shapes::DrawCylinder(0.20f, 0.16f, 0.18f, 12);
            glPopMatrix();
        }
    }

    void DrawRocket()
    {
        glColor3f(0.25f, 0.28f, 0.33f);
        Shapes::DrawCylinder(0.74f, 0.53f, 0.65f, 24);

        glPushMatrix();
        glTranslatef(0.0f, 0.65f, 0.0f);
        glColor3f(0.90f, 0.16f, 0.13f);
        Shapes::DrawCylinder(0.53f, 0.94f, 0.52f, 24);

        glTranslatef(0.0f, 0.52f, 0.0f);
        glColor3f(0.94f, 0.96f, 1.0f);
        Shapes::DrawCylinder(0.94f, 0.94f, 4.3f, 24);

        glTranslatef(0.0f, 4.3f, 0.0f);
        glColor3f(0.90f, 0.16f, 0.13f);
        Shapes::DrawCylinder(0.94f, 0.0f, 1.65f, 24);
        glPopMatrix();

        for (int fin = 0; fin < 4; ++fin)
        {
            glPushMatrix();
            glRotatef(90.0f * fin, 0.0f, 1.0f, 0.0f);
            glTranslatef(0.0f, 0.65f, 1.12f);
            glRotatef(-24.0f, 1.0f, 0.0f, 0.0f);
            Shapes::DrawBox3D(0.19f, 1.65f, 0.72f);
            glPopMatrix();
        }

        glPushMatrix();
        glTranslatef(0.0f, 3.65f, 0.88f);
        glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
        glColor3f(0.25f, 0.31f, 0.40f);
        Shapes::DrawCylinder(0.50f, 0.50f, 0.14f, 24);

        glTranslatef(0.0f, 0.14f, 0.0f);
        glColor3f(0.25f, 0.79f, 0.96f);
        Shapes::DrawCylinder(0.39f, 0.39f, 0.05f, 24);
        glPopMatrix();
    }
}

RocketLaunchPad::RocketLaunchPad()
    : flightTime(0.0f), launched(false)
{
}

void RocketLaunchPad::Launch()
{
    flightTime = 0.0f;
    launched = true;
}

void RocketLaunchPad::Update(float dt)
{
    if (launched && flightTime < FlightDuration)
        flightTime += dt;
}

void RocketLaunchPad::Draw() const
{
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LIGHTING_BIT);
    glDisable(GL_TEXTURE_2D);

    glPushMatrix();
    glTranslatef(World::ROCKET_PAD_X, World::FLOOR_Y, World::ROCKET_PAD_Z);

    glPushMatrix();
    DrawPad();
    glPopMatrix();

    if (flightTime < FlightDuration)
    {
        const float x = Amplitude * std::sin(Frequency * flightTime);
        const float y = PadHeight + AscentSpeed * flightTime;

        glTranslatef(x, y, 0.0f);
        DrawRocket();
    }

    glPopMatrix();
    glPopAttrib();
}
