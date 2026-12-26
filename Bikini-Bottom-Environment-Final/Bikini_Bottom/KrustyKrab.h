// KrustyKrab.h - The restaurant owns its local geometry.
// Complete procedural underwater restaurant.
#ifndef KRUSTY_KRAB_H
#define KRUSTY_KRAB_H

class TextureLibrary;
class Camera;
class Input;
class Lot;

class KrustyKrab
{
public:
    KrustyKrab();
    void Update(float dt, const Input& input, const Lot& lot, Camera& camera,
                float oldX, float oldY, float oldZ);
    void DrawTransparent(float localCamX,float localCamY,float localCamZ) const;
    // Called inside Lot::BeginLocalSpace() / EndLocalSpace().
    void DrawOpaque(TextureLibrary& textures, float lotDepth, float walkwayWidth) const;

private:
    float frontAngle, staffAngle;
    bool frontOpen, staffOpen, lightsOn;
    void ApplyLights() const;
    void DrawFacade() const;
    void DrawEntranceDoors() const;
    void DrawStaffDoor() const;
    void DrawDiningHall() const;
    void DrawCashier() const;
    void DrawKitchen() const;
    void DrawPartition() const;

    void DrawFoundation() const;
    void DrawFrame() const;
    void DrawEntranceFrame() const;

    // Stage 2 geometry (implemented in KrustyKrabExterior.cpp).
    void DrawExterior() const;
    void DrawFrontWall() const;
    void DrawBackWall() const;
    void DrawSideWalls() const;
    void DrawGableEnds() const;
    void DrawRoof() const;
    void DrawEntryPath(TextureLibrary& textures, float lotDepth, float walkwayWidth) const;
};

#endif
