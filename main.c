#include "gfx3.h"
PSP_MODULE_INFO("WarRobots3D_v3",0,3,0);PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER|THREAD_ATTR_VFPU);
static unsigned int __attribute__((aligned(16))) list[262144];
static Fx fx_list[32]={0};
static void spawn_fx(float x,float y,float z,float sz,unsigned int c){
for(int i=0;i!=32;i++)if(0>=fx_list[i].life){fx_list[i]=(Fx){x,y,z,sz,12.0f,c};break;}}
int main(void){
int th=sceKernelCreateThread("u",cb_th,0x11,0xFA0,0,0);if(th>=0)sceKernelStartThread(th,0,0);
sceGuInit();sceGuStart(GU_DIRECT,list);sceGuDrawBuffer(GU_PSM_8888,0,512);sceGuDispBuffer(480,272,(void*)0x88000,512);sceGuDepthBuffer((void*)0x110000,512);
sceGuOffset(2048-240,2048-136);sceGuViewport(2048,2048,480,272);sceGuDepthRange(65535,0);sceGuScissor(0,0,480,272);sceGuEnable(GU_SCISSOR_TEST);
sceGuDepthFunc(GU_GEQUAL);sceGuEnable(GU_DEPTH_TEST);sceGuShadeModel(GU_SMOOTH);sceGuEnable(GU_CULL_FACE);sceGuFrontFace(GU_CCW);
sceGuFinish();sceGuSync(0,0);sceDisplayWaitVblankStart();sceGuDisplay(GU_TRUE);sceCtrlSetSamplingCycle(0);sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);
const float MHP[6]={250,105,170,135,140,480},MSHD[6]={0,0,0,110,0,0},MSPD[6]={0.22f,0.42f,0.29f,0.32f,0.38f,0.19f},MSC[6]={1.0f,0.82f,0.95f,0.95f,0.9f,1.45f};
Mech m[10];for(int i=0;i!=10;i++){int tm=(i>=5)?1:0,tp=i%5;m[i]=(Mech){(i%5-2)*16.0f,0,tm?-58.0f:58.0f,0,tm?3.14f:0,MHP[tp],MHP[tp],MSHD[tp],MSHD[tp],MSPD[tp],MSC[tp],tm,tp,20+i*7,0,0,0};}
Beacon bcn[3]={{-34,0,0,0},{0,0,0,0},{34,0,0,0}};Bullet bul[80]={0};
float bpts=100.0f,rpts=100.0f,fr=0.0f;int wpn=0;unsigned int pb=0;SceCtrlData pad;
while(1){fr+=1.0f;sceCtrlReadBufferPositive(&pad,1);unsigned int pr=pad.Buttons&~pb;pb=pad.Buttons;
if(pr&PSP_CTRL_RTRIGGER){int nt=(m[0].tp+1)%6;m[0].tp=nt;m[0].hp=m[0].mhp=MHP[nt];m[0].shd=m[0].mshd=MSHD[nt];m[0].spd=MSPD[nt];m[0].sc=MSC[nt];m[0].ab=0;m[0].acd=0;}
if(pr&PSP_CTRL_LTRIGGER)wpn=(wpn+1)%4;
if(0.0f>=m[0].hp&&(pr&PSP_CTRL_START)){m[0].x=0;m[0].y=0;m[0].z=58;m[0].hp=m[0].mhp;m[0].shd=m[0].mshd;}
if(pad.Buttons&PSP_CTRL_SQUARE)m[0].yaw+=0.05f;if(pad.Buttons&PSP_CTRL_CIRCLE)m[0].yaw-=0.05f;
float ax=((int)pad.Lx-128)/128.0f,ay=((int)pad.Ly-128)/128.0f;if(0.15f>fabsf(ax))ax=0;if(0.15f>fabsf(ay))ay=0;
float fx=-sinf(m[0].yaw),fz=-cosf(m[0].yaw),rx=cosf(m[0].yaw),rz=-sinf(m[0].yaw);
if(m[0].hp>0.0f){if(m[0].ab>0)m[0].ab--;if(m[0].acd>0)m[0].acd--;if(m[0].flash>0)m[0].flash--;
if((pr&PSP_CTRL_TRIANGLE)&&m[0].acd==0){
if(m[0].tp==1||m[0].tp==2){m[0].vy=0.48f;m[0].acd=(m[0].tp==1)?180:400;}
if(m[0].tp==3){m[0].ab=240;m[0].acd=480;}
if(m[0].tp==4){int tgt=-1;float bd=65.0f;for(int j=5;j!=10;j++)if(m[j].hp>0){float d=hypotf(m[j].x-m[0].x,m[j].z-m[0].z);if(bd>d){bd=d;tgt=j;}}
if(tgt>=0){spawn_fx(m[0].x,2,m[0].z,2.5f,0xFFFF00FF);m[0].x=m[tgt].x+sinf(m[tgt].yaw)*6.0f;m[0].z=m[tgt].z+cosf(m[tgt].yaw)*6.0f;m[0].yaw=m[tgt].yaw;m[0].ab=180;m[0].acd=480;spawn_fx(m[0].x,2,m[0].z,2.5f,0xFFFF00FF);}}
if(m[0].tp==5){spawn_fx(m[0].x,1.5f,m[0].z,9.0f,0xFF0055FF);m[0].acd=360;for(int j=5;j!=10;j++)if(m[j].hp>0&&18.0f>hypotf(m[j].x-m[0].x,m[j].z-m[0].z))m[j].hp-=75.0f;}}
float sp=m[0].spd*((m[0].tp==3&&m[0].ab>0)?1.65f:1.0f);m[0].x+=(fx*(-ay)+rx*ax)*sp;m[0].z+=(fz*(-ay)+rz*ax)*sp;
if(m[0].cd>0)m[0].cd--;
if((pad.Buttons&PSP_CTRL_CROSS)&&m[0].cd==0){m[0].flash=3;
int cnt=(wpn==3)?5:2,dmg=(wpn==0)?14:((wpn==1)?24:((wpn==2)?38:15)),rcd=(wpn==0)?7:((wpn==1)?14:((wpn==2)?22:26));
float bspd=(wpn==2)?1.15f:1.75f;
for(int k=0;k!=cnt;k++){float spr=(wpn==3)?((k-2)*0.12f):0.0f,sd=(wpn==3)?0.0f:(k==0?-1.0f:1.0f)*m[0].sc;
float bx=fx*cosf(spr)-fz*sinf(spr),bz=fx*sinf(spr)+fz*cosf(spr);
for(int i=0;i!=80;i++)if(!bul[i].a){bul[i]=(Bullet){m[0].x+rx*sd+fx*1.5f,m[0].y+2.5f*m[0].sc,m[0].z+rz*sd+fz*1.5f,bx*bspd,0,bz*bspd,1,0,dmg,wpn};break;}}
m[0].cd=rcd;}}
for(int i=0;i!=10;i++){if(0.0f>=m[i].hp){if(i!=0&&0>=--m[i].cd){m[i].hp=m[i].mhp;m[i].shd=m[i].mshd;m[i].z=(m[i].tm==0)?58.0f:-58.0f;m[i].x=(rand()%60)-30;}continue;}
if(m[i].flash>0)m[i].flash--;if(m[i].mshd>0&&m[i].mshd>m[i].shd&&((int)fr%15==0))m[i].shd+=2.0f;
m[i].y+=m[i].vy;if(m[i].y>0)m[i].vy-=0.022f;else{m[i].y=0;m[i].vy=0;}
if(-76>m[i].x)m[i].x=-76;if(m[i].x>76)m[i].x=76;if(-76>m[i].z)m[i].z=-76;if(m[i].z>76)m[i].z=76;
if(i!=0){int tgt=-1;float best=9999.0f;for(int j=0;j!=10;j++)if(m[j].hp>0&&m[j].tm!=m[i].tm){float d=hypotf(m[j].x-m[i].x,m[j].z-m[i].z);if(best>d){best=d;tgt=j;}}
float gx=(tgt>=0&&48.0f>best)?m[tgt].x:bcn[i%3].x,gz=(tgt>=0&&48.0f>best)?m[tgt].z:bcn[i%3].z,dx=gx-m[i].x,dz=gz-m[i].z,dist=sqrtf(dx*dx+dz*dz)+0.01f;
m[i].yaw=atan2f(-dx,-dz);if(dist>15.0f){m[i].x+=(dx/dist)*0.16f;m[i].z+=(dz/dist)*0.16f;}
if(tgt>=0&&58.0f>best&&0>=--m[i].cd){m[i].cd=45+(i%4)*12;m[i].flash=3;float edx=m[tgt].x-m[i].x,edz=m[tgt].z-m[i].z,ed=sqrtf(edx*edx+edz*edz)+0.01f;
for(int k=0;k!=80;k++)if(!bul[k].a){bul[k]=(Bullet){m[i].x,2.3f,m[i].z,(edx/ed)*1.15f,0,(edz/ed)*1.15f,1,m[i].tm,14,0};break;}}}}
int bb=0,rb=0;for(int b=0;b!=3;b++){int bc=0,rc=0;for(int i=0;i!=10;i++)if(m[i].hp>0&&8.0f>hypotf(m[i].x-bcn[b].x,m[i].z-bcn[b].z)){if(m[i].tm==0)bc++;else rc++;}
if(bc>0&&rc==0)bcn[b].cap+=0.6f;if(rc>0&&bc==0)bcn[b].cap-=0.6f;if(bcn[b].cap>100){bcn[b].cap=100;bcn[b].own=1;}if(-100>bcn[b].cap){bcn[b].cap=-100;bcn[b].own=2;}
if(bcn[b].own==1)bb++;if(bcn[b].own==2)rb++;}
if(bb>rb)rpts-=0.03f*(bb-rb);if(rb>bb)bpts-=0.03f*(rb-bb);if(0>=bpts||0>=rpts){bpts=100;rpts=100;}
sceGuStart(GU_DIRECT,list);sceGuClearColor(0xFF3A2A1E);sceGuClearDepth(0);sceGuClear(GU_COLOR_BUFFER_BIT|GU_DEPTH_BUFFER_BIT);
sceGumMatrixMode(GU_PROJECTION);sceGumLoadIdentity();sceGumPerspective(65,16.0f/9.0f,0.5f,230);sceGumMatrixMode(GU_VIEW);sceGumLoadIdentity();
ScePspFVector3 eye={m[0].x+sinf(m[0].yaw)*12.5f,m[0].y+6.8f,m[0].z+cosf(m[0].yaw)*12.5f},cen={m[0].x-sinf(m[0].yaw)*9,m[0].y+2.6f,m[0].z-cosf(m[0].yaw)*9},up={0,1,0};
sceGumLookAt(&eye,&cen,&up);sceGumMatrixMode(GU_MODEL);sceGumLoadIdentity();
box(0,-0.5f,0,164,1,164,0,0xFF3B3630);box(0,-0.45f,0,18,1,164,0,0xFF4D463E);box(0,-0.45f,0,164,1,14,0,0xFF4D463E);
box(-24,5,-24,9,10,9,0,0xFF6B635B);box(24,5,-24,9,10,9,0,0xFF6B635B);box(-24,5,24,9,10,9,0,0xFF6B635B);box(24,5,24,9,10,9,0,0xFF6B635B);
box(0,4,-42,16,8,5,0,0xFF5C554E);box(0,4,42,16,8,5,0,0xFF5C554E);
for(int b=0;b!=3;b++){unsigned int bc=(bcn[b].own==1)?0xFFFF8800:((bcn[b].own==2)?0xFF2222FF:0xFFDDDDDD);box(bcn[b].x,0.1f,bcn[b].z,13,0.15f,13,0,bc);box(bcn[b].x,5.5f,bcn[b].z,0.6f,11,0.6f,fr*0.03f,bc);}
for(int i=0;i!=10;i++)if(m[i].hp>0)draw_mech_v3(&m[i],fr,i==0,wpn);
for(int i=0;i!=80;i++){if(!bul[i].a)continue;bul[i].x+=bul[i].vx;bul[i].z+=bul[i].vz;if(fabsf(bul[i].x)>80||fabsf(bul[i].z)>80){bul[i].a=0;continue;}
for(int j=0;j!=10;j++)if(m[j].hp>0&&m[j].tm!=bul[i].tm&&2.2f>m[j].y&&2.3f*m[j].sc>hypotf(bul[i].x-m[j].x,bul[i].z-m[j].z)){
float dmg=bul[i].dmg*((m[j].tp==4&&m[j].ab>0)?0.25f:1.0f);
if(m[j].shd>0&&bul[i].wpn!=1){m[j].shd-=dmg;if(0>m[j].shd)m[j].shd=0;}else m[j].hp-=dmg;
if(bul[i].wpn==2){spawn_fx(bul[i].x,bul[i].y,bul[i].z,3.8f,0xFF0066FF);for(int k=0;k!=10;k++)if(m[k].hp>0&&m[k].tm!=bul[i].tm&&7.0f>hypotf(bul[i].x-m[k].x,bul[i].z-m[k].z))m[k].hp-=18.0f;}
else spawn_fx(bul[i].x,bul[i].y,bul[i].z,1.1f,0xFF00FFFF);
bul[i].a=0;break;}
unsigned int bcol=(bul[i].tm==1)?0xFF3333FF:((bul[i].wpn==1)?0xFFFFFF00:((bul[i].wpn==2)?0xFF0066FF:0xFF00EEFF));
if(bul[i].a)box(bul[i].x,bul[i].y,bul[i].z,bul[i].wpn==2?0.55f:0.32f,0.32f,1.0f,0,bcol);}
for(int i=0;i!=32;i++)if(fx_list[i].life>0){float k=fx_list[i].life/12.0f;box(fx_list[i].x,fx_list[i].y,fx_list[i].z,fx_list[i].sz*(1.4f-k),fx_list[i].sz*(1.4f-k),fx_list[i].sz*(1.4f-k),fr*0.2f,fx_list[i].c);fx_list[i].life-=1.0f;}
sceGuDisable(GU_DEPTH_TEST);hud(14,246,130,12,0xFF111111);if(m[0].hp>0)hud(16,248,126*(m[0].hp/m[0].mhp),8,0xFF33CC44);
hud(14,234,130,8,0xFF111111);if(m[0].mshd>0)hud(16,236,126*(m[0].shd/m[0].mshd),4,0xFFFFFF00);else if(m[0].acd==0&&m[0].tp!=0)hud(16,236,126,4,0xFF00DDFF);
unsigned int wc[4]={0xFF00DDFF,0xFFFFFF00,0xFF0066FF,0xFF33CC44};hud(386,246,80,12,0xFF111111);hud(388,248,76,8,wc[wpn]);
hud(115,10,115,10,0xFF111111);hud(117+111*(1.0f-bpts/100.0f),12,111*(bpts/100.0f),6,0xFFFF8800);hud(250,10,115,10,0xFF111111);hud(252,12,111*(rpts/100.0f),6,0xFF2222FF);
for(int b=0;b!=3;b++){unsigned int sc=(bcn[b].own==1)?0xFFFF8800:((bcn[b].own==2)?0xFF2222FF:0xFFAAAAAA);hud(226+b*10,24,8,8,sc);}
hud(238,124,4,10,0xAAFFFFFF);hud(235,127,10,4,0xAAFFFFFF);sceGuEnable(GU_DEPTH_TEST);
sceGuFinish();sceGuSync(0,0);sceDisplayWaitVblankStart();sceGuSwapBuffers();}return 0;}

