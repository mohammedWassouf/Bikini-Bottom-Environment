#ifndef KRAB_DETAILS_H
#define KRAB_DETAILS_H

// Small hand-built primitives used throughout the restaurant.
// No GLUT, shaders, model files or third-party dependencies.
namespace KrabDetail
{
    void Color(float r, float g, float b);
    void Box(float x,float y,float z,float w,float h,float d);
    void Cylinder(float x,float y,float z,float bottom,float top,float h,int n=32);
    void Sphere(float x,float y,float z,float rx,float ry,float rz,int n=24);
    void Torus(float x,float y,float z,float major,float minor,int n=40);
    void Rod(float ax,float ay,float az,float bx,float by,float bz,float radius);
    void Text(const char* s,float x,float y,float z,float pixel); // centred, +Z
    void Metal(bool on);
    void Burger(float x,float y,float z,float scale);
    void Plate(float x,float y,float z,float radius);
    void Bottle(float x,float y,float z,float r,float g,float b);
    void Lamp(float x,float y,float z,float ceilingY,bool lit=true);
    float CeilingY(float z);
    void LifeRing(float x,float y,float z,float radius);
}
#endif
