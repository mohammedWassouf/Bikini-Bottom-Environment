#include "Common.h"
#include "KrustyKrab.h"
#include "KrabConfig.h"
#include "KrabDetails.h"
#include "Shapes.h"

using namespace KrabDetail;
namespace
{
    void TileFloor()
    {
        float y=Krab::FLOOR_Y+.011f;
        for(int i=0;i<24;++i)for(int j=0;j<6;++j){
            float a=-9.6f+.8f*i,b=-7.20f+.70f*j;
            Color(.23f,.36f,.38f);Shapes::DrawGroundRect(a,b,a+.8f,b+.70f,y,1);
            if((i+j)%2)Color(.50f,.70f,.67f);else Color(.85f,.88f,.76f);
            Shapes::DrawGroundRect(a+.025f,b+.025f,a+.775f,b+.675f,y+.003f,1);
        }
    }
    void Cabinet(float x,float z,float w,float h,float depth)
    {
        float y=Krab::FLOOR_Y;
        Color(.24f,.49f,.47f);Box(x,y,z,w,h,depth);
        Color(.39f,.65f,.59f);Box(x-w*.25f,y+.18f,z+depth*.5f+.018f,w*.46f,h-.33f,.045f);
        Box(x+w*.25f,y+.18f,z+depth*.5f+.018f,w*.46f,h-.33f,.045f);
        Metal(true);Color(.73f,.80f,.76f);Rod(x-.13f,y+h*.54f,z+depth*.5f+.06f,x-.13f,y+h*.76f,z+depth*.5f+.10f,.035f);
        Rod(x+.13f,y+h*.54f,z+depth*.5f+.06f,x+.13f,y+h*.76f,z+depth*.5f+.10f,.035f);
        Color(.77f,.84f,.81f);Box(x,y+h,z,w+.14f,.12f,depth+.13f);Metal(false);
    }
    void Fridge(float x,float z)
    {
        float y=Krab::FLOOR_Y,d=1.57f;
        Color(.33f,.49f,.48f);Box(x,y,z,2.30f,3.80f,d);
        Metal(true);Color(.73f,.86f,.81f);Box(x,y+.09f,z+d*.5f+.07f,2.13f,2.47f,.14f);
        Box(x,y+2.63f,z+d*.5f+.07f,2.13f,1.06f,.14f);
        Color(.20f,.40f,.41f);Box(x+.75f,y+.70f,z+.94f,.12f,.70f,.12f);Box(x+.75f,y+2.88f,z+.94f,.12f,.45f,.12f);
        Color(.13f,.32f,.34f);Box(x-.4f,y+3.00f,z+.95f,.77f,.29f,.07f);
        Color(.74f,.99f,.71f);Text("COLD",x-.40f,y+3.06f,z+1.0f,.031f);
        Color(.33f,.47f,.47f);Box(x,y+3.79f,z,2.32f,.08f,d);Metal(false);
    }
    void Prep(float x,float z)
    {
        float y=Krab::FLOOR_Y;
        Cabinet(x,z,2.65f,1.26f,Krab::EQUIPMENT_DEPTH);
        float top=y+1.38f;
        Color(.7f,.44f,.22f);Box(x-.34f,top,z,.90f,.075f,.70f);
        Burger(x-.34f,top+.075f,z,.74f);
        Color(.65f,.72f,.66f);Box(x+.38f,top+.075f,z-.18f,.46f,.035f,.13f);
        Color(.20f,.25f,.23f);Box(x+.67f,top+.075f,z-.18f,.24f,.05f,.12f);
        Color(.90f,.79f,.50f);Cylinder(x+.66f,top,z+.28f,.15f,.15f,.20f,16);
        Color(.15f,.55f,.24f);Sphere(x+.66f,top+.20f,z+.28f,.15f,.10f,.14f,16);
    }
    void Grill(float x,float z)
    {
        float y=Krab::FLOOR_Y;
        Metal(true);Color(.42f,.54f,.55f);Box(x,y,z,2.65f,1.26f,1.48f);
        Color(.76f,.81f,.75f);Box(x,y+1.16f,z,2.78f,.12f,1.58f);
        Color(.12f,.17f,.18f);Box(x,y+1.28f,z,2.60f,.08f,1.40f);
        for(int i=0;i<15;++i){Color(.34f,.40f,.38f);Rod(x-1.17f+i*.166f,y+1.38f,z-.61f,x-1.17f+i*.166f,y+1.38f,z+.61f,.025f);}
        // Two patties on the grate with individual grill marks.
        for(int k=0;k<2;++k){float px=x-.60f+k*.90f;
            Color(.36f,.15f,.07f);Cylinder(px,y+1.41f,z,.28f,.28f,.09f,24);
            Color(.16f,.09f,.045f);
            for(int i=0;i<4;++i){float u=-.15f+i*.10f;Rod(px+u,y+1.505f,z-.17f,px+u,y+1.505f,z+.17f,.012f);}
        }
        Color(.26f,.32f,.32f);Box(x,y+.17f,z+.75f,2.43f,.61f,.04f);
        Color(.66f,.76f,.71f);Rod(x-.70f,y+.75f,z+.82f,x+.70f,y+.75f,z+.82f,.045f);
        for(int i=0;i<4;++i){Color(.12f,.20f,.19f);Sphere(x-.9f+.6f*i,y+1.03f,z+.78f,.12f,.12f,.09f,16);Color(.83f,.27f,.14f);Sphere(x-.9f+.6f*i,y+1.06f,z+.86f,.026f,.032f,.02f,12);}
        Metal(false);
    }
    void Oven(float x,float z)
    {
        float y=Krab::FLOOR_Y;
        Metal(true);Color(.47f,.59f,.58f);Box(x,y,z,2.1f,1.40f,1.48f);
        Color(.19f,.25f,.25f);Box(x,y+.13f,z+.76f,1.79f,.82f,.065f);
        Color(.08f,.17f,.18f);Box(x,y+.23f,z+.80f,1.43f,.55f,.035f);
        Color(.76f,.80f,.72f);Rod(x-.60f,y+.87f,z+.87f,x+.60f,y+.87f,z+.87f,.06f);
        Color(.71f,.79f,.75f);Box(x,y+1.40f,z,2.18f,.085f,1.55f);
        for(int i=0;i<2;++i)for(int j=0;j<2;++j){
            float px=x-.51f+i*1.02f,pz=z-.38f+j*.76f;
            Color(.14f,.19f,.19f);Cylinder(px,y+1.485f,pz,.30f,.30f,.06f,24);
            glPushMatrix();glTranslatef(px,y+1.555f,pz);glRotatef(90,1,0,0);
            Color(.70f,.37f,.16f);Torus(0,0,0,.21f,.025f,30);glPopMatrix();
        }
        for(int i=0;i<3;++i){Color(.13f,.23f,.23f);Sphere(x-.56f+.56f*i,y+1.20f,z+.79f,.10f,.10f,.08f,14);}
        Metal(false);
    }
    void Sink(float x,float z)
    {
        float y=Krab::FLOOR_Y,top=y+1.36f;
        Cabinet(x,z,2.25f,1.24f,1.48f);
        Metal(true);Color(.31f,.48f,.50f);Box(x,top+.004f,z,.96f,.033f,.76f);
        Color(.84f,.91f,.86f);
        Box(x-.56f,top,z,.12f,.095f,.90f);Box(x+.56f,top,z,.12f,.095f,.90f);
        Box(x,top,z-.43f,1.00f,.095f,.10f);Box(x,top,z+.43f,1.00f,.095f,.10f);
        Rod(x,top,z-.51f,x,top+.43f,z-.51f,.065f);
        Rod(x,top+.43f,z-.51f,x,top+.43f,z-.15f,.06f);
        Rod(x,top+.43f,z-.15f,x,top+.31f,z-.15f,.06f);
        Cylinder(x-.35f,top,z-.50f,.095f,.095f,.15f,16);Cylinder(x+.35f,top,z-.50f,.095f,.095f,.15f,16);
        Metal(false);Color(.83f,.83f,.57f);Box(x+.75f,top,z+.18f,.30f,.065f,.23f);
    }
    void Shelf(float x,float y,float z,float w)
    {
        Color(.57f,.37f,.19f);Box(x,y,z,w,.16f,.52f);
        Color(.24f,.40f,.40f);Box(x-w*.35f,y-.26f,z-.12f,.11f,.26f,.39f);Box(x+w*.35f,y-.26f,z-.12f,.11f,.26f,.39f);
        for(int i=0;i<4;++i){float px=x-w*.36f+i*w*.24f;
            Color(.70f+.06f*(i%2),.62f-.07f*(i%3),.25f+.10f*(i%2));Cylinder(px,y+.16f,z,.15f,.15f,.36f,16);
            Color(.83f,.88f,.79f);Cylinder(px,y+.52f,z,.16f,.16f,.055f,16);
            Color(.91f,.84f,.61f);Box(px,y+.24f,z+.155f,.22f,.16f,.015f);
        }
    }
}

