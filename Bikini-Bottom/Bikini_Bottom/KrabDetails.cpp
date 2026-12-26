#include "Common.h"
#include "KrabGeometry.h"
#include "KrabDetails.h"
#include "KrabConfig.h"
#include <cstring>

namespace KrabDetail
{
    const float PI=KrabGeometry::PI;
    void Color(float r,float g,float b){glColor3f(r,g,b);}
    void Box(float x,float y,float z,float w,float h,float d){
        KrabGeometry::DrawClosedBoxAt(x,y,z,w,h,d);
    }
    void Cylinder(float x,float y,float z,float b,float t,float h,int n){
        if(h<=0 || n<3) return;
        glPushMatrix(); glTranslatef(x,y,z);
        float slope=(b-t)/h, k=1.0f/sqrtf(1+slope*slope);
        glBegin(GL_QUAD_STRIP);
        for(int i=0;i<=n;++i){
            float a=2*PI*i/n,c=cosf(a),s=sinf(a);
            glNormal3f(c*k,slope*k,s*k);
            glVertex3f(b*c,0,b*s);glVertex3f(t*c,h,t*s);
        }
        glEnd();
        for(int top=0;top<2;++top){
            float r=top?t:b, yy=top?h:0; if(r<=0)continue;
            glBegin(GL_TRIANGLE_FAN);glNormal3f(0,top?1.0f:-1.0f,0);glVertex3f(0,yy,0);
            for(int i=0;i<=n;++i){float a=(top?-1:1)*2*PI*i/n;glVertex3f(r*cosf(a),yy,r*sinf(a));}
            glEnd();
        }
        glPopMatrix();
    }
    void Sphere(float x,float y,float z,float rx,float ry,float rz,int n){
        glPushMatrix();glTranslatef(x,y,z);glScalef(rx,ry,rz);
        int rings=n/2;if(rings<3)rings=3;
        for(int j=0;j<rings;++j){
            float a=-PI/2+PI*j/rings,b=-PI/2+PI*(j+1)/rings;
            glBegin(GL_QUAD_STRIP);
            for(int i=0;i<=n;++i){float q=2*PI*i/n;
                float px=cosf(a)*cosf(q),py=sinf(a),pz=cosf(a)*sinf(q);
                glNormal3f(px,py,pz);glVertex3f(px,py,pz);
                px=cosf(b)*cosf(q);py=sinf(b);pz=cosf(b)*sinf(q);
                glNormal3f(px,py,pz);glVertex3f(px,py,pz);
            }
            glEnd();
        }
        glPopMatrix();
    }
    // A ring lies in the XY plane (its normal points along signed Z).
    void Torus(float x,float y,float z,float r,float t,int n){
        glPushMatrix();glTranslatef(x,y,z);
        for(int i=0;i<n;++i){
            float a=2*PI*i/n,b=2*PI*(i+1)/n;
            glBegin(GL_QUAD_STRIP);
            for(int j=0;j<=12;++j){
                float q=2*PI*j/12,c=cosf(q),s=sinf(q);
                glNormal3f(c*cosf(a),c*sinf(a),s);
                glVertex3f((r+t*c)*cosf(a),(r+t*c)*sinf(a),t*s);
                glNormal3f(c*cosf(b),c*sinf(b),s);
                glVertex3f((r+t*c)*cosf(b),(r+t*c)*sinf(b),t*s);
            }
            glEnd();
        }
        glPopMatrix();
    }
    void Rod(float ax,float ay,float az,float bx,float by,float bz,float r){
        float dx=bx-ax,dy=by-ay,dz=bz-az,len=sqrtf(dx*dx+dy*dy+dz*dz);
        if(len<0.0001f)return;
        float c=dy/len;if(c>1)c=1;if(c<-1)c=-1;
        glPushMatrix();glTranslatef(ax,ay,az);
        float h=sqrtf(dx*dx+dz*dz);
        if(h>0.00001f)glRotatef(acosf(c)*180/PI,dz,0,-dx);
        else if(dy<0)glRotatef(180,1,0,0);
        Cylinder(0,0,0,r,r,len,12);glPopMatrix();
    }
    // Original simple 5x7 block alphabet implemented with quads.
    static const char* const glyphs[37]={
      "01110100011000111111100011000110001", "11110100011000111110100011000111110",
      "01111100001000010000100001000001111", "11110100011000110001100011000111110",
      "11111100001000011110100001000011111", "11111100001000011110100001000010000",
      "01111100001000010111100011000101111", "10001100011000111111100011000110001",
      "11111001000010000100001000010011111", "00111000100001000010000101001001100",
      "10001100101010011000101001001010001", "10000100001000010000100001000011111",
      "10001110111010110101100011000110001", "10001110011010110011100011000110001",
      "01110100011000110001100011000101110", "11110100011000111110100001000010000",
      "01110100011000110001101011001001101", "11110100011000111110101001001010001",
      "01111100001000001110000010000111110", "11111001000010000100001000010000100",
      "10001100011000110001100011000101110", "10001100011000110001100010101000100",
      "10001100011000110101101011010101010", "10001100010101000100010101000110001",
      "10001100010101000100001000010000100", "11111000010001000100010001000011111",
      "01110100011001110101110011000101110", "00100011000010000100001000010001110",
      "01110100010000100010001000100011111", "11110000010000101110000010000111110",
      "00010001100101010010111110001000010", "11111100001000011110000010000111110",
      "01110100001000011110100011000101110", "11111000010001000100010000100001000",
      "01110100011000101110100011000101110", "01110100011000101111000010000101110",
      "00000000000000000000000000000000000"
    };
    void Text(const char* s,float x,float y,float z,float pixel){
        size_t len=strlen(s);if(!len)return;
        float start=x-((float)len*6-1)*pixel*.5f;
        glPushAttrib(GL_ENABLE_BIT);glDisable(GL_LIGHTING);glDisable(GL_TEXTURE_2D);
        glBegin(GL_QUADS);glNormal3f(0,0,1);
        for(size_t i=0;i<len;++i){
            char c=s[i];int g=(c>='A'&&c<='Z')?c-'A':((c>='0'&&c<='9')?26+c-'0':36);
            for(int row=0;row<7;++row)for(int col=0;col<5;++col)if(glyphs[g][row*5+col]=='1'){
                float a=start+(i*6+col)*pixel,b=y+(6-row)*pixel;
                glVertex3f(a,b,z);glVertex3f(a+pixel,b,z);
                glVertex3f(a+pixel,b+pixel,z);glVertex3f(a,b+pixel,z);
            }
        }
        glEnd();glPopAttrib();
    }
    void Metal(bool on){
        GLfloat spec[]={on?.75f:0.0f,on?.78f:0.0f,on?.8f:0.0f,1};
        glMaterialfv(GL_FRONT_AND_BACK,GL_SPECULAR,spec);glMaterialf(GL_FRONT_AND_BACK,GL_SHININESS,on?42.0f:0.0f);
    }
    void Plate(float x,float y,float z,float r){
        Color(.88f,.95f,.91f);Cylinder(x,y,z,r*.77f,r,.065f,32);
        Color(.20f,.57f,.65f);glPushMatrix();glTranslatef(x,y+.07f,z);glRotatef(90,1,0,0);Torus(0,0,0,r*.86f,.022f,32);glPopMatrix();
    }
    void Burger(float x,float y,float z,float scale){
        glPushMatrix();glTranslatef(x,y,z);glScalef(scale,scale,scale);
        Color(.88f,.56f,.20f);Cylinder(0,0,0,.32f,.38f,.13f);
        Color(.29f,.10f,.06f);Cylinder(0,.13f,0,.38f,.38f,.115f);
        Color(.97f,.75f,.14f);Box(0,.245f,0,.57f,.045f,.57f);
        Color(.75f,.12f,.10f);Cylinder(0,.29f,0,.35f,.35f,.07f);
        Color(.22f,.67f,.23f);Cylinder(0,.36f,0,.41f,.38f,.065f);
        Color(.99f,.65f,.22f);Sphere(0,.445f,0,.40f,.19f,.40f);
        Color(1,.92f,.65f);
        for(int i=0;i<7;++i){float a=2*PI*i/7;Sphere(.25f*cosf(a),.585f,.25f*sinf(a),.034f,.012f,.02f,10);}
        glPopMatrix();
    }
    void Bottle(float x,float y,float z,float r,float g,float b){
        Color(r,g,b);Cylinder(x,y,z,.09f,.09f,.27f,16);Cylinder(x,y+.27f,z,.09f,.045f,.075f,16);
        Color(.96f,.86f,.59f);Cylinder(x,y+.345f,z,.048f,.025f,.075f,12);
    }
    float CeilingY(float z){
        float r=Krab::ROOF_RADIUS_Z-Krab::ROOF_SHELL_THICKNESS;
        float q=1-z*z/(r*r);if(q<0)q=0;
        return Krab::WALL_TOP_Y+(Krab::ROOF_RISE-Krab::ROOF_SHELL_THICKNESS)*sqrtf(q);
    }
    void Lamp(float x,float y,float z,float ceilingY,bool lit){
        Color(.23f,.27f,.25f);Rod(x,y+.35f,z,x,ceilingY,z,.035f);
        Color(.17f,.49f,.50f);Cylinder(x,y,z,.6f,.22f,.36f);
        Color(.15f,.33f,.34f);Cylinder(x,y-.07f,z,.63f,.63f,.09f);
        GLfloat emit[]={lit?.85f:0.0f,lit?.65f:0.0f,lit?.28f:0.0f,1};glMaterialfv(GL_FRONT_AND_BACK,GL_EMISSION,emit);
        Color(lit?1.0f:.48f,lit?.91f:.44f,lit?.58f:.28f);Sphere(x,y-.045f,z,.35f,.115f,.35f);
        GLfloat zero[]={0,0,0,1};glMaterialfv(GL_FRONT_AND_BACK,GL_EMISSION,zero);
    }
    void LifeRing(float x,float y,float z,float r){
        Color(.93f,.86f,.69f);Torus(x,y,z,r,r*.23f);
        // Four red bands on the torus, slightly raised above it.
        for(int k=0;k<4;++k){
            float a=k*PI/2;
            Color(.75f,.19f,.13f);
            for(int i=0;i<4;++i){
                float p=a-.16f+.08f*i,q=p+.08f;
                glBegin(GL_QUAD_STRIP);
                for(int j=0;j<=16;++j){
                    float t=2*PI*j/16,c=cosf(t),s=sinf(t),m=r*.237f;
                    glNormal3f(c*cosf(p),c*sinf(p),s);glVertex3f(x+(r+m*c)*cosf(p),y+(r+m*c)*sinf(p),z+m*s);
                    glNormal3f(c*cosf(q),c*sinf(q),s);glVertex3f(x+(r+m*c)*cosf(q),y+(r+m*c)*sinf(q),z+m*s);
                }glEnd();
            }
        }
    }
}
