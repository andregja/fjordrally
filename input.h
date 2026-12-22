// Fjordrally - tastatur og haandkontrollere (leser RetroPies egen knappekonfig)
#pragma once
#include "gfx.h"
enum{B_GAS=1,B_BRAKE=2,B_DRIFT=4,B_ITEM=8,B_START=16,B_SEL=32,B_UP=64,B_DOWN=128,B_LEFT=256,B_RIGHT=512,B_TURBO=1024,
  B_OK=B_GAS|B_ITEM|B_START,B_BACK=B_BRAKE|B_SEL};
typedef struct{int now,edge;float steer;}Ctl;
enum{K_B,K_Y,K_A,K_X,K_L,K_R,K_ST,K_SE,K_UP,K_DN,K_LT,K_RT,K_LXM,K_LXP,K_LYM,K_LYP,K_N};
static const char*ra_names[K_N]={"b","y","a","x","l","r","start","select","up","down","left","right","l_x_minus","l_x_plus","l_y_minus","l_y_plus"};
static const int ra_bits[K_N]={B_GAS,B_BRAKE,B_ITEM,B_TURBO,B_TURBO,B_DRIFT,B_START,B_SEL,B_UP,B_DOWN,B_LEFT,B_RIGHT,B_LEFT,B_RIGHT,B_UP,B_DOWN};
typedef struct{int kind,i,s;}Bind; // 1 knapp, 2 akse, 3 hatt
typedef struct{SDL_Joystick*j;SDL_GameController*gc;int ra;Bind b[K_N];}Pad;
static Pad pads[4];static int npads;
#include <dirent.h>
static int ra_load(Pad*p){const char*dirs[]={"/opt/retropie/configs/all/retroarch-joypads","/opt/retropie/configs/all/retroarch/autoconfig"};
  const char*name=SDL_JoystickName(p->j);if(!name)return 0;
  for(int d=0;d<2;d++){DIR*D=opendir(dirs[d]);if(!D)continue;struct dirent*e;while((e=readdir(D))){
      size_t nl=strlen(e->d_name);if(nl<4||strcmp(e->d_name+nl-4,".cfg"))continue; // ikke .cfg.bak
      char path[600];snprintf(path,sizeof path,"%s/%s",dirs[d],e->d_name);
      FILE*f=fopen(path,"r");if(!f)continue;char l[400];int match=0,any=0;Bind b[K_N];memset(b,0,sizeof b);
      while(fgets(l,sizeof l,f)){char k[100],v[200];if(sscanf(l," %99[^ =] = \"%199[^\"]\"",k,v)!=2)continue;
        if(!strcmp(k,"input_device")&&!strcmp(v,name))match=1;
        for(int i=0;i<K_N;i++){char w[60];snprintf(w,sizeof w,"input_%s_btn",ra_names[i]);
          if(!strcmp(k,w)){any=1;if(v[0]=='h'){const char*q=v+1;int h=strtol(q,(char**)&q,10);b[i]=(Bind){3,h,!strcmp(q,"up")?1:!strcmp(q,"right")?2:!strcmp(q,"down")?4:8};}
            else if(v[0]>='0'&&v[0]<='9')b[i]=(Bind){1,atoi(v),0};}
          snprintf(w,sizeof w,"input_%s_axis",ra_names[i]);
          if(!strcmp(k,w)&&(v[0]=='+'||v[0]=='-')&&!b[i].kind){any=1;b[i]=(Bind){2,atoi(v+1),v[0]=='-'?-1:1};}}}
      fclose(f);if(match&&any){memcpy(p->b,b,sizeof b);closedir(D);return 1;}}closedir(D);}
  return 0;}
static void pads_scan(void){for(int i=0;i<npads;i++){if(pads[i].gc)SDL_GameControllerClose(pads[i].gc);else SDL_JoystickClose(pads[i].j);}
  npads=0;for(int i=0;i<SDL_NumJoysticks()&&npads<4;i++){Pad*p=&pads[npads];memset(p,0,sizeof*p);
    p->j=SDL_JoystickOpen(i);if(!p->j)continue;
    if(SDL_JoystickNumButtons(p->j)<2){SDL_JoystickClose(p->j);continue;}
    p->ra=ra_load(p);
    if(!p->ra&&SDL_IsGameController(i)){p->gc=SDL_GameControllerOpen(i);SDL_JoystickClose(p->j);p->j=SDL_GameControllerGetJoystick(p->gc);}
    else if(!p->ra){static const Bind d[K_N]={{1,0,0},{1,2,0},{1,1,0},{1,3,0},{1,4,0},{1,5,0},{1,7,0},{1,6,0},{3,0,1},{3,0,4},{3,0,8},{3,0,2},{2,0,-1},{2,0,1},{2,1,-1},{2,1,1}};memcpy(p->b,d,sizeof d);}
    fprintf(stderr,"kontroller %d: %s (%s)\n",npads+1,SDL_JoystickName(p->j),p->ra?"RetroPie-oppsett":p->gc?"SDL-oppsett":"standard");npads++;}}
