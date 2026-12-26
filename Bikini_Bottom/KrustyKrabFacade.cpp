#include "Common.h"
#include "KrabConfig.h"
#include "KrabGeometry.h"
#include "KrabDetails.h"
#include "KrustyKrab.h"
#include <vector>
#include <algorithm>

using namespace KrabDetail;
namespace
{
    // All window geometry uses the same dimensions as the wall apertures.
    void WindowFrame(float a,float b,float low,float high,float z)
    {
        const float thickness=.15f, width=b-a;
        Color(.12f,.40f,.38f);
        Box((a+b)*.5f,low,z,width+.13f,thickness,.34f);
        Box((a+b)*.5f,high-thickness,z,width+.13f,thickness,.34f);
        Box(a+thickness*.5f,low,z,thickness,high-low,.34f);
        Box(b-thickness*.5f,low,z,thickness,high-low,.34f);
        Box((a+b)*.5f-.11f,low,z,.22f,high-low,.32f);
        Color(.74f,.60f,.33f);
        Box((a+b)*.5f,low-.13f,z,width+.32f,.13f,.54f);
        Color(.18f,.49f,.43f);
        Box((a+b)*.5f,(low+high)*.5f-.045f,z,width-.15f,.09f,.18f);
        // Brass rivets on the upper and lower frame.
        Color(.92f,.71f,.30f);
        for(int i=0;i<5;++i){
            float x=a+.35f+(width-.70f)*i/4;
            Sphere(x,low+.075f,z+.185f,.048f,.048f,.023f,12);
            Sphere(x,high-.075f,z+.185f,.048f,.048f,.023f,12);
        }
    }

