#include "Home1.h"

#include <GL/glu.h>
#include <cmath>

namespace
{
    Home1Textures g_textures;
    bool g_initialized = false;
    bool g_doorWantsOpen = false;
    float g_doorAngle = 0.0f;          // 0 مسكر، 100 مفتوح

    const float PI = 3.14159265f;
    const float DOOR_HALF = 42.0f;
    const float DOOR_RECT = 92.0f;
    const float ROOM_H = 200.0f;       // ارتفاع سقف الغرفة
    const float LOWER_H = 260.0f;
    const float WALL_T = 4.0f;         // سماكة الجدار
    const float SLANT = 5.93f;         // ميلان الجدار بالدرجات

    // نصف قطر البيت عند ارتفاع y
    float wallRadius(float y) { return 155.0f - 27.0f * y / LOWER_H; }

    void setColorOrWhiteIfTextured(GLuint tex, float r, float g, float b, float a = 1.0f)
    {
        if (tex != 0)
        {
            glEnable(GL_TEXTURE_2D);
            glBindTexture(GL_TEXTURE_2D, tex);
            glColor4f(1.0f, 1.0f, 1.0f, a);
        }
        else
        {
            glDisable(GL_TEXTURE_2D);
            glColor4f(r, g, b, a);
        }
    }

    void drawBox(float w, float h, float d)
    {
        const float x = w * 0.5f, z = d * 0.5f;
        const float v[8][3] = { {-x,0,z},{x,0,z},{x,h,z},{-x,h,z},
                               {-x,0,-z},{x,0,-z},{x,h,-z},{-x,h,-z} };
        const int f[6][4] = { {0,1,2,3},{5,4,7,6},{4,0,3,7},{1,5,6,2},{3,2,6,7},{4,5,1,0} };
        const float n[6][3] = { {0,0,1},{0,0,-1},{-1,0,0},{1,0,0},{0,1,0},{0,-1,0} };
        const float uv[4][2] = { {0,0},{1,0},{1,1},{0,1} };

        glBegin(GL_QUADS);
        for (int i = 0; i < 6; ++i)
        {
            glNormal3fv(n[i]);
            for (int k = 0; k < 4; ++k)
            {
                glTexCoord2fv(uv[k]);
                glVertex3fv(v[f[i][k]]);
            }
        }
        glEnd();
    }

    // صندوق لأثاث الغرفة، بتظليل يدوي حتى ما يطلع معتم
    void roomBox(float cx, float y, float cz, float w, float h, float d,
        float r, float g, float b)
    {
        const float x0 = cx - w / 2, x1 = cx + w / 2;
        const float y1 = y + h;
        const float z0 = cz - d / 2, z1 = cz + d / 2;

        glDisable(GL_TEXTURE_2D);
        glBegin(GL_QUADS);
        glColor3f(r, g, b); // فوق
        glVertex3f(x0, y1, z1); glVertex3f(x1, y1, z1); glVertex3f(x1, y1, z0); glVertex3f(x0, y1, z0);
        glColor3f(r * 0.85f, g * 0.85f, b * 0.85f); // أمام وخلف
        glVertex3f(x0, y, z1); glVertex3f(x1, y, z1); glVertex3f(x1, y1, z1); glVertex3f(x0, y1, z1);
        glVertex3f(x1, y, z0); glVertex3f(x0, y, z0); glVertex3f(x0, y1, z0); glVertex3f(x1, y1, z0);
        glColor3f(r * 0.65f, g * 0.65f, b * 0.65f); // الجوانب
        glVertex3f(x0, y, z0); glVertex3f(x0, y, z1); glVertex3f(x0, y1, z1); glVertex3f(x0, y1, z0);
        glVertex3f(x1, y, z1); glVertex3f(x1, y, z0); glVertex3f(x1, y1, z0); glVertex3f(x1, y1, z1);
        glColor3f(r * 0.5f, g * 0.5f, b * 0.5f); // تحت
        glVertex3f(x0, y, z0); glVertex3f(x1, y, z0); glVertex3f(x1, y, z1); glVertex3f(x0, y, z1);
        glEnd();
    }

