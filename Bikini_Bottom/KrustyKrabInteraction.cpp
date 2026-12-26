#include "Common.h"
#include "KrustyKrab.h"
#include "KrabConfig.h"
#include "KrabCollision.h"
#include "Camera.h"
#include "Input.h"
#include "Lot.h"

namespace
{
    float Approach(float value,float target,float step)
    {
        if(value<target){value+=step;return value>target?target:value;}
        value-=step;return value<target?target:value;
    }
    void PointLight(GLenum light,float x,float y,float z,float r,float g,float b,float linear,float quad)
    {
        GLfloat pos[]={x,y,z,1};GLfloat diff[]={r,g,b,1};
        GLfloat spec[]={r*.65f,g*.65f,b*.65f,1};
        GLfloat amb[]={.035f,.035f,.025f,1};
        glLightfv(light,GL_POSITION,pos);glLightfv(light,GL_DIFFUSE,diff);
        glLightfv(light,GL_SPECULAR,spec);glLightfv(light,GL_AMBIENT,amb);
        glLightf(light,GL_CONSTANT_ATTENUATION,1.0f);glLightf(light,GL_LINEAR_ATTENUATION,linear);
        glLightf(light,GL_QUADRATIC_ATTENUATION,quad);glEnable(light);
    }
}

KrustyKrab::KrustyKrab():frontAngle(0),staffAngle(Krab::DOOR_OPEN_ANGLE),
                         frontOpen(false),staffOpen(true),lightsOn(true){}

void KrustyKrab::ApplyLights() const
{
    // IDs 1-4 are reserved temporarily while drawing the restaurant. The
    // DrawOpaque attribute stack restores scene lights before any other building.
    glDisable(GL_LIGHT1);glDisable(GL_LIGHT2);glDisable(GL_LIGHT3);glDisable(GL_LIGHT4);
    if(lightsOn){
        PointLight(GL_LIGHT1,-4.7f,4.55f,3.0f,.70f,.56f,.34f,.035f,.014f);
        PointLight(GL_LIGHT2,4.7f,4.55f,2.0f,.69f,.57f,.36f,.035f,.014f);
        PointLight(GL_LIGHT3,0,4.60f,-5.1f,.68f,.78f,.75f,.05f,.018f);
        PointLight(GL_LIGHT4,0,5.8f,8.4f,.42f,.34f,.17f,.09f,.025f);
    }
}

void KrustyKrab::Update(float dt,const Input& input,const Lot& lot,Camera& camera,
                         float oldX,float oldY,float oldZ)
{
    using namespace KrabCollision;
    // F6 is a convenient presentation shortcut, never changes the normal controls.
    if(input.WasPressed(VK_F6)){
        Point w=LocalToWorld(lot,Point(0,2.45f,12.4f));
        camera.SetPosition(w.x,w.y,w.z);camera.SetLook(lot.facing,0);
        return;
    }
    Point previous=WorldToLocal(lot,Point(oldX,oldY,oldZ));
    Point proposed=WorldToLocal(lot,Point(camera.x,camera.y,camera.z));
    float fdx=previous.x,fdz=previous.z-Krab::DOOR_Z;
    float sdx=previous.x-Krab::STAFF_X,sdz=previous.z-Krab::PARTITION_Z;
    float fd=fdx*fdx+fdz*fdz,sd=sdx*sdx+sdz*sdz;
    if(input.WasPressed('F')&&previous.y>Krab::FLOOR_Y&&previous.y<5.0f){
        if(fd<16&&fd<sd)frontOpen=!frontOpen;
        else if(sd<12.25f)staffOpen=!staffOpen;
    }
    if(input.WasPressed('L')&&fabsf(previous.x)<14.0f&&fabsf(previous.z)<13.0f)lightsOn=!lightsOn;
    // Prevent any moving door from sweeping through the camera. Test small increments.
    float want=Approach(frontAngle,frontOpen?Krab::DOOR_OPEN_ANGLE:0,85.0f*dt);
    if(!FrontDoorHits(previous,want))frontAngle=want;
    want=Approach(staffAngle,staffOpen?Krab::DOOR_OPEN_ANGLE:0,85.0f*dt);
    if(!StaffDoorHits(previous,want))staffAngle=want;
    Point accepted=Resolve(previous,proposed,frontAngle,staffAngle);
    Point w=LocalToWorld(lot,accepted);camera.SetPosition(w.x,w.y,w.z);
}