void KrustyKrab::DrawPartition() const
{
    float y=Krab::FLOOR_Y,z=Krab::PARTITION_Z,top=Krab::PARTITION_TOP;
    float l=-9.65f,r=9.65f,dl=Krab::STAFF_X-Krab::STAFF_WIDTH*.5f,dr=Krab::STAFF_X+Krab::STAFF_WIDTH*.5f,s=Krab::SERVICE_HALF_WIDTH;
    Color(.22f,.46f,.45f);
    // Solid independent kitchen wall; only the service opening and staff door are absent.
    Box((l-s)*.5f,y,z,-s-l,top-y,.23f);
    Box((s+dl)*.5f,y,z,dl-s,top-y,.23f);
    Box((dr+r)*.5f,y,z,r-dr,top-y,.23f);
    Box(0,y,z,2*s,Krab::SERVICE_BOTTOM-y,.23f);
    Box(0,Krab::SERVICE_TOP,z,2*s,top-Krab::SERVICE_TOP,.23f);
    Box(Krab::STAFF_X,y+Krab::STAFF_HEIGHT,z,Krab::STAFF_WIDTH,top-y-Krab::STAFF_HEIGHT,.23f);
    Color(.71f,.52f,.28f);Box(0,Krab::SERVICE_BOTTOM-.13f,z,2*s+.30f,.13f,.72f);
    Color(.80f,.64f,.36f);
    Box(-s,Krab::SERVICE_BOTTOM,z,.14f,Krab::SERVICE_TOP-Krab::SERVICE_BOTTOM,.36f);
    Box(s,Krab::SERVICE_BOTTOM,z,.14f,Krab::SERVICE_TOP-Krab::SERVICE_BOTTOM,.36f);
    Box(0,Krab::SERVICE_TOP-.12f,z,2*s,.12f,.36f);
    // Low trim separates the wooden hall floor from the kitchen wall.
    Color(.14f,.31f,.32f);Box((l+dl)*.5f,y,z,dl-l,.15f,.29f);Box((dr+r)*.5f,y,z,r-dr,.15f,.29f);
    Plate(-1.2f,Krab::SERVICE_BOTTOM+.005f,z,.25f);Burger(-1.2f,Krab::SERVICE_BOTTOM+.077f,z,.62f);
    Plate(.65f,Krab::SERVICE_BOTTOM+.005f,z,.25f);
}
void KrustyKrab::DrawKitchen() const
{
    TileFloor();
    float z=Krab::EQUIPMENT_Z, y=Krab::FLOOR_Y;
    // Back splash panels with a lightly tiled appearance.
    Color(.47f,.68f,.65f);Box(0,y+1.3f,-7.12f,18.75f,2.85f,.10f);
    for(int i=0;i<23;++i)for(int j=0;j<3;++j){
        Color((i+j)%2?.68f:.75f,.83f,.77f);
        Box(-9.0f+i*.80f,y+1.34f+j*.87f,-7.045f,.76f,.82f,.05f);
    }
    Fridge(-8.0f,z);Prep(-5.2f,z);Grill(-2.10f,z);Oven(.65f,z);Sink(3.35f,z);
    Cabinet(6.10f,z,2.35f,1.24f,1.48f);Cabinet(8.50f,z,1.75f,1.24f,1.48f);
    Shelf(-5.2f,3.15f,-6.99f,2.6f);Shelf(4.0f,3.15f,-6.99f,2.8f);Shelf(7.5f,3.15f,-6.99f,2.8f);
    // Exhaust hood over grill and oven, and manual utensil rail.
    Metal(true);Color(.57f,.69f,.67f);Box(-.75f,3.22f,-6.57f,5.28f,.36f,1.48f);
    Color(.33f,.46f,.45f);Box(-.75f,3.58f,-6.72f,3.96f,.46f,1.13f);
    Box(-.75f,4.04f,-6.84f,.80f,1.80f,.67f);Metal(false);
    Color(.25f,.40f,.40f);Rod(-6.2f,2.73f,-6.77f,-3.95f,2.73f,-6.77f,.035f);
    for(int i=0;i<4;++i){float x=-6.1f+i*.60f;
        Color(.73f,.79f,.74f);Rod(x,2.73f,-6.69f,x,2.10f,-6.69f,.025f);
        if(i%2==0) Sphere(x,2.04f,-6.69f,.10f,.15f,.035f,16);
        else Box(x,1.92f,-6.69f,.17f,.24f,.045f);
    }
    // Storage containers and serving plates.
    float top=y+1.36f;Color(.70f,.31f,.18f);Cylinder(6.0f,top,z,.22f,.24f,.52f,24);
    Color(.90f,.78f,.52f);Cylinder(6.0f,top+.52f,z,.25f,.25f,.09f,24);
    for(int k=0;k<4;++k)Plate(8.55f,top+.07f*k,z,.32f);
    Color(.95f,.85f,.62f);Text("KITCHEN",.0f,4.60f,-6.99f,.065f);
    Lamp(-4.3f,4.66f,-5.0f,CeilingY(-5.0f),lightsOn);Lamp(4.5f,4.66f,-5.0f,CeilingY(-5.0f),lightsOn);
}
