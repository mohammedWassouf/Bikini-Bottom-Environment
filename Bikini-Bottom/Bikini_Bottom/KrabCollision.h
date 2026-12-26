#ifndef KRAB_COLLISION_H
#define KRAB_COLLISION_H
class Lot;
namespace KrabCollision
{
    struct Point
    {
        float x,y,z;
        Point(float px=0,float py=0,float pz=0):x(px),y(py),z(pz){}
    };
    Point WorldToLocal(const Lot& lot,const Point& p);
    Point LocalToWorld(const Lot& lot,const Point& p);
    bool FrontDoorHits(const Point& p,float angle);
    bool StaffDoorHits(const Point& p,float angle);
    bool Blocked(const Point& p,float frontAngle,float staffAngle);
    Point Resolve(const Point& previous,const Point& proposed,float frontAngle,float staffAngle);
}
#endif
