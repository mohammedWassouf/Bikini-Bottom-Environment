#include "Common.h"
#include "KrustyKrab.h"
#include "KrabConfig.h"
#include "KrabGeometry.h"

namespace
{
    // A solid wall span made of contiguous coloured wooden boards.
    // Slim dark strips are the seams, not holes in the wall.
    // The local horizontal direction of the panel is X.
    void DrawBoardRun(float left, float right, float low, float high,
                      float z, int seed)
    {
        if (right <= left || high <= low) return;
        const int count = (int)ceilf((right - left) / 0.78f);
        const float step = (right - left) / count;
        const float seam = step * 0.045f;
        for (int i = 0; i < count; ++i)
        {
            const float a = left + i * step;
            const float b = (i == count - 1) ? right : left + (i + 1) * step;
            const float s = a + seam;
            const float tone = 0.94f + 0.022f * ((i * 3 + seed) % 6);

            glColor3f(0.45f, 0.28f, 0.15f);
            KrabGeometry::DrawClosedBoxAt((a + s) * 0.5f, low, z,
                                          s - a, high - low, Krab::WALL_THICKNESS);
            glColor3f(0.78f * tone, 0.55f * tone, 0.31f * tone);
            KrabGeometry::DrawClosedBoxAt((s + b) * 0.5f, low, z,
                                          b - s, high - low, Krab::WALL_THICKNESS);
        }
    }

    // Fill a bay around a rectangular aperture, leaving the hole empty.
    void DrawWindowBay(float left, float right, float holeLeft, float holeRight,
                       float holeBottom, float holeTop, float z, int seed)
    {
        DrawBoardRun(left, right, Krab::FLOOR_Y, holeBottom, z, seed);
        DrawBoardRun(left, right, holeTop, Krab::WALL_FILL_TOP_Y, z, seed + 2);
        DrawBoardRun(left, holeLeft, holeBottom, holeTop, z, seed + 1);
        DrawBoardRun(holeRight, right, holeBottom, holeTop, z, seed + 3);
    }

    // Closed wooden end panel below the elliptical roof. Each strip is a
    // pair of front/back quads, plus a curved top edge and a lower edge.
    void DrawGable(float xCenter)
    {
        const float x0 = xCenter - Krab::WALL_THICKNESS * 0.5f;
        const float x1 = xCenter + Krab::WALL_THICKNESS * 0.5f;
        const float radius = Krab::ROOF_RADIUS_Z - Krab::ROOF_SHELL_THICKNESS * 0.45f;
        const float rise = Krab::ROOF_RISE - Krab::ROOF_SHELL_THICKNESS * 0.45f;
        const float y = Krab::WALL_TOP_Y;
        const int n = 48;
        glBegin(GL_QUADS);
        for (int i = 0; i < n; ++i)
        {
            const float a = KrabGeometry::PI * i / n;
            const float b = KrabGeometry::PI * (i + 1) / n;
            const float za = radius * cosf(a);
            const float zb = radius * cosf(b);
            const float ya = y + rise * sinf(a);
            const float yb = y + rise * sinf(b);
            const float tone = (i % 3 == 0) ? 0.86f : ((i / 3) % 2 ? 1.02f : 0.96f);
            glColor3f(0.72f * tone, 0.48f * tone, 0.25f * tone);

            glNormal3f(1.0f, 0.0f, 0.0f);
            glVertex3f(x1, y, za); glVertex3f(x1, y, zb);
            glVertex3f(x1, yb, zb); glVertex3f(x1, ya, za);

            glNormal3f(-1.0f, 0.0f, 0.0f);
            glVertex3f(x0, y, zb); glVertex3f(x0, y, za);
            glVertex3f(x0, ya, za); glVertex3f(x0, yb, zb);

            const float m = (a + b) * 0.5f;
            float ny = sinf(m) / rise;
            float nz = cosf(m) / radius;
            float l = sqrtf(ny * ny + nz * nz);
            glNormal3f(0.0f, ny / l, nz / l);
            glVertex3f(x0, ya, za); glVertex3f(x1, ya, za);
            glVertex3f(x1, yb, zb); glVertex3f(x0, yb, zb);
        }
        glNormal3f(0.0f, -1.0f, 0.0f);
        glVertex3f(x0, y, -radius); glVertex3f(x1, y, -radius);
        glVertex3f(x1, y,  radius); glVertex3f(x0, y,  radius);
        glEnd();
    }

    void DrawRoofRib(float x0, float x1)
    {
        const float y = Krab::WALL_TOP_Y;
        const float r = Krab::ROOF_RADIUS_Z + Krab::RIB_RADIUS_ADD;
        const float h = Krab::ROOF_RISE + Krab::RIB_RISE;
        const float ir = Krab::ROOF_RADIUS_Z - 0.04f;
        const float ih = Krab::ROOF_RISE - 0.04f;
        const int n = Krab::ROOF_BOARDS * Krab::ROOF_SEGMENTS_PER_BOARD;

        glColor3f(0.85f, 0.62f, 0.34f);
        KrabGeometry::DrawArchSurface(x0, x1, y, r, h,
                                      0.0f, KrabGeometry::PI, n, false);
        glColor3f(0.56f, 0.35f, 0.18f);
        KrabGeometry::DrawArchEnd(x0, y, r, h, ir, ih, n, false);
        KrabGeometry::DrawArchEnd(x1, y, r, h, ir, ih, n, true);
        KrabGeometry::DrawArchEaves(x0, x1, y - 0.002f, r, ir);
    }
}