static void pad_read(Pad*p,int*b,float*st){float a=0;
  if(p->gc){
#define G(x) SDL_GameControllerGetButton(p->gc,SDL_CONTROLLER_BUTTON_##x)
    if(G(A))*b|=B_GAS;if(G(X))*b|=B_BRAKE;if(G(B))*b|=B_ITEM;if(G(RIGHTSHOULDER))*b|=B_DRIFT;if(G(Y)||G(LEFTSHOULDER))*b|=B_TURBO;
    if(G(START))*b|=B_START;if(G(BACK))*b|=B_SEL;if(G(DPAD_UP))*b|=B_UP;if(G(DPAD_DOWN))*b|=B_DOWN;if(G(DPAD_LEFT))*b|=B_LEFT;if(G(DPAD_RIGHT))*b|=B_RIGHT;
    if(SDL_GameControllerGetAxis(p->gc,SDL_CONTROLLER_AXIS_TRIGGERRIGHT)>12000)*b|=B_DRIFT;
    a=SDL_GameControllerGetAxis(p->gc,SDL_CONTROLLER_AXIS_LEFTX)/32767.f;float y=SDL_GameControllerGetAxis(p->gc,SDL_CONTROLLER_AXIS_LEFTY)/32767.f;
    if(y<-.6f)*b|=B_UP;if(y>.6f)*b|=B_DOWN;if(a<-.6f)*b|=B_LEFT;if(a>.6f)*b|=B_RIGHT;
  }else for(int i=0;i<K_N;i++){Bind q=p->b[i];float v=0;
    if(q.kind==1)v=SDL_JoystickGetButton(p->j,q.i);else if(q.kind==2)v=q.s*SDL_JoystickGetAxis(p->j,q.i)/32767.f;
    else if(q.kind==3)v=!!(SDL_JoystickGetHat(p->j,q.i)&q.s);
    if((i==K_LXM||i==K_LXP||i==K_LT||i==K_RT)&&v>.18f){float s=(i==K_LXM||i==K_LT)?-v:v;if(fabsf(s)>fabsf(a))a=s;}
    if(v>.55f)*b|=ra_bits[i];}
  if(fabsf(a)>.18f&&fabsf(a)>fabsf(*st))*st=clampf(a,-1,1);}
static void key_read(int set,int*b){const Uint8*k=SDL_GetKeyboardState(NULL);
#define K(x) k[SDL_SCANCODE_##x]
  if(set==0){if(K(UP))*b|=B_UP|B_GAS;if(K(DOWN))*b|=B_DOWN|B_BRAKE;if(K(LEFT))*b|=B_LEFT;if(K(RIGHT))*b|=B_RIGHT;
    if(K(RSHIFT)||K(X))*b|=B_DRIFT;if(K(C))*b|=B_TURBO;if(K(RCTRL)||K(SPACE)||K(Z))*b|=B_ITEM;if(K(RETURN))*b|=B_START;if(K(ESCAPE))*b|=B_SEL;}
  else{if(K(W))*b|=B_UP|B_GAS;if(K(S))*b|=B_DOWN|B_BRAKE;if(K(A))*b|=B_LEFT;if(K(D))*b|=B_RIGHT;if(K(LSHIFT))*b|=B_DRIFT;if(K(Q))*b|=B_TURBO;if(K(LCTRL)||K(E))*b|=B_ITEM;}}
static Ctl ctl[4];
static int touch_bits; // satt av touch-knappene i nettversjonen
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
EMSCRIPTEN_KEEPALIVE void web_touch(int b){touch_bits=b;}
#endif
static void input_poll(int players){SDL_GameControllerUpdate();SDL_JoystickUpdate();
  for(int p=0;p<4;p++){int b=0,kb=0;float s=0;if(p<npads)pad_read(&pads[p],&b,&s);
    if(p==0&&npads>=players)key_read(0,&kb);else if(p>=npads&&p-npads<2)key_read(p-npads,&kb);
    // opp/ned paa tastatur er ogsaa gass/brems; det skal ikke gi OK/tilbake i menyen
    if(p==0)b|=touch_bits;if(kb&B_LEFT)s=-1;if(kb&B_RIGHT)s=1;b|=kb;
    if((b&B_LEFT)&&!s)s=-1;if((b&B_RIGHT)&&!s)s=1;
    int ed=b&~ctl[p].now;if(kb&(B_UP|B_DOWN))ed&=~(B_GAS|B_BRAKE);
    ctl[p].edge=ed;ctl[p].now=b;ctl[p].steer=s;}}