    // Shell-shaped marquee with a solid extruded rim. Not a texture or model.
    void Shell(float z,float rx,float ry,float cy,float thickness)
    {
        const int n=64;
        for(int front=0;front<2;++front){
            float zz=z+(front?1:-1)*thickness*.5f;
            glBegin(GL_TRIANGLE_FAN);glNormal3f(0,0,front?1.0f:-1.0f);
            glVertex3f(0,cy,zz);
            for(int i=0;i<=n;++i){float a=(front?1:-1)*2*KrabGeometry::PI*i/n;
                float wave=1+.035f*cosf(12*a);
                glVertex3f(rx*wave*cosf(a),cy+ry*wave*sinf(a),zz);
            }glEnd();
        }
        glBegin(GL_QUAD_STRIP);
        for(int i=0;i<=n;++i){float a=2*KrabGeometry::PI*i/n,w=1+.035f*cosf(12*a);
            float x=rx*w*cosf(a),y=cy+ry*w*sinf(a);
            glNormal3f(cosf(a),sinf(a),0);glVertex3f(x,y,z-thickness*.5f);glVertex3f(x,y,z+thickness*.5f);
        }glEnd();
    }
    void Marquee()
    {
        // Structural brackets attach to the front of the wooden roof.
        Color(.19f,.29f,.26f);
        Box(-3.85f,5.55f,7.53f,.26f,2.4f,.37f);Box(3.85f,5.55f,7.53f,.26f,2.4f,.37f);
        Color(.66f,.32f,.13f);Shell(7.81f,5.50f,1.30f,7.63f,.38f);
        Color(.96f,.72f,.28f);Shell(8.025f,5.27f,1.17f,7.63f,.14f);
        Color(.69f,.14f,.12f);Shell(8.115f,5.08f,1.02f,7.63f,.10f);
        // Cream face and a compact geometric crab motif above the lettering.
        Color(1,.93f,.59f);Text("KRUSTY KRAB",0,7.00f,8.18f,.145f);
        Color(1,.68f,.24f);
        Sphere(0,8.32f,8.22f,.33f,.16f,.055f);
        for(int side=-1;side<=1;side+=2){
            Rod(side*.22f,8.29f,8.22f,side*.44f,8.48f,8.22f,.044f);
            Sphere(side*.49f,8.51f,8.22f,.18f,.11f,.05f,16);
            Rod(side*.11f,8.39f,8.23f,side*.16f,8.51f,8.23f,.028f);
            Color(.97f,.92f,.68f);Sphere(side*.16f,8.52f,8.24f,.052f,.052f,.035f,12);
            Color(1,.68f,.24f);
        }
        for(int i=0;i<14;++i){float a=2*KrabGeometry::PI*i/14;
            Color(.95f,.84f,.47f);Sphere(5.17f*cosf(a),7.63f+1.10f*sinf(a),8.16f,.06f,.06f,.04f,12);
        }
    }
    // Two sculpted shell valves on a freestanding segmented timber pole.
    // The upper valve is a parametric fan, with scalloped edge and curved depth.
    // All vertices are generated here; no image, texture or external mesh.
    void SignPoint(float u,float t,int face,float* p)
    {
        float a=(2*u-1)*1.38f;
        float scallop=1+.040f*cosf(16*KrabGeometry::PI*u);
        float x=2.70f*sinf(a)*powf(t,.80f)*scallop;
        float y=(1.03f+3.65f*cosf(a))*t*scallop;
        float flute=.045f*cosf(16*KrabGeometry::PI*u)*t*t;
        float z=.04f+.34f*sinf(KrabGeometry::PI*t*.84f)+flute;
        p[0]=x;p[1]=y;p[2]=z+(face>0?.16f:-.16f);
    }
    void SignVertex(float u,float t,int face)
    {
        float p[3],a[3],b[3],c[3],d[3];
        SignPoint(u,t,face,p);
        SignPoint(u>.002f?u-.002f:u,t,face,a);
        SignPoint(u<.998f?u+.002f:u,t,face,b);
        SignPoint(u,t>.002f?t-.002f:t,face,c);
        SignPoint(u,t<.998f?t+.002f:t,face,d);
        float ax=b[0]-a[0],ay=b[1]-a[1],az=b[2]-a[2];
        float bx=d[0]-c[0],by=d[1]-c[1],bz=d[2]-c[2];
        float nx=ay*bz-az*by,ny=az*bx-ax*bz,nz=ax*by-ay*bx;
        float n=sqrtf(nx*nx+ny*ny+nz*nz);
        if(n<.0000001f)glNormal3f(0,0,(float)face);
        else glNormal3f(face*nx/n,face*ny/n,face*nz/n);
        glVertex3fv(p);
    }
    void UpperValve()
    {
        // Pearly cream face, lavender back, carved scallops around the rim.
        const int rows=20,cols=80;
        for(int face=-1;face<=1;face+=2){
            for(int j=0;j<rows;++j){
                float t0=(float)j/rows,t1=(float)(j+1)/rows;
                if(j>=rows-2)Color(.56f,.73f,.78f);
                else if(face>0)Color(.96f,.92f,.77f);
                else Color(.70f,.78f,.82f);
                glBegin(GL_QUAD_STRIP);
                for(int i=0;i<=cols;++i){
                    float u=(float)i/cols;
                    if(face>0){SignVertex(u,t1,face);SignVertex(u,t0,face);}
                    else {SignVertex(u,t0,face);SignVertex(u,t1,face);}
                }glEnd();
            }
        }
        // Rounded solid rim follows the curved perimeter and both side edges.
        Color(.30f,.50f,.59f);
        float a[3],b[3];
        for(int i=0;i<cols;++i){
            SignPoint((float)i/cols,1,1,a);SignPoint((float)(i+1)/cols,1,1,b);
            Rod(a[0],a[1],a[2]-.16f,b[0],b[1],b[2]-.16f,.19f);
        }
        for(int side=0;side<=1;++side)
            for(int j=0;j<rows;++j){
                SignPoint((float)side,(float)j/rows,1,a);SignPoint((float)side,(float)(j+1)/rows,1,b);
                Rod(a[0],a[1],a[2]-.16f,b[0],b[1],b[2]-.16f,.17f);
            }
        // Delicate flutes along the outer edges, kept outside the lettering.
        Color(.80f,.85f,.79f);
        for(int k=0;k<8;++k){
            float u=(k+.5f)/8;
            float t0=(k==0||k==7)?.45f:.80f;
            for(int j=0;j<8;++j){
                SignPoint(u,t0+(.98f-t0)*j/8,1,a);SignPoint(u,t0+(.98f-t0)*(j+1)/8,1,b);
                Rod(a[0],a[1],a[2]+.025f,b[0],b[1],b[2]+.025f,.035f);
            }
        }
        // Text uses the same procedural glyphs as the restaurant menu.
        // Offset shadow + two layers create subtly embossed lettering.
        const char* words[]={"THE","KRUSTY","KRAB"};
        const float yy[]={3.25f,2.22f,1.20f},px[]={.100f,.113f,.124f};
        for(int i=0;i<3;++i){
            Color(.89f,.58f,.18f);Text(words[i],.055f,yy[i]-.055f,.64f,px[i]);
            Color(.53f,.12f,.09f);Text(words[i],0,yy[i],.68f,px[i]);
        }
        Color(.70f,.81f,.81f);Sphere(0,.15f,.12f,.40f,.25f,.31f,24);
    }
    void LowerPoint(float u,float t,int inner,float* p)
    {
        float a=2*KrabGeometry::PI*u;
        float w=1+.045f*cosf(10*a);
        p[0]=-1.96f+1.96f*t*w*cosf(a);
        p[2]=.34f+1.02f*t*w*sinf(a);
        // Concave inner surface and a bulging exterior meet at the edge.
        p[1]=-.43f+.59f*t*t+.06f*cosf(10*a)*t*t;
        if(!inner)p[1]-=.17f*(1-t*t);
    }
    void LowerValve()
    {
        glPushMatrix();glTranslatef(0,-.17f,.12f);glRotatef(-8,0,0,1);
        const int rows=14,cols=60;
        for(int inner=0;inner<2;++inner){
            Color(inner?.78f:.62f,inner?.78f:.73f,inner?.90f:.80f);
            for(int j=0;j<rows;++j){
                glBegin(GL_QUAD_STRIP);
                for(int i=0;i<=cols;++i){
                    float u=(float)i/cols;
                    for(int k=0;k<2;++k){
                        float t=(float)(j+(inner?1-k:k))/rows,p[3];
                        LowerPoint(u,t,inner,p);
                        float a=2*KrabGeometry::PI*u,sgn=inner?1.0f:-1.0f;
                        glNormal3f(sgn*(-.66f*t*cosf(a)),sgn,sgn*(-.86f*t*sinf(a)));
                        glVertex3fv(p);
                    }
                }glEnd();
            }
        }
        Color(.90f,.91f,.82f);
        for(int i=0;i<cols;++i){
            float a[3],b[3];LowerPoint((float)i/cols,1,1,a);LowerPoint((float)(i+1)/cols,1,1,b);
            Rod(a[0],a[1],a[2],b[0],b[1],b[2],.085f);
        }
        glPopMatrix();
    }
    void FreestandingSign()
    {
        glPushMatrix();
        glTranslatef(Krab::SIGN_X,0,Krab::SIGN_Z);
        Color(.44f,.56f,.55f);Cylinder(0,.045f,0,Krab::SIGN_BASE_RADIUS,.43f,.16f,32);
        Color(.81f,.65f,.34f);Cylinder(0,.20f,0,.26f,.26f,.22f,24);
        // A bamboo-like tapered wood pole, assembled from short segments.
        for(int i=0;i<9;++i){
            float bottom=.42f+.96f*i;
            Color(.67f+.022f*(i%3),.43f+.025f*(i%3),.21f);
            Cylinder(0,bottom,0,.22f-.007f*i,.18f-.006f*i,.96f,20);
            Color(.44f,.27f,.15f);
            Cylinder(0,bottom+.86f,0,.225f-.007f*i,.225f-.007f*i,.095f,20);
            Color(.86f,.65f,.34f);
            Rod(-.105f,bottom+.08f,.18f,-.085f,bottom+.82f,.16f,.025f);
        }
        Color(.60f,.41f,.19f);Cylinder(0,9.0f,0,.18f,.15f,.36f,20);
        glTranslatef(0,Krab::SIGN_HINGE_Y,0);
        UpperValve();LowerValve();
        glPopMatrix();
    }
    void Flags()
    {
        float zz=7.76f;
        Color(.74f,.56f,.31f);
        for(int i=0;i<18;++i){
            float a=-8.9f+17.8f*i/18,b=-8.9f+17.8f*(i+1)/18;
            float ya=5.82f-.47f*(1-a*a/(8.9f*8.9f));
            float yb=5.82f-.47f*(1-b*b/(8.9f*8.9f));
            Rod(a,ya,zz,b,yb,zz,.032f);
        }
        const float col[6][3]={{.86f,.18f,.15f},{.98f,.77f,.25f},{.19f,.62f,.70f},{.91f,.86f,.62f},{.85f,.37f,.19f},{.20f,.44f,.56f}};
        for(int i=0;i<12;++i){
            float x=-8.45f+1.53f*i,y=5.82f-.47f*(1-x*x/(8.9f*8.9f));
            Color(col[i%6][0],col[i%6][1],col[i%6][2]);
            glBegin(GL_TRIANGLES);glNormal3f(0,0,1);
            glVertex3f(x-.38f,y-.02f,zz+.03f);glVertex3f(x+.38f,y-.02f,zz+.03f);
            glVertex3f(x,y-.60f,zz+.06f);glEnd();
            // Tiny middle stripe on alternating flags.
            if(i%2==0){Color(.95f,.91f,.67f);Box(x,y-.24f,zz+.045f,.06f,.19f,.02f);}
        }
    }
    void WallLantern(float x,float y,float z)
    {
        Color(.23f,.32f,.30f);Box(x,y+.10f,z-.15f,.18f,.68f,.25f);
        Rod(x,y+.65f,z-.18f,x,y+.65f,z+.16f,.065f);
        Color(.19f,.34f,.32f);Cylinder(x,y,z,.22f,.22f,.10f,16);Cylinder(x,y+.67f,z,.22f,.12f,.17f,16);
        GLfloat emit[]={.85f,.56f,.20f,1};glMaterialfv(GL_FRONT_AND_BACK,GL_EMISSION,emit);
        Color(1,.84f,.42f);Cylinder(x,y+.10f,z,.16f,.16f,.58f,16);
        GLfloat zero[]={0,0,0,1};glMaterialfv(GL_FRONT_AND_BACK,GL_EMISSION,zero);
        Color(.26f,.39f,.35f);
        for(int i=0;i<4;++i){float a=i*KrabGeometry::PI*.5f;Rod(x+.19f*cosf(a),y+.08f,z+.19f*sinf(a),x+.19f*cosf(a),y+.69f,z+.19f*sinf(a),.024f);}
    }
    void YardBarrel(float x,float z)
    {
        Color(.56f,.31f,.15f);Cylinder(x,.09f,z,.38f,.46f,.48f);Cylinder(x,.57f,z,.46f,.40f,.45f);
        Color(.25f,.37f,.35f);Cylinder(x,.23f,z,.43f,.43f,.10f);Cylinder(x,.82f,z,.43f,.43f,.10f);
        Color(.75f,.49f,.24f);Cylinder(x,1.02f,z,.41f,.41f,.06f);
    }
    void SeaPlant(float x,float z)
    {
        Color(.30f,.39f,.31f);Cylinder(x,.085f,z,.38f,.47f,.23f,16);
        Color(.16f,.55f,.39f);
        for(int i=0;i<5;++i){
            float a=i*2.39996f,dx=.35f*cosf(a),dz=.35f*sinf(a);
            Rod(x,.28f,z,x+dx,.83f+.1f*(i%3),z+dz,.075f);
            Sphere(x+dx,.85f+.1f*(i%3),z+dz,.13f,.37f,.075f,16);
        }
    }
    void DoorLeaf(float side)
    {
        // Local door X extends from the hinge toward the centre.
        const float w=Krab::ENTRY_WIDTH*.5f, h=Krab::ENTRY_HEIGHT;
        float center=-side*w*.5f, y=Krab::FLOOR_Y;
        Color(.16f,.48f,.44f);
        Box(center,y,0,w,.78f,Krab::DOOR_THICKNESS);
        Box(center,y+h-.23f,0,w,.23f,Krab::DOOR_THICKNESS);
        Box(-side*.09f,y,0,.18f,h,Krab::DOOR_THICKNESS);
        Box(-side*(w-.09f),y,0,.18f,h,Krab::DOOR_THICKNESS);
        Box(center,y+2.52f,0,w,.12f,Krab::DOOR_THICKNESS);
        Color(.82f,.62f,.29f);Box(center,y+.08f,.072f,w-.19f,.18f,.04f);
        Color(.89f,.72f,.34f);
        for(int face=-1;face<=1;face+=2){
            Rod(-side*(w-.28f),y+1.35f,face*.10f,-side*(w-.28f),y+1.93f,face*.10f,.065f);
            Sphere(-side*(w-.28f),y+1.64f,face*.13f,.09f,.12f,.05f,16);
        }
        Color(.80f,.63f,.29f);
        Cylinder(0,y+.42f,0,.085f,.085f,.22f,16);Cylinder(0,y+h-.64f,0,.085f,.085f,.22f,16);
    }

