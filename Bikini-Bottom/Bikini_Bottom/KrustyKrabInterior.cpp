#include "Common.h"
#include "KrustyKrab.h"
#include "KrabConfig.h"
#include "KrabDetails.h"
#include "KrabGeometry.h"
#include "Shapes.h"

using namespace KrabDetail;
namespace
{
    void DiningFloor()
    {
        float y=Krab::FLOOR_Y+.009f;
        const float left=-9.62f,right=9.62f,front=7.12f,back=Krab::PARTITION_Z;
        // Real geometric floor planks, individually coloured, with staggered joints.
        const float board=.56f;
        int n=(int)ceilf((right-left)/board);
        for(int i=0;i<n;++i){
            float a=left+i*board,b=a+board;if(b>right)b=right;
            float t=.94f+.025f*((i*5)%7);
            // Narrow seam stays on the foundation, so no holes.
            Color(.37f,.23f,.13f);Shapes::DrawGroundRect(a,back,b,front,y,1);
            for(int j=0;j<4;++j){
                float lo=back+(front-back)*j/4,hi=back+(front-back)*(j+1)/4;
                // Offset the visible grain tones from board to board.
                float shade=.92f+.035f*((i*3+j*5)%6);
                Color(.72f*t*shade,.49f*t*shade,.29f*t*shade);
                Shapes::DrawGroundRect(a+.018f,lo+.018f,b-.01f,hi-.01f,y+.002f,1);
            }
        }
        // Teal entry mat, an original nautical motif rather than a texture.
        Color(.12f,.34f,.34f);Shapes::DrawGroundRect(-1.6f,5.75f,1.6f,7.05f,y+.016f,1);
        Color(.83f,.71f,.39f);Shapes::DrawGroundRect(-1.48f,5.85f,1.48f,6.95f,y+.018f,1);
        Color(.19f,.44f,.42f);Shapes::DrawGroundRect(-1.37f,5.95f,1.37f,6.85f,y+.020f,1);
    }
    void Stool(float x,float z)
    {
        const float y=Krab::FLOOR_Y;
        Color(.56f,.31f,.15f);Cylinder(x,y,z,.34f,.43f,.36f);
        Color(.68f,.40f,.19f);Cylinder(x,y+.36f,z,.43f,.35f,.38f);
        Color(.20f,.39f,.39f);Cylinder(x,y+.14f,z,.40f,.40f,.09f);Cylinder(x,y+.57f,z,.41f,.41f,.09f);
        Color(.18f,.42f,.42f);Cylinder(x,y+.74f,z,.43f,.43f,.10f);
        Color(.75f,.30f,.20f);Sphere(x,y+.84f,z,.40f,.08f,.40f);
    }
    void Table(float x,float z,int index)
    {
        const float y=Krab::FLOOR_Y, top=y+Krab::TABLE_HEIGHT;
        Color(.19f,.39f,.39f);Cylinder(x,y,z,.53f,.40f,.13f);Cylinder(x,y+.13f,z,.20f,.20f,1.05f);
        Color(.60f,.38f,.19f);Cylinder(x,y+1.18f,z,.84f,Krab::TABLE_RADIUS,.15f);
        Color(.23f,.44f,.43f);Cylinder(x,y+1.33f,z,Krab::TABLE_RADIUS,Krab::TABLE_RADIUS,.065f);
        Color(.80f,.58f,.33f);Cylinder(x,y+1.395f,z,Krab::TABLE_RADIUS,Krab::TABLE_RADIUS,.035f);
        // Flat circular inset and thin ring, leaving the wood edge visible.
        glPushMatrix();glTranslatef(x,top+.012f,z);glRotatef(90,1,0,0);
        Color(.54f,.34f,.18f);Torus(0,0,0,.91f,.013f,40);glPopMatrix();
        Plate(x-.30f,top+.012f,z+.27f,.32f);Burger(x-.30f,top+.085f,z+.27f,.59f);
        Plate(x+.35f,top+.012f,z-.24f,.27f);
        Bottle(x+.26f,top,z+.28f,.83f,.14f,.10f);
        Bottle(x+.48f,top,z+.28f,.98f,.77f,.15f);
        Color(.11f,.39f,.44f);Cylinder(x-.27f,top,z-.32f,.11f,.16f,.31f,16);
        Color(.94f,.87f,.62f);Cylinder(x-.27f,top+.31f,z-.32f,.17f,.17f,.04f,16);
        Color(.92f,.40f,.20f);Rod(x-.27f,top+.35f,z-.32f,x-.20f,top+.48f,z-.32f,.022f);
        if(index%2==0){Color(.87f,.84f,.67f);Box(x+.05f,top+.01f,z-.53f,.28f,.06f,.19f);}
        for(int i=0;i<4;++i){
            float a=i*KrabGeometry::PI*.5f;
            Stool(x+Krab::SEAT_DISTANCE*cosf(a),z+Krab::SEAT_DISTANCE*sinf(a));
        }
    }
    // A small 3D nautical wall picture and a simple stylized anchor.
    void WallArt(float x,float y,float z)
    {
        Color(.42f,.25f,.12f);Box(x,y-.07f,z,1.55f,1.10f,.13f);
        Color(.89f,.82f,.62f);Box(x,y+.03f,z+.075f,1.33f,.90f,.05f);
        Color(.16f,.46f,.49f);
        Rod(x,y+.19f,z+.12f,x,y+.77f,z+.12f,.045f);
        Rod(x-.25f,y+.61f,z+.12f,x+.25f,y+.61f,z+.12f,.045f);
        Torus(x,y+.82f,z+.12f,.10f,.027f,24);
        for(int i=0;i<12;++i){
            float a=KrabGeometry::PI*i/12,b=KrabGeometry::PI*(i+1)/12;
            Rod(x+.31f*cosf(a),y+.45f-.31f*sinf(a),z+.12f,x+.31f*cosf(b),y+.45f-.31f*sinf(b),z+.12f,.04f);
        }
        Sphere(x-.31f,y+.46f,z+.12f,.065f,.08f,.04f,12);Sphere(x+.31f,y+.46f,z+.12f,.065f,.08f,.04f,12);
    }
    void CashRegister(float x,float y,float z)
    {
        Color(.25f,.32f,.32f);Box(x,y,z,1.00f,.19f,.69f);
        Color(.59f,.69f,.64f);Box(x,y+.19f,z,.90f,.34f,.62f);
        Color(.11f,.22f,.24f);Box(x,y+.53f,z-.09f,.77f,.26f,.22f);
        // Green customer-facing display and recessed till.
        Color(.07f,.13f,.13f);Box(x,y+.58f,z+.03f,.67f,.18f,.045f);
        Color(.55f,1,.61f);Text("005",x,y+.604f,z+.059f,.018f);
        Color(.10f,.16f,.16f);Box(x,y+.045f,z+.35f,.77f,.10f,.025f);
        Color(.84f,.69f,.38f);Box(x,y+.075f,z+.38f,.26f,.04f,.04f);
        for(int i=0;i<4;++i)for(int j=0;j<3;++j){
            Color(.12f+.15f*(j==2),.23f+.2f*(j==0),.24f);
            Box(x-.27f+.18f*i,y+.53f,z+.02f+.105f*j,.13f,.036f,.075f);
        }
    }
}

