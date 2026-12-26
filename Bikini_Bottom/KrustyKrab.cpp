#include "Common.h"
#include "KrustyKrab.h"
#include "KrabConfig.h"
#include "Shapes.h"
#include "Textures.h"
#include "WorldConfig.h"

// DrawBox starts at Y=0, centred on X/Z. This wrapper positions it
// without changing the modelview matrix for the next component.
static void BoxAt(float x, float y, float z,
                  float width, float height, float depth)
{
    glPushMatrix();
    glTranslatef(x, y, z);
    Shapes::DrawBox(width, height, depth);
    glPopMatrix();
}

void KrustyKrab::DrawOpaque(TextureLibrary& textures,
                            float lotDepth, float walkwayWidth) const
{
    // Preserve the caller's OpenGL state, including the bound texture,
    // current colour and material properties tracked by GL_COLOR_MATERIAL.
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_TEXTURE_BIT | GL_LIGHTING_BIT);

    DrawEntryPath(textures, lotDepth, walkwayWidth);
    glDisable(GL_TEXTURE_2D);

    ApplyLights();
    DrawFoundation();
    DrawFrame();
    DrawEntranceFrame();
    DrawExterior();
    DrawFacade();
    DrawEntranceDoors();
    DrawDiningHall();
    DrawCashier();
    DrawPartition();
    DrawKitchen();
    DrawStaffDoor();

    glPopAttrib();
}

void KrustyKrab::DrawFoundation() const
{
    glColor3f(0.61f, 0.39f, 0.21f);
    BoxAt(0.0f, Krab::BASE_Y, 0.0f,
          Krab::WIDTH, Krab::FLOOR_THICKNESS, Krab::DEPTH);
}

void KrustyKrab::DrawFrame() const
{
    const float halfW = Krab::WIDTH * 0.5f;
    const float halfD = Krab::DEPTH * 0.5f;
    const float post = Krab::POST_SIZE;
    const float cx = halfW - post * 0.5f;
    const float cz = halfD - post * 0.5f;
    const float topY = Krab::FLOOR_Y + Krab::WALL_HEIGHT;

    // Four wooden corner posts retained from the stage 1 scaffold.
    glColor3f(0.46f, 0.27f, 0.14f);
    for (int ix = -1; ix <= 1; ix += 2)
    {
        for (int iz = -1; iz <= 1; iz += 2)
        {
            BoxAt(ix * cx, Krab::FLOOR_Y, iz * cz,
                  post, Krab::WALL_HEIGHT - Krab::BEAM_HEIGHT, post);
        }
    }

    // Upper beams, kept inside the 20 x 15 footprint.
    glColor3f(0.56f, 0.34f, 0.17f);
    for (int side = -1; side <= 1; side += 2)
    {
        BoxAt(0.0f, topY - Krab::BEAM_HEIGHT, side * cz,
              Krab::WIDTH, Krab::BEAM_HEIGHT, post);
        BoxAt(side * cx, topY - Krab::BEAM_HEIGHT, 0.0f,
              post, Krab::BEAM_HEIGHT, Krab::DEPTH - 2.0f * post);
    }
}

void KrustyKrab::DrawEntranceFrame() const
{
    // The local front is +Z. This frame marks the future double door.
    // The clear gap (not the centre-to-centre distance) is ENTRY_WIDTH.
    const float halfD = Krab::DEPTH * 0.5f;
    const float post = Krab::POST_SIZE;
    const float x = Krab::ENTRY_WIDTH * 0.5f + post * 0.5f;
    const float z = halfD - post * 0.5f;
    const float height = Krab::ENTRY_HEIGHT;

    glColor3f(0.22f, 0.43f, 0.37f);
    BoxAt(-x, Krab::FLOOR_Y, z, post, height, post);
    BoxAt( x, Krab::FLOOR_Y, z, post, height, post);
    BoxAt(0.0f, Krab::FLOOR_Y + height, z,
          Krab::ENTRY_WIDTH + 2.0f * post, Krab::BEAM_HEIGHT, post);
}

void KrustyKrab::DrawEntryPath(TextureLibrary& textures,
                               float lotDepth, float walkwayWidth) const
{
    const float front = Krab::DEPTH * 0.5f;
    const float lotFront = lotDepth * 0.5f;
    if (lotFront <= front || walkwayWidth <= 0.0f)
        return;

    // Continue the existing Lot walkway from its edge to the front door.
    // Use the same height, width and road texture so the path is continuous.
    textures.road.Use();
    glColor3f(1.0f, 0.95f, 0.85f);

    // Match Scene::Draw()'s polygon offset for the original Lot walkway.
    // Otherwise the offset yard can visually cover this new path at a distance.
    glPushAttrib(GL_ENABLE_BIT | GL_POLYGON_BIT);
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(-1.0f, -1.0f);
    Shapes::DrawGroundRect(-walkwayWidth * 0.5f, front,
                            walkwayWidth * 0.5f, lotFront,
                            World::WALKWAY_Y, World::ROAD_TILE);
    glPopAttrib();
    glDisable(GL_TEXTURE_2D);
}