    struct Pane{float v[4][3];float depth;};
    void AddPane(std::vector<Pane>& panes,float a,float b,float low,float high,
                 float tx,float tz,float angle,float cx,float cy,float cz)
    {
        Pane p;float ca=cosf(angle),sa=sinf(angle);
        float xx[4]={a,b,b,a},yy[4]={low,low,high,high};
        float mx=0,my=0,mz=0;
        for(int i=0;i<4;++i){p.v[i][0]=tx+xx[i]*ca;p.v[i][1]=yy[i];p.v[i][2]=tz-xx[i]*sa;mx+=p.v[i][0];my+=p.v[i][1];mz+=p.v[i][2];}
        mx=mx*.25f-cx;my=my*.25f-cy;mz=mz*.25f-cz;p.depth=mx*mx+my*my+mz*mz;panes.push_back(p);
    }
    bool Farther(const Pane& a,const Pane& b){return a.depth>b.depth;}
    void WindowPanes(std::vector<Pane>& p,float a,float b,float low,float high,float x,float z,float angle,float cx,float cy,float cz)
    {
        float mid=(a+b)*.5f;
        AddPane(p,a+.15f,mid-.22f,low+.15f,high-.15f,x,z,angle,cx,cy,cz);
        AddPane(p,mid+.01f,b-.15f,low+.15f,high-.15f,x,z,angle,cx,cy,cz);
    }
}