    // هل النقطة ضمن فتحة الباب أو الشباك؟
    bool isOpening(float x, float y, float z)
    {
        if (z > 0 && std::fabs(x) < DOOR_HALF)
        {
            const float dy = y - DOOR_RECT;
            if (y < DOOR_RECT || x * x + dy * dy < DOOR_HALF * DOOR_HALF)
                return true;
        }
        return x > 0 && std::fabs(z) < 30.0f && y > 70.0f && y < 140.0f; // الشباك
    }

    // جدار دائري مائل مع الفتحات
    void drawShell(float inset, float height, bool inside)
    {
        const int segs = 180;
        const float dy = 2.0f;
        glBegin(GL_QUADS);
        for (float y = 0.0f; y < height - 0.1f; y += dy)
        {
            const float r0 = wallRadius(y) - inset;
            const float r1 = wallRadius(y + dy) - inset;
            for (int i = 0; i < segs; ++i)
            {
                const float a0 = 2 * PI * i / segs;
                const float a1 = 2 * PI * (i + 1) / segs;
                const float am = (a0 + a1) / 2;
                if (isOpening(r0 * std::sin(am), y + dy / 2, r0 * std::cos(am)))
                    continue;

                if (inside) // أخضر مع تدرج خفيف
                {
                    const float s = 0.85f + 0.15f * std::cos(am);
                    glColor3f(0.36f * s, 0.52f * s, 0.34f * s);
                }

                const float sign = inside ? -1.0f : 1.0f;
                glNormal3f(sign * std::sin(am), sign * 0.1f, sign * std::cos(am));
                glTexCoord2f(float(i) / segs * 4, y / height);
                glVertex3f(r0 * std::sin(a0), y, r0 * std::cos(a0));
                glTexCoord2f(float(i + 1) / segs * 4, y / height);
                glVertex3f(r0 * std::sin(a1), y, r0 * std::cos(a1));
                glTexCoord2f(float(i + 1) / segs * 4, (y + dy) / height);
                glVertex3f(r1 * std::sin(a1), y + dy, r1 * std::cos(a1));
                glTexCoord2f(float(i) / segs * 4, (y + dy) / height);
                glVertex3f(r1 * std::sin(a0), y + dy, r1 * std::cos(a0));
            }
        }
        glEnd();
    }

    void drawStoneBody()
    {
        // الجزء السفلي: قشرة خارجية مفتوحة مكان الباب والشباك
        setColorOrWhiteIfTextured(g_textures.stoneWall, 0.14f, 0.27f, 0.34f);
        drawShell(0.0f, LOWER_H, false);

        // الجزء العلوي
        GLUquadric* quad = gluNewQuadric();
        gluQuadricTexture(quad, GL_TRUE);
        glPushMatrix();
        glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
        glTranslatef(0.0f, 0.0f, LOWER_H);
        gluCylinder(quad, 128.0, 114.0, 280.0, 36, 4);
        glTranslatef(0.0f, 0.0f, 280.0f);
        gluDisk(quad, 0.0, 114.0, 36, 1);
        glPopMatrix();
        gluDeleteQuadric(quad);
    }

    // نقطة على إطار الباب، ملاصقة لانحناء الجدار
    void putFramePoint(float x, float y, float offset)
    {
        const float r = wallRadius(y) + offset;
        glVertex3f(x, y, std::sqrt(r * r - x * x));
    }

