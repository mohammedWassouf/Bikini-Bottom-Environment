#include "Common.h"
#include "KrabCollision.h"
#include "KrabConfig.h"
#include "KrabGeometry.h"
#include "Lot.h"

namespace KrabCollision
{
    Point WorldToLocal(const Lot& lot,const Point& p)
    {
        float a=lot.facing*KrabGeometry::PI/180,dx=p.x-lot.x,dz=p.z-lot.z;
        return Point(dx*cosf(a)-dz*sinf(a),p.y,dx*sinf(a)+dz*cosf(a));
    }
    Point LocalToWorld(const Lot& lot,const Point& p)
    {
        float x,z;lot.LocalToWorld(p.x,p.z,x,z);return Point(x,p.y,z);
    }
    static bool Box(const Point& p,float x,float y,float z,float w,float h,float d)
    {
        return fabsf(p.x-x)<w*.5f+Krab::PLAYER_RADIUS &&
               p.y>y-Krab::PLAYER_VERTICAL_RADIUS && p.y<y+h+Krab::PLAYER_VERTICAL_RADIUS &&
               fabsf(p.z-z)<d*.5f+Krab::PLAYER_RADIUS;
    }
    static bool Round(const Point& p,float x,float bottom,float z,float radius,float height)
    {
        float dx=p.x-x,dz=p.z-z,r=radius+Krab::PLAYER_RADIUS;
        return dx*dx+dz*dz<r*r && p.y>bottom-Krab::PLAYER_VERTICAL_RADIUS && p.y<bottom+height+Krab::PLAYER_VERTICAL_RADIUS;
    }
    static bool Leaf(const Point& p,float hx,float hz,float angle,float width,float height,int direction)
    {
        float a=angle*KrabGeometry::PI/180,dx=p.x-hx,dz=p.z-hz;
        Point q(dx*cosf(a)-dz*sinf(a),p.y,dx*sinf(a)+dz*cosf(a));
        return Box(q,direction*width*.5f,Krab::FLOOR_Y,0,width,height,Krab::DOOR_THICKNESS);
    }
    bool FrontDoorHits(const Point& p,float angle)
    {
        float w=Krab::ENTRY_WIDTH*.5f;
        return Leaf(p,-w,Krab::DOOR_Z,-angle,w,Krab::ENTRY_HEIGHT,1)
            || Leaf(p,w,Krab::DOOR_Z,angle,w,Krab::ENTRY_HEIGHT,-1);
    }
    bool StaffDoorHits(const Point& p,float angle)
    {
        return Leaf(p,Krab::STAFF_X+Krab::STAFF_WIDTH*.5f,Krab::PARTITION_Z,angle,
                    Krab::STAFF_WIDTH,Krab::STAFF_HEIGHT,-1);
    }
    static bool Roof(const Point& p)
    {
        const float h=Krab::PLAYER_RADIUS,v=Krab::PLAYER_VERTICAL_RADIUS,y=p.y-Krab::WALL_TOP_Y;
        if(fabsf(p.x)>Krab::WIDTH*.5f+Krab::ROOF_OVERHANG_X+.035f+h || y< -v) return false;
        // Collision shell: a carefully expanded outer ellipse and contracted inner ellipse.
        // The hollow interior remains traversable; the solid roof cannot be crossed.
        float zz=fabsf(p.z), yy=y>0?y:0;
        float orad=Krab::ROOF_RADIUS_Z+Krab::RIB_RADIUS_ADD+h;
        float oh=Krab::ROOF_RISE+Krab::RIB_RISE+v;
        float irad=Krab::ROOF_RADIUS_Z-Krab::ROOF_SHELL_THICKNESS-h;
        float ih=Krab::ROOF_RISE-Krab::ROOF_SHELL_THICKNESS-v;
        float out=(zz/orad)*(zz/orad)+(yy/oh)*(yy/oh);
        float in=(zz/irad)*(zz/irad)+(yy/ih)*(yy/ih);
        if(out<=1 && in>=1)return true;
        // Solid gable ends fill the arch, unlike the hollow curved roof.
        if(out<=1 && fabsf(fabsf(p.x)-Krab::SIDE_PLANE_X)<Krab::WALL_THICKNESS*.5f+h && y> -v)return true;
        return false;
    }
    bool Blocked(const Point& p,float frontAngle,float staffAngle)
    {
        // The independent sign reaches above and slightly outside the building.
        // Check before the old broad reject; conservative shell bounds allow
        // normal ground-level walking around the narrow pole.
        if(Round(p,Krab::SIGN_X,.04f,Krab::SIGN_Z,Krab::SIGN_BASE_RADIUS,.34f) ||
           Round(p,Krab::SIGN_X,.20f,Krab::SIGN_Z,Krab::SIGN_POLE_RADIUS,Krab::SIGN_HINGE_Y) ||
           Box(p,Krab::SIGN_X,Krab::SIGN_HINGE_Y,Krab::SIGN_Z+.30f,5.75f,4.90f,.78f) ||
           Box(p,Krab::SIGN_X-1.96f,Krab::SIGN_HINGE_Y-.85f,Krab::SIGN_Z+.46f,4.35f,1.45f,2.24f))
            return true;
        // Fast reject when far from this restaurant; the rest of the city is unaffected.
        if(fabsf(p.x)>13.0f || fabsf(p.z)>10.8f || p.y>12.2f)return false;
        const float fy=Krab::FLOOR_Y,wall=Krab::WALL_HEIGHT,hw=Krab::WIDTH*.5f,
                    w=Krab::WALL_THICKNESS, gap=Krab::ENTRY_WIDTH*.5f;
        if(Box(p,0,Krab::BASE_Y,0,Krab::WIDTH,Krab::FLOOR_THICKNESS,Krab::DEPTH))return true;
        // All window apertures become solid collision surfaces after being glazed.
        if(Box(p,0,fy,-Krab::FRONT_PLANE_Z,Krab::WIDTH,wall,w))return true;
        if(Box(p,-Krab::SIDE_PLANE_X,fy,0,w,wall,Krab::DEPTH)||
           Box(p, Krab::SIDE_PLANE_X,fy,0,w,wall,Krab::DEPTH))return true;
        if(Box(p,-(hw+gap)*.5f,fy,Krab::FRONT_PLANE_Z,hw-gap,wall,Krab::POST_SIZE)||
           Box(p, (hw+gap)*.5f,fy,Krab::FRONT_PLANE_Z,hw-gap,wall,Krab::POST_SIZE)||
           Box(p,0,fy+Krab::ENTRY_HEIGHT,Krab::FRONT_PLANE_Z,Krab::ENTRY_WIDTH,wall-Krab::ENTRY_HEIGHT,w))return true;
        if(Roof(p)||FrontDoorHits(p,frontAngle)||StaffDoorHits(p,staffAngle))return true;

        // Partition: staff doorway is passable when opened; service opening lies above the sill.
        float st=Krab::STAFF_X-Krab::STAFF_WIDTH*.5f,sr=Krab::STAFF_X+Krab::STAFF_WIDTH*.5f,sw=Krab::SERVICE_HALF_WIDTH;
        float top=Krab::PARTITION_TOP,z=Krab::PARTITION_Z;
        if(Box(p,(-hw-sw)*.5f,fy,z,hw-sw,top-fy,.23f)||
           Box(p,(sw+st)*.5f,fy,z,st-sw,top-fy,.23f)||
           Box(p,(sr+hw)*.5f,fy,z,hw-sr,top-fy,.23f)||
           Box(p,0,fy,z,2*sw,Krab::SERVICE_BOTTOM-fy,.72f)||
           Box(p,0,Krab::SERVICE_TOP,z,2*sw,top-Krab::SERVICE_TOP,.23f)||
           Box(p,Krab::STAFF_X,fy+Krab::STAFF_HEIGHT,z,Krab::STAFF_WIDTH,top-fy-Krab::STAFF_HEIGHT,.23f))return true;
        // Counter and register (conservative bounds for the curved hull).
        if(Box(p,Krab::COUNTER_X,fy,Krab::COUNTER_Z,Krab::COUNTER_WIDTH*1.035f,Krab::COUNTER_HEIGHT,Krab::COUNTER_DEPTH*1.035f) ||
           Box(p,Krab::COUNTER_X+.60f,fy+Krab::COUNTER_HEIGHT,Krab::COUNTER_Z+.10f,1.0f,.84f,.70f))return true;
        for(int i=0;i<4;++i){
            float x=Krab::TABLE_X[i],zz=Krab::TABLE_Z[i];
            if(Round(p,x,fy,zz,Krab::TABLE_RADIUS,Krab::TABLE_HEIGHT+.45f))return true;
            for(int j=0;j<4;++j){
                float a=j*KrabGeometry::PI*.5f;
                if(Round(p,x+Krab::SEAT_DISTANCE*cosf(a),fy,zz+Krab::SEAT_DISTANCE*sinf(a),Krab::SEAT_RADIUS,Krab::SEAT_HEIGHT+.08f))return true;
            }
        }
        const float eq[7][3]={{-8,2.30f,3.8f},{-5.2f,2.65f,1.75f},{-2.10f,2.78f,1.55f},{.65f,2.18f,1.60f},{3.35f,2.39f,1.95f},{6.10f,2.49f,2.05f},{8.5f,1.89f,1.80f}};
        for(int i=0;i<7;++i)if(Box(p,eq[i][0],fy,Krab::EQUIPMENT_Z,eq[i][1],eq[i][2],1.66f))return true;
        // Shelves/exhaust, ceiling lamps and yard props.
        if(Box(p,-.75f,3.22f,-6.57f,5.28f,2.62f,1.48f))return true;
        for(int i=0;i<3;++i){float sx=i==0?-5.2f:(i==1?4.0f:7.5f);if(Box(p,sx,2.89f,-6.99f,2.8f,.84f,.52f))return true;}
        for(int side=-1;side<=1;side+=2){
            if(Round(p,side*10.55f,.08f,6.65f,.46f,1.0f)||Round(p,side*10.65f,.08f,8.18f,.55f,1.12f))return true;
            if(Round(p,side*5.6f,4.52f,4.15f,.63f,.50f)||Round(p,side*5.6f,4.52f,.10f,.63f,.50f))return true;
        }
        if(Round(p,-4.3f,4.55f,-5,.63f,.5f)||Round(p,4.5f,4.55f,-5,.63f,.5f))return true;
        if(Box(p,0,6.30f,7.90f,10.8f,2.7f,.55f)||Round(p,-5.4f,8.65f,-3.9f,.54f,2.55f))return true;
        return false;
    }
    Point Resolve(const Point& previous,const Point& proposed,float fa,float sa)
    {
        float dx=proposed.x-previous.x,dy=proposed.y-previous.y,dz=proposed.z-previous.z;
        // Substeps limit tunnelling even when the existing camera uses Shift or high speed.
        float longest=fabsf(dx);if(fabsf(dy)>longest)longest=fabsf(dy);if(fabsf(dz)>longest)longest=fabsf(dz);
        int n=(int)ceilf(longest/.15f);if(n<1)n=1;
        Point p=previous;
        for(int i=0;i<n;++i){
            Point q(p.x+dx/n,p.y,p.z);if(!Blocked(q,fa,sa))p.x=q.x;
            q=Point(p.x,p.y+dy/n,p.z);if(!Blocked(q,fa,sa))p.y=q.y;
            q=Point(p.x,p.y,p.z+dz/n);if(!Blocked(q,fa,sa))p.z=q.z;
        }
        return p;
    }
}