void KrustyKrab::DrawFacade() const
{
    WindowFrame(-Krab::FRONT_WINDOW_OUTER_X,-Krab::FRONT_WINDOW_INNER_X,Krab::FRONT_WINDOW_BOTTOM_Y,Krab::FRONT_WINDOW_TOP_Y,Krab::FRONT_PLANE_Z);
    WindowFrame(Krab::FRONT_WINDOW_INNER_X,Krab::FRONT_WINDOW_OUTER_X,Krab::FRONT_WINDOW_BOTTOM_Y,Krab::FRONT_WINDOW_TOP_Y,Krab::FRONT_PLANE_Z);
    for(int s=-1;s<=1;s+=2){
        glPushMatrix();glTranslatef(s*Krab::SIDE_PLANE_X,0,0);glRotatef(90,0,1,0);
        WindowFrame(-Krab::SIDE_WINDOW_OUTER_Z,-Krab::SIDE_WINDOW_INNER_Z,Krab::SIDE_WINDOW_BOTTOM_Y,Krab::SIDE_WINDOW_TOP_Y,0);
        WindowFrame(Krab::SIDE_WINDOW_INNER_Z,Krab::SIDE_WINDOW_OUTER_Z,Krab::SIDE_WINDOW_BOTTOM_Y,Krab::SIDE_WINDOW_TOP_Y,0);
        glPopMatrix();
        glPushMatrix();glTranslatef(s*10.0f,0,0);glRotatef(s*90.0f,0,1,0);
        LifeRing(0,7.75f,.045f,.76f);glPopMatrix();
    }
    Marquee();Flags();FreestandingSign();
    WallLantern(-9.45f,3.55f,7.66f);WallLantern(9.45f,3.55f,7.66f);
    for(int s=-1;s<=1;s+=2){YardBarrel(s*10.55f,6.65f);SeaPlant(s*10.65f,8.18f);}
    // Vent stack for the kitchen (visible above the curved roof).
    Metal(true);Color(.42f,.57f,.55f);Cylinder(-5.4f,8.65f,-3.9f,.38f,.38f,2.13f,24);
    Color(.25f,.37f,.34f);Cylinder(-5.4f,10.76f,-3.9f,.5f,.5f,.13f,24);
    Cylinder(-5.4f,10.98f,-3.9f,.53f,.28f,.22f,24);Metal(false);
}

