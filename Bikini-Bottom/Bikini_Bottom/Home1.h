#ifndef HOME1_H
#define HOME1_H

#ifdef _WIN32
#include <windows.h>   // لازم قبل gl.h على ويندوز
#endif
#include <GL/gl.h>

struct Home1Textures
{
    GLuint stoneWall = 0;
    GLuint woodDoor = 0;
    GLuint trimBlue = 0;
    GLuint steppingStone = 0;
};

struct Home1Config
{
    float centerX = -575.0f;
    float centerZ = 575.0f;
    float baseY = 2.0f;
    float yawDegrees = 35.0f;
    float scale = 1.0f;
    bool enableDoorBlend = true;
};

bool initializeHome1(const Home1Textures& textures = Home1Textures{});
void setHome1Textures(const Home1Textures& textures);
void drawHome1(const Home1Config& config = Home1Config{});
void cleanupHome1();

// الباب
void toggleHome1Door();                 // فتح / إغلاق
void updateHome1(float deltaSeconds);   // حركة الباب، استدعها كل إطار

// ترجع false إذا الحركة رح تخترق جدار البيت أو الباب المسكر
bool home1CanMove(float oldX, float oldZ, float newX, float newZ,
    const Home1Config& config = Home1Config{});

#endif