void KrustyKrab::DrawExterior() const
{
    DrawFrontWall();
    DrawBackWall();
    DrawSideWalls();
    DrawGableEnds();
    DrawRoof();
}

void KrustyKrab::DrawFrontWall() const
{
    const float edge = Krab::WIDTH * 0.5f - Krab::POST_SIZE;
    const float doorOuter = Krab::ENTRY_WIDTH * 0.5f + Krab::POST_SIZE;
    const float z = Krab::FRONT_PLANE_Z;

    // The green doorway from stage 1 remains unobstructed.
    DrawWindowBay(-edge, -doorOuter, -Krab::FRONT_WINDOW_OUTER_X,
                  -Krab::FRONT_WINDOW_INNER_X,
                  Krab::FRONT_WINDOW_BOTTOM_Y, Krab::FRONT_WINDOW_TOP_Y, z, 0);
    DrawWindowBay(doorOuter, edge, Krab::FRONT_WINDOW_INNER_X,
                  Krab::FRONT_WINDOW_OUTER_X,
                  Krab::FRONT_WINDOW_BOTTOM_Y, Krab::FRONT_WINDOW_TOP_Y, z, 2);

    // Fill only ABOVE the existing entrance lintel, not the doorway.
    DrawBoardRun(-doorOuter, doorOuter,
                 Krab::FLOOR_Y + Krab::ENTRY_HEIGHT + Krab::BEAM_HEIGHT,
                 Krab::WALL_FILL_TOP_Y, z, 1);
}

void KrustyKrab::DrawBackWall() const
{
    const float edge = Krab::WIDTH * 0.5f - Krab::POST_SIZE;
    DrawBoardRun(-edge, edge, Krab::FLOOR_Y, Krab::WALL_FILL_TOP_Y,
                 -Krab::FRONT_PLANE_Z, 4);
}

void KrustyKrab::DrawSideWalls() const
{
    const float edge = Krab::DEPTH * 0.5f - Krab::POST_SIZE;
    for (int side = -1; side <= 1; side += 2)
    {
        // Reuse the X-oriented window bay routine after rotating it by 90
        // degrees. Its local X maps to -Z in the restaurant's space.
        glPushMatrix();
        glTranslatef(side * Krab::SIDE_PLANE_X, 0.0f, 0.0f);
        glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
        DrawWindowBay(-edge, 0.0f, -Krab::SIDE_WINDOW_OUTER_Z,
                      -Krab::SIDE_WINDOW_INNER_Z,
                      Krab::SIDE_WINDOW_BOTTOM_Y, Krab::SIDE_WINDOW_TOP_Y,
                      0.0f, 1);
        DrawWindowBay(0.0f, edge, Krab::SIDE_WINDOW_INNER_Z,
                      Krab::SIDE_WINDOW_OUTER_Z,
                      Krab::SIDE_WINDOW_BOTTOM_Y, Krab::SIDE_WINDOW_TOP_Y,
                      0.0f, 2);
        glPopMatrix();
    }
}

void KrustyKrab::DrawGableEnds() const
{
    DrawGable(-Krab::SIDE_PLANE_X);
    DrawGable( Krab::SIDE_PLANE_X);
}

void KrustyKrab::DrawRoof() const
{
    const float halfX = Krab::WIDTH * 0.5f + Krab::ROOF_OVERHANG_X;
    const float y = Krab::WALL_TOP_Y;
    const float r = Krab::ROOF_RADIUS_Z;
    const float h = Krab::ROOF_RISE;
    const float ir = r - Krab::ROOF_SHELL_THICKNESS;
    const float ih = h - Krab::ROOF_SHELL_THICKNESS;
    const int count = Krab::ROOF_BOARDS;
    const int segments = count * Krab::ROOF_SEGMENTS_PER_BOARD;

    // The outer shell is divided into 24 longitudinal wooden boards.
    // Each board has a narrow dark joint and smooth analytic normals.
    for (int i = 0; i < count; ++i)
    {
        const float a = KrabGeometry::PI * i / count;
        const float b = KrabGeometry::PI * (i + 1) / count;
        const float joint = a + (b - a) * 0.055f;
        const float tone = 0.90f + 0.032f * ((i * 5 + 2) % 6);

        glColor3f(0.37f, 0.22f, 0.115f);
        KrabGeometry::DrawArchSurface(-halfX, halfX, y, r, h,
                                      a, joint, 1, false);
        glColor3f(0.66f * tone, 0.40f * tone, 0.205f * tone);
        KrabGeometry::DrawArchSurface(-halfX, halfX, y, r, h,
                                      joint, b, Krab::ROOF_SEGMENTS_PER_BOARD, false);
    }

    // A separate inward-facing surface is visible from inside the room.
    glColor3f(0.53f, 0.34f, 0.19f);
    KrabGeometry::DrawArchSurface(-halfX, halfX, y, ir, ih,
                                  0.0f, KrabGeometry::PI, segments, true);

    glColor3f(0.58f, 0.37f, 0.19f);
    KrabGeometry::DrawArchEnd(-halfX, y, r, h, ir, ih, segments, false);
    KrabGeometry::DrawArchEnd( halfX, y, r, h, ir, ih, segments, true);
    KrabGeometry::DrawArchEaves(-halfX, halfX, y, r, ir);

    // Raised curved structural edge ribs, not imported models.
    const float ribWidth = 0.36f;
    DrawRoofRib(-halfX - 0.035f, -halfX + ribWidth);
    DrawRoofRib( halfX - ribWidth, halfX + 0.035f);
}