    // إطار الباب (يغطي حواف الفتحة من برا ومن جوا)
    void drawDoorFrame(float offset)
    {
        const int arc = 24;

        glDisable(GL_TEXTURE_2D);
        glColor3f(0.08f, 0.12f, 0.16f);
        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= 10; ++i)            // الطرف اليمين
        {
            const float y = DOOR_RECT * i / 10;
            putFramePoint(DOOR_HALF - 3, y, offset); putFramePoint(DOOR_HALF + 8, y, offset);
        }
        for (int i = 0; i <= arc; ++i)           // القوس
        {
            const float t = PI * i / arc;
            putFramePoint((DOOR_HALF - 3) * std::cos(t), DOOR_RECT + (DOOR_HALF - 3) * std::sin(t), offset);
            putFramePoint((DOOR_HALF + 8) * std::cos(t), DOOR_RECT + (DOOR_HALF + 8) * std::sin(t), offset);
        }
        for (int i = 10; i >= 0; --i)            // الطرف اليسار
        {
            const float y = DOOR_RECT * i / 10;
            putFramePoint(-DOOR_HALF + 3, y, offset); putFramePoint(-DOOR_HALF - 8, y, offset);
        }
        glEnd();
    }

    // نقطة على وجه الباب مع إحداثيات الإكساء
    void putDoorPoint(float x, float y, float z)
    {
        glTexCoord2f(x / (2 * DOOR_HALF) + 0.5f, y / (DOOR_RECT + DOOR_HALF));
        glVertex3f(x, y, z);
    }

    void drawDoorFace(float z)
    {
        const int segs = 24;
        glBegin(GL_POLYGON);
        glNormal3f(0.0f, 0.0f, z > 0 ? 1.0f : -1.0f);
        putDoorPoint(-DOOR_HALF, 0.0f, z);
        putDoorPoint(DOOR_HALF, 0.0f, z);
        for (int i = 0; i <= segs; ++i)
        {
            const float t = PI * i / segs;
            putDoorPoint(DOOR_HALF * std::cos(t), DOOR_RECT + DOOR_HALF * std::sin(t), z);
        }
        glEnd();
    }
    void drawArchedDoor()
    {
        drawDoorFrame(1.0f);
        drawDoorFrame(-WALL_T - 1.0f);

        glPushMatrix();
        glTranslatef(0.0f, 0.0f, 157.0f);
        glRotatef(-SLANT, 1.0f, 0.0f, 0.0f);
        // الدوران حول الطرف اليسار (المفصلة)
        glTranslatef(-DOOR_HALF, 0.0f, 0.0f);
        glRotatef(-g_doorAngle, 0.0f, 1.0f, 0.0f);
        glTranslatef(DOOR_HALF, 0.0f, 0.0f);

        setColorOrWhiteIfTextured(g_textures.woodDoor, 0.80f, 0.58f, 0.24f);
        drawDoorFace(2.0f);
        setColorOrWhiteIfTextured(g_textures.woodDoor, 0.62f, 0.43f, 0.17f);
        drawDoorFace(-2.0f);

        // المقبض من الجهتين
        glDisable(GL_TEXTURE_2D);
        glColor3f(0.75f, 0.78f, 0.82f);
        GLUquadric* knob = gluNewQuadric();
        const float knobZ[2] = { -6.0f, 6.0f };
        for (int i = 0; i < 2; ++i)
        {
            glPushMatrix();
            glTranslatef(DOOR_HALF * 0.65f, DOOR_RECT * 0.55f, knobZ[i]);
            gluSphere(knob, 5.0, 12, 12);
            glPopMatrix();
        }
        gluDeleteQuadric(knob);
        glPopMatrix();
    }

    // نقطة على الأرضية، مقصوصة على الدائرة
    void putFloorPoint(float x, float z)
    {
        const float d = std::sqrt(x * x + z * z);
        const float k = d > 153.0f ? 153.0f / d : 1.0f;
        glVertex3f(x * k, 0.6f, z * k);
    }

    void drawFloorAndCeiling()
    {
        glDisable(GL_TEXTURE_2D);

        // أرضية بلاط، والأطراف مقصوصة على شكل دائرة
        glBegin(GL_QUADS);
        for (int i = -16; i < 16; ++i)
            for (int j = -16;j < 16; ++j)
            {
                const float x = i * 10.0f, z = j * 10.0f;
                const bool dark = (((i + 18) / 3) + ((j + 18) / 3)) % 2 == 0;
                glColor3f(dark ? 0.66f : 0.76f, dark ? 0.42f : 0.51f, dark ? 0.62f : 0.70f);
                putFloorPoint(x, z + 10); putFloorPoint(x + 10, z + 10);
                putFloorPoint(x + 10, z); putFloorPoint(x, z);
            }
        glEnd();

            // السقف
            glColor3f(0.55f, 0.65f, 0.48f);
        glBegin(GL_TRIANGLE_FAN);
        glVertex3f(0.0f, ROOM_H, 0.0f);
        for (int i = 0; i <= 60; ++i)
        {
            const float a = 2 * PI * i / 60;
            glVertex3f(wallRadius(ROOM_H) * std::sin(a), ROOM_H, wallRadius(ROOM_H) * std::cos(a));
        }
        glEnd();
    }

    void drawSofa() // على الجدار اليسار
    {
        const float x = -92.0f;
        const float legZ[2] = { -55.0f, 55.0f };
        const float legX[2] = { -18.0f, 18.0f };
        for (int i = 0; i < 2; ++i)                               // الأرجل
            for (int j = 0; j < 2; ++j)
                roomBox(x + legX[j], 0, legZ[i], 7, 14, 7, 0.80f, 0.62f, 0.12f);

        roomBox(x, 14, 0, 44, 16, 106, 0.16f, 0.42f, 0.72f);      // المقعد
        roomBox(x - 18, 30, 0, 10, 36, 106, 0.18f, 0.48f, 0.78f); // الظهر
        roomBox(x - 18, 66, 0, 13, 7, 118, 0.95f, 0.78f, 0.18f);
        const float armZ[2] = { -58.0f, 58.0f };
        for (int i = 0; i < 2; ++i)                               // المساند
            roomBox(x, 14, armZ[i], 46, 34, 10, 0.95f, 0.78f, 0.18f);
    }

    void drawBookshelf() // على الجدار المقابل للباب
    {
        const float z = -114.0f;
        roomBox(0, 0, z - 10, 90, 130, 3, 0.55f, 0.40f, 0.10f);   // الظهر
        const float sideX[2] = { -45.0f, 45.0f };
        for (int i = 0; i < 2; ++i)
            roomBox(sideX[i], 0, z, 7, 132, 24, 0.95f, 0.78f, 0.18f);
        for (int s = 0; s <= 4; ++s)                              // الرفوف
            roomBox(0, s * 31.0f, z, 90, 5, 24, 0.90f, 0.72f, 0.15f);

        const float col[5][3] = { {0.75f,0.15f,0.18f},{0.15f,0.55f,0.65f},{0.90f,0.75f,0.25f},
                                 {0.25f,0.50f,0.25f},{0.45f,0.25f,0.55f} };
        for (int s = 0; s < 4; ++s)
        {
            float x = -40.0f;
            for (int i = 0; x < 33.0f; ++i)
            {
                const float w = 5.0f + (i * 3 + s) % 4;
                const float h = 17.0f + (i * 5 + s * 3) % 8;
                const float* c = col[(i + s * 2) % 5];
                roomBox(x + w / 2, s * 31.0f + 5, z, w - 0.6f, h, 17, c[0], c[1], c[2]);
                x += w;
            }
        }
    }

    void drawPicture() // منظر بسيط على الحيط
    {
        glPushMatrix();
        glRotatef(135.0f, 0.0f, 1.0f, 0.0f);
        const float z = 136.0f;
        roomBox(0, 90, z, 50, 40, 3, 0.28f, 0.18f, 0.40f);        // الإطار
        roomBox(0, 95, z - 2, 40, 30, 1, 0.65f, 0.85f, 0.95f);    // السما
        roomBox(0, 95, z - 3, 40, 10, 1, 0.30f, 0.65f, 0.30f);    // العشب
        roomBox(-10, 112, z - 3, 8, 8, 1, 1.00f, 0.85f, 0.20f);   // الشمس
        glPopMatrix();
    }

    void drawWindow() // فتحة حقيقية بتطل لبرا + إطار
    {
        glPushMatrix();
        glTranslatef(wallRadius(105.0f) - 2.0f, 105.0f, 0.0f);
        glRotatef(SLANT, 0.0f, 0.0f, 1.0f);
        const float r = 0.90f, g = 0.72f, b = 0.18f;
        roomBox(0, 32, 0, 10, 10, 72, r, g, b);
        roomBox(0, -42, 0, 12, 10, 72, r, g, b);
        roomBox(0, -32, -32, 10, 64, 9, r, g, b);
        roomBox(0, -32, 32, 10, 64, 9, r, g, b);
        roomBox(0, -32, 0, 3, 64, 3, r, g, b);
        roomBox(0, -1.5f, 0, 3, 3, 56, r, g, b);
        glPopMatrix();
    }

    void drawInterior()
    {
        glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
        glDisable(GL_LIGHTING);
        glDisable(GL_TEXTURE_2D);
        drawShell(WALL_T, ROOM_H, true);
        drawFloorAndCeiling();
        drawSofa();
        drawBookshelf();
        drawPicture();
        drawWindow();
        glPopAttrib();
    }
    void drawBrowLedge()
    {
        glPushMatrix();
        glTranslatef(0.0f, 365.0f, 112.0f);
        setColorOrWhiteIfTextured(g_textures.trimBlue, 0.22f, 0.42f, 0.52f);
        drawBox(245.0f, 34.0f, 78.0f);
        glPopMatrix();
    }

    void drawNose()
    {
        glPushMatrix();
        glTranslatef(0.0f, 210.0f, 142.0f);
        setColorOrWhiteIfTextured(g_textures.stoneWall, 0.17f, 0.33f, 0.41f);

        const float topW = 28.0f, botW = 46.0f, h = 155.0f, topD = 42.0f, botD = 68.0f;

        glBegin(GL_QUADS);
        glNormal3f(0.0f, 0.2f, 1.0f);
        glVertex3f(-botW, 0, botD); glVertex3f(botW, 0, botD);
        glVertex3f(topW, h, topD);  glVertex3f(-topW, h, topD);
        glNormal3f(-1.0f, 0.0f, 0.0f);
        glVertex3f(-botW, 0, -10);  glVertex3f(-botW, 0, botD);
        glVertex3f(-topW, h, topD); glVertex3f(-topW, h, -10);
        glNormal3f(1.0f, 0.0f, 0.0f);
        glVertex3f(botW, 0, botD);  glVertex3f(botW, 0, -10);
        glVertex3f(topW, h, -10);   glVertex3f(topW, h, topD);
        glNormal3f(0.0f, -1.0f, 0.0f);
        glVertex3f(-botW, 0, -10);  glVertex3f(botW, 0, -10);
        glVertex3f(botW, 0, botD);  glVertex3f(-botW, 0, botD);
        glEnd();
        glPopMatrix();
    }

    void drawPortholeEye(float xOffset)
    {
        GLUquadric* quad = gluNewQuadric();
        glPushMatrix();
        glTranslatef(xOffset, 325.0f, 124.0f);

        setColorOrWhiteIfTextured(g_textures.trimBlue, 0.14f, 0.34f, 0.62f);
        gluCylinder(quad, 36.0, 36.0, 18.0, 24, 1);
        glTranslatef(0.0f, 0.0f, 18.0f);
        gluDisk(quad, 23.0, 36.0, 24, 1);

        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDisable(GL_TEXTURE_2D);
        glColor4f(0.45f, 0.78f, 0.96f, 0.55f);
        gluDisk(quad, 0.0, 23.0, 24, 1);
        glDisable(GL_BLEND);

        glPopMatrix();
        gluDeleteQuadric(quad);
    }

    void drawEars()
    {
        const int sides[2] = { -1, 1 };
        for (int i = 0; i < 2; ++i)
        {
            const int side = sides[i];
            glPushMatrix();
            glTranslatef(side * 145.0f, 225.0f, 10.0f);
            setColorOrWhiteIfTextured(g_textures.stoneWall, 0.15f, 0.30f, 0.38f);
            drawBox(36.0f, 135.0f, 78.0f);
            glPopMatrix();
        }
    }

    void drawSteppingStones()
    {
        for (int i = 0; i < 5; ++i)
        {
            const float t = static_cast<float>(i);
            glPushMatrix();
            glTranslatef(-t * 28.0f, 0.2f, 185.0f + t * 54.0f);
            glRotatef(-25.0f, 0.0f, 1.0f, 0.0f);
            setColorOrWhiteIfTextured(g_textures.steppingStone, 0.38f, 0.42f, 0.52f);
            drawBox(86.0f - t * 4.0f, 7.0f, 34.0f);
            glPopMatrix();
        }
    }

    // تحويل إحداثيات العالم إلى إحداثيات البيت المحلية
    void toLocal(float wx, float wz, const Home1Config& config, float a,
        float& x, float& z)
    {
        const float dx = (wx - config.centerX) / config.scale;
        const float dz = (wz - config.centerZ) / config.scale;
        x = dx * std::cos(a) - dz * std::sin(a);
        z = dx * std::sin(a) + dz * std::cos(a);
    }
} // namespace