void KrustyKrab::DrawEntranceDoors() const
{
    for(int s=-1;s<=1;s+=2){
        glPushMatrix();glTranslatef(s*Krab::ENTRY_WIDTH*.5f,0,Krab::DOOR_Z);
        glRotatef(s*frontAngle,0,1,0);DoorLeaf((float)s);glPopMatrix();
    }
}

void KrustyKrab::DrawStaffDoor() const
{
    const float h=Krab::STAFF_HEIGHT,w=Krab::STAFF_WIDTH, y=Krab::FLOOR_Y;
    Color(.14f,.39f,.40f);
    Box(Krab::STAFF_X-w*.5f-.08f,y,Krab::PARTITION_Z,.16f,h+.16f,.26f);
    Box(Krab::STAFF_X+w*.5f+.08f,y,Krab::PARTITION_Z,.16f,h+.16f,.26f);
    Box(Krab::STAFF_X,y+h,Krab::PARTITION_Z,w+.32f,.16f,.26f);
    glPushMatrix();glTranslatef(Krab::STAFF_X+w*.5f,0,Krab::PARTITION_Z);
    glRotatef(staffAngle,0,1,0);
    Color(.24f,.58f,.57f);Box(-w*.5f,y,0,w,h,Krab::DOOR_THICKNESS);
    Color(.68f,.83f,.72f);Box(-w*.5f,y+.30f,.075f,w-.32f,h-.60f,.035f);
    Color(.15f,.38f,.40f);Box(-w*.5f,y+2.5f,.105f,w-.52f,.42f,.03f);
    Color(1,.95f,.67f);Text("STAFF",-w*.5f,y+2.59f,.125f,.044f);
    Color(.84f,.65f,.30f);Sphere(-w+.28f,y+1.52f,.13f,.10f,.10f,.10f,16);
    Sphere(-w+.28f,y+1.52f,-.13f,.10f,.10f,.10f,16);
    glPopMatrix();
}