void KrustyKrab::DrawDiningHall() const
{
    DiningFloor();
    for(int i=0;i<4;++i)Table(Krab::TABLE_X[i],Krab::TABLE_Z[i],i);
    for(int s=-1;s<=1;s+=2){
        Lamp(s*5.6f,4.62f,4.15f,CeilingY(4.15f),lightsOn);
        Lamp(s*5.6f,4.62f,.10f,CeilingY(.10f),lightsOn);
        // Wall art is mounted on the solid strip between side windows.
        glPushMatrix();glTranslatef(s*9.67f,0,0);glRotatef(-s*90.0f,0,1,0);
        WallArt(0,2.4f,0);glPopMatrix();
    }
    // Colourful central runner leads from the door to the queue.
    float yy=Krab::FLOOR_Y+.025f;
    Color(.16f,.37f,.37f);Shapes::DrawGroundRect(-1.00f,1.40f,1.00f,5.50f,yy,1);
    Color(.76f,.64f,.35f);Shapes::DrawGroundRect(-.90f,1.50f,.90f,5.40f,yy+.002f,1);
    Color(.20f,.45f,.40f);Shapes::DrawGroundRect(-.80f,1.60f,.80f,5.30f,yy+.004f,1);
}

void KrustyKrab::DrawCashier() const
{
    const float x=Krab::COUNTER_X,z=Krab::COUNTER_Z,y=Krab::FLOOR_Y;
    // Boat-like counter: rounded tapered lower hull, vertical rim and deck.
    // The elliptical hull changes radius with height, unlike a simple cube.
    glPushMatrix();glTranslatef(x,y,z);glScalef(Krab::COUNTER_WIDTH*.5f,1,Krab::COUNTER_DEPTH*.5f);
    Color(.18f,.39f,.40f);Cylinder(0,0,0,.68f,.91f,.50f,48);
    Color(.78f,.42f,.20f);Cylinder(0,.50f,0,.91f,1,Krab::COUNTER_HEIGHT-.65f,48);
    Color(.91f,.68f,.37f);Cylinder(0,Krab::COUNTER_HEIGHT-.15f,0,1.035f,1.035f,.15f,48);
    glPopMatrix();
    float top=y+Krab::COUNTER_HEIGHT;
    CashRegister(x+.60f,top,z+.10f);
    Color(.23f,.41f,.40f);Box(x-1.30f,top,z,.80f,.055f,.55f);
    Color(.92f,.87f,.67f);Box(x-1.30f,top+.055f,z,.66f,.025f,.43f);
    Plate(x-2.0f,top,z,.22f);
    // Name strip and ring on the front face of the boat.
    Color(.14f,.32f,.33f);Box(x,y+.66f,z+Krab::COUNTER_DEPTH*.5f-.015f,2.70f,.45f,.09f);
    Color(.99f,.87f,.52f);Text("ORDER HERE",x,y+.754f,z+Krab::COUNTER_DEPTH*.5f+.04f,.040f);
    // Floor space behind the counter is accessible via the side aisle.
    const float bz=Krab::PARTITION_Z+.17f;
    Color(.41f,.25f,.13f);Box(0,4.02f,bz,7.2f,1.00f,.16f);
    Color(.14f,.31f,.31f);Box(0,4.12f,bz+.10f,6.98f,.80f,.07f);
    Color(1,.86f,.45f);Text("GALLEY MENU",0,4.62f,bz+.145f,.055f);
    Color(.94f,.96f,.80f);Text("BURGER  5    FRIES  2",-0.1f,4.38f,bz+.145f,.037f);
    Text("DRINK  2    COMBO  8",-0.1f,4.18f,bz+.145f,.037f);
    // Decorative service sign and separate path to the staff room.
    Color(.62f,.37f,.17f);Box(-6.3f,3.55f,bz,2.4f,.55f,.13f);
    Color(.99f,.86f,.57f);Text("PICK UP",-6.3f,3.67f,bz+.08f,.049f);
}
