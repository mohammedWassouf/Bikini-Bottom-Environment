#ifndef HOME1_H
#define HOME1_H

#ifdef _WIN32
#include <windows.h>   // لازم قبل gl.h على ويندوز
#endif
#include <GL/gl.h>

struct Home1Textures
{
    GLuint stoneWall;
    GLuint woodDoor;
    GLuint trimBlue;
    GLuint steppingStone;

    Home1Textures()
        : stoneWall(0), woodDoor(0), trimBlue(0), steppingStone(0)
    {
    }
};

struct Home1Config
{
    float centerX;
    float centerZ;
    float baseY;
    float yawDegrees;
    float scale;
    bool enableDoorBlend;

    Home1Config()
        : centerX(-575.0f), centerZ(575.0f), baseY(2.0f),
        yawDegrees(35.0f), scale(1.0f), enableDoorBlend(true)
    {
    }
};

bool initializeHome1(const Home1Textures& textures = Home1Textures());
void setHome1Textures(const Home1Textures& textures);
void drawHome1(const Home1Config& config = Home1Config());
void cleanupHome1();

// الباب
void toggleHome1Door();                 // فتح / إغلاق
void updateHome1(float deltaSeconds);   // حركة الباب، استدعها كل إطار

// ترجع false إذا الحركة رح تخترق جدار البيت أو الباب المسكر
bool home1CanMove(float oldX, float oldZ, float newX, float newZ,
    const Home1Config& config = Home1Config());

#endif