bool initializeHome1(const Home1Textures& textures)
{
    g_textures = textures;
    g_initialized = true;
    return true;
}

void setHome1Textures(const Home1Textures& textures) { g_textures = textures; }

void toggleHome1Door() { g_doorWantsOpen = !g_doorWantsOpen; }

void updateHome1(float deltaSeconds)
{
    const float target = g_doorWantsOpen ? 100.0f : 0.0f;
    const float step = 120.0f * deltaSeconds; // درجة بالثانية
    if (std::fabs(target - g_doorAngle) <= step)
        g_doorAngle = target;
    else
        g_doorAngle += target > g_doorAngle ? step : -step;
}
bool home1CanMove(float oldX, float oldZ, float newX, float newZ, const Home1Config& config)
{
    const float a = config.yawDegrees * PI / 180.0f;
    float ox, oz, nx, nz;
    toLocal(oldX, oldZ, config, a, ox, oz);
    toLocal(newX, newZ, config, a, nx, nz);
    const float rOld = std::sqrt(ox * ox + oz * oz);
    const float rNew = std::sqrt(nx * nx + nz * nz);

    const bool inDoorway = g_doorAngle > 70.0f && nz > 0 && std::fabs(nx) < 28.0f;
    if (inDoorway)
        return true;

    return (rOld < 140.0f && rNew < 140.0f) || (rOld > 165.0f && rNew > 165.0f);
}

void drawHome1(const Home1Config& config)
{
    if (!g_initialized)
        initializeHome1();

    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_TEXTURE_BIT | GL_LIGHTING_BIT |
        GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_NORMALIZE);
    glDisable(GL_CULL_FACE);

    glPushMatrix();
    glTranslatef(config.centerX, config.baseY, config.centerZ);
    glRotatef(config.yawDegrees, 0.0f, 1.0f, 0.0f);
    glScalef(config.scale, config.scale, config.scale);

    drawStoneBody();
    drawInterior();
    drawBrowLedge();
    drawNose();
    drawEars();
    drawArchedDoor();
    // drawSteppingStones();
    drawPortholeEye(-56.0f); // الشفاف بالآخر
    drawPortholeEye(56.0f);

    glPopMatrix();
    glPopAttrib();
}

void cleanupHome1()
{
    g_textures = Home1Textures();
    g_initialized = false;
    g_doorWantsOpen = false;
    g_doorAngle = 0.0f;
}