void KrustyKrab::DrawTransparent(float cx,float cy,float cz) const
{
    // Independent transparent pass: render behind-to-front after ALL opaque geometry.
    std::vector<Pane> p;
    const float a=Krab::FRONT_WINDOW_INNER_X,b=Krab::FRONT_WINDOW_OUTER_X;
    WindowPanes(p,-b,-a,Krab::FRONT_WINDOW_BOTTOM_Y,Krab::FRONT_WINDOW_TOP_Y,0,Krab::FRONT_PLANE_Z,0,cx,cy,cz);
    WindowPanes(p,a,b,Krab::FRONT_WINDOW_BOTTOM_Y,Krab::FRONT_WINDOW_TOP_Y,0,Krab::FRONT_PLANE_Z,0,cx,cy,cz);
    for(int s=-1;s<=1;s+=2){
        WindowPanes(p,-Krab::SIDE_WINDOW_OUTER_Z,-Krab::SIDE_WINDOW_INNER_Z,Krab::SIDE_WINDOW_BOTTOM_Y,Krab::SIDE_WINDOW_TOP_Y,s*Krab::SIDE_PLANE_X,0,KrabGeometry::PI*.5f,cx,cy,cz);
        WindowPanes(p,Krab::SIDE_WINDOW_INNER_Z,Krab::SIDE_WINDOW_OUTER_Z,Krab::SIDE_WINDOW_BOTTOM_Y,Krab::SIDE_WINDOW_TOP_Y,s*Krab::SIDE_PLANE_X,0,KrabGeometry::PI*.5f,cx,cy,cz);
        float w=Krab::ENTRY_WIDTH*.5f, x=s*w, angle=s*frontAngle*KrabGeometry::PI/180, lo=s<0?.18f:-w+.18f, hi=s<0?w-.18f:-.18f;
        AddPane(p,lo,hi,Krab::FLOOR_Y+.78f,Krab::FLOOR_Y+2.52f,x,Krab::DOOR_Z,angle,cx,cy,cz);
        AddPane(p,lo,hi,Krab::FLOOR_Y+2.64f,Krab::FLOOR_Y+Krab::ENTRY_HEIGHT-.23f,x,Krab::DOOR_Z,angle,cx,cy,cz);
    }
    std::sort(p.begin(),p.end(),Farther);
    glPushAttrib(GL_ENABLE_BIT|GL_CURRENT_BIT|GL_DEPTH_BUFFER_BIT|GL_COLOR_BUFFER_BIT|GL_LIGHTING_BIT);
    glDisable(GL_LIGHTING);glDisable(GL_TEXTURE_2D);glDisable(GL_CULL_FACE);
    glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);glDepthMask(GL_FALSE);
    for(size_t i=0;i<p.size();++i){
        glColor4f(.42f,.75f,.88f,.24f);glBegin(GL_QUADS);
        for(int k=0;k<4;++k)glVertex3fv(p[i].v[k]);
        glEnd();
        // A narrow diagonal reflection, still translucent and depth-tested.
        const Pane& q=p[i];
        float f[4]={.10f,.17f,.37f,.30f};float v[4]={.05f,.05f,.95f,.95f};
        glColor4f(.92f,1,1,.20f);glBegin(GL_QUADS);
        for(int j=0;j<4;++j){float pt[3];for(int k=0;k<3;++k)pt[k]=q.v[0][k]+f[j]*(q.v[1][k]-q.v[0][k])+v[j]*(q.v[3][k]-q.v[0][k]);glVertex3fv(pt);}glEnd();
    }
    glPopAttrib();
}
