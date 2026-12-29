
#include <pspkernel.h>
#include <pspdisplay.h>
#include <pspctrl.h>
#include <pspgu.h>
#include <pspgum.h>
#include <stdlib.h>
#include <math.h>
typedef struct { unsigned int c; float x,y,z; } V;
typedef struct { float x,y,z,vx,vy,vz; int a,tm,dmg,wpn; } Bullet;
typedef struct { float x,y,z,sz,life; unsigned int c; } Fx;
typedef struct { float x,y,z,vy,yaw,hp,mhp,shd,mshd,spd,sc; int tm,tp,cd,ab,acd,flash; } Mech;
typedef struct { float x,z,cap; int own; } Beacon;
static V __attribute__((aligned(16))) cube[36]={
{0xFFFFFFFF,-0.5,-0.5,0.5},{0xFFFFFFFF,0.5,-0.5,0.5},{0xFFFFFFFF,0.5,0.5,0.5},{0xFFFFFFFF,-0.5,-0.5,0.5},{0xFFFFFFFF,0.5,0.5,0.5},{0xFFFFFFFF,-0.5,0.5,0.5},
{0xFF888888,0.5,-0.5,-0.5},{0xFF888888,-0.5,-0.5,-0.5},{0xFF888888,-0.5,0.5,-0.5},{0xFF888888,0.5,-0.5,-0.5},{0xFF888888,-0.5,0.5,-0.5},{0xFF888888,0.5,0.5,-0.5},
{0xFFBBBBBB,-0.5,-0.5,-0.5},{0xFFBBBBBB,-0.5,-0.5,0.5},{0xFFBBBBBB,-0.5,0.5,0.5},{0xFFBBBBBB,-0.5,-0.5,-0.5},{0xFFBBBBBB,-0.5,0.5,0.5},{0xFFBBBBBB,-0.5,0.5,-0.5},
{0xFFCCCCCC,0.5,-0.5,0.5},{0xFFCCCCCC,0.5,-0.5,-0.5},{0xFFCCCCCC,0.5,0.5,-0.5},{0xFFCCCCCC,0.5,-0.5,0.5},{0xFFCCCCCC,0.5,0.5,-0.5},{0xFFCCCCCC,0.5,0.5,0.5},
{0xFFFFFFFF,-0.5,0.5,0.5},{0xFFFFFFFF,0.5,0.5,0.5},{0xFFFFFFFF,0.5,0.5,-0.5},{0xFFFFFFFF,-0.5,0.5,0.5},{0xFFFFFFFF,0.5,0.5,-0.5},{0xFFFFFFFF,-0.5,0.5,-0.5},
{0xFF555555,-0.5,-0.5,-0.5},{0xFF555555,0.5,-0.5,-0.5},{0xFF555555,0.5,-0.5,0.5},{0xFF555555,-0.5,-0.5,-0.5},{0xFF555555,0.5,-0.5,0.5},{0xFF555555,-0.5,-0.5,0.5}};
static int ex_cb(int a,int b,void*c){sceKernelExitGame();return 0;}
static int cb_th(SceSize a,void*b){sceKernelRegisterExitCallback(sceKernelCreateCallback("E",ex_cb,0));sceKernelSleepThreadCB();return 0;}
static void box(float x,float y,float z,float sx,float sy,float sz,float ry,unsigned int c){
sceGumPushMatrix();ScePspFVector3 p={x,y,z},s={sx,sy,sz};sceGumTranslate(&p);sceGumRotateY(ry);sceGumScale(&s);sceGuColor(c);
sceGumDrawArray(GU_TRIANGLES,GU_COLOR_8888|GU_VERTEX_32BITF|GU_TRANSFORM_3D,36,0,cube);sceGumPopMatrix();}
static void hud(float x,float y,float w,float h,unsigned int c){
V*v=(V*)sceGuGetMemory(6*sizeof(V));v[0]=(V){c,x,y,0};v[1]=(V){c,x+w,y,0};v[2]=(V){c,x+w,y+h,0};
v[3]=(V){c,x,y,0};v[4]=(V){c,x+w,y+h,0};v[5]=(V){c,x,y+h,0};
sceGuDrawArray(GU_TRIANGLES,GU_COLOR_8888|GU_VERTEX_32BITF|GU_TRANSFORM_2D,6,0,v);}
static void draw_mech_v3(Mech*m,float fr,int isp,int wpn){
float x=m->x,y=m->y,z=m->z,yaw=m->yaw,s=m->sc,cx=cosf(yaw),sz=sinf(yaw),fx=-sz,fz=-cx;
float st=sinf(fr*0.32f+x)*0.28f*s;
unsigned int cols[6]={0xFF1E88E5,0xFF33BB55,0xFFEEEEEE,0xFF666677,0xFFAA44CC,0xFF2266DD};
unsigned int col=(m->tm==0)?cols[m->tp]:0xFF2222DD;
unsigned int wcol[4]={0xFF333338,0xFFFFCC00,0xFF0077FF,0xFF22AA22};
box(x,0.02f,z,2.4f*s,0.02f,2.4f*s,yaw,0xFF1A1614);
box(x-cx*0.75f*s,y+0.25f*s,z+sz*0.75f*s,0.7f*s,0.35f*s,1.2f*s,yaw,0xFF2B2B30);
box(x+cx*0.75f*s,y+0.25f*s,z-sz*0.75f*s,0.7f*s,0.35f*s,1.2f*s,yaw,0xFF2B2B30);
box(x-cx*0.75f*s,y+0.8f*s+st,z+sz*0.75f*s,0.48f*s,0.8f*s,0.55f*s,yaw,0xFF555560);
box(x+cx*0.75f*s,y+0.8f*s-st,z-sz*0.75f*s,0.48f*s,0.8f*s,0.55f*s,yaw,0xFF555560);
box(x-cx*0.75f*s+fx*0.2f*s,y+1.15f*s+st,z+sz*0.75f*s+fz*0.2f*s,0.55f*s,0.35f*s,0.35f*s,yaw,col);
box(x+cx*0.75f*s+fx*0.2f*s,y+1.15f*s-st,z-sz*0.75f*s+fz*0.2f*s,0.55f*s,0.35f*s,0.35f*s,yaw,col);
box(x-cx*0.7f*s,y+1.5f*s+st*0.5f,z+sz*0.7f*s,0.52f*s,0.7f*s,0.6f*s,yaw,0xFF404048);
box(x+cx*0.7f*s,y+1.5f*s-st*0.5f,z-sz*0.7f*s,0.52f*s,0.7f*s,0.6f*s,yaw,0xFF404048);
box(x,y+1.85f*s,z,1.3f*s,0.45f*s,1.1f*s,yaw,0xFF33333A);
box(x,y+2.5f*s,z,2.0f*s,1.25f*s,1.5f*s,yaw,col);
box(x-fx*0.75f*s,y+2.55f*s,z-fz*0.75f*s,1.3f*s,1.0f*s,0.6f*s,yaw,0xFF3A3A42);
box(x+fx*0.72f*s,y+2.65f*s,z+fz*0.72f*s,1.15f*s,0.42f*s,0.35f*s,yaw,0xFFFFFF55);
box(x-cx*1.25f*s,y+2.75f*s,z+sz*1.25f*s,0.6f*s,0.75f*s,1.1f*s,yaw,col);
box(x+cx*1.25f*s,y+2.75f*s,z-sz*1.25f*s,0.6f*s,0.75f*s,1.1f*s,yaw,col);
box(x-cx*1.3f*s+fx*0.55f*s,y+2.6f*s,z+sz*1.3f*s+fz*0.55f*s,0.36f*s,0.36f*s,1.8f*s,yaw,isp?wcol[wpn]:0xFF222228);
box(x+cx*1.3f*s+fx*0.55f*s,y+2.6f*s,z-sz*1.3f*s+fz*0.55f*s,0.36f*s,0.36f*s,1.8f*s,yaw,isp?wcol[wpn]:0xFF222228);
if(m->flash>0)box(x+fx*1.6f*s,y+2.6f*s,z+fz*1.6f*s,0.9f*s,0.9f*s,0.9f*s,yaw+fr,0xFF00FFFF);
if(m->shd>0.0f)box(x,y+2.3f*s,z,3.3f*s,3.4f*s,3.3f*s,yaw+fr*0.03f,0x44FFFF00);
if(m->tp==4&&m->ab>0)box(x,y+2.3f*s,z,3.0f*s,3.0f*s,3.0f*s,yaw-fr*0.05f,0x44FF33FF);
if(!isp){float pct=m->hp/m->mhp;box(x,y+4.1f*s,z,2.2f,0.22f,0.22f,yaw,0xFF222222);
box(x,y+4.12f*s,z,2.1f*pct,0.24f,0.24f,yaw,(m->tm==0)?0xFFFFAA00:0xFF2222FF);}
}
