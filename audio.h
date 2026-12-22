// Fjordrally - lyd: alt syntetiseres, egenkomponert musikk
#pragma once
#include "gfx.h"
#define RATE 22050
typedef struct{int type;float f,sl,ph,vol;int t,len;}Voice;
static Voice vox[12];static float eng_f[4],eng_v[4],eng_ph[4],eng_lp;static SDL_AudioDeviceID adev;
static int song=-1,mpos,music_on=1;static float mph[5];
// Trinn i skala: a=grunntone. '.'=hold '-'=pause. 64 aattendedeler.
typedef struct{int bpm,root;int scale[7];const char*mel,*ch;}Song;
static const Song songs[3]={
 {112,57,{0,2,4,6,7,9,11},"e.g.h.g.e.c.b.--c.e.d.b.c...--a.f.h.j.h.g.f.e.-d.f.e.b.a...----","adebadba"},
 {152,62,{0,2,4,6,7,9,11},"a.ce-cefe.c.b.d.c.eg-hgfe.g.e---h.gh-jhgf.d.f.h.g.ec-bdca...e.--","abadeaba"},
 {144,57,{0,2,3,5,7,8,10},"h..g.e.g.f..e.c.d..f.h.f.e......j..h.g.h.f..h.f.e.d.c.b.a.....--","afgaadea"}};
static int deg(const Song*s,int d){return s->root+s->scale[((d%7)+7)%7]+12*(d>=0?d/7:-1);}
static float hz(float n){return 440*powf(2,(n-69)/12);}
static float osc(int ty,float p){p-=floorf(p);return ty==0?(p<.5f?1:-1):ty==1?4*fabsf(p-.5f)-1:ty==2?(p<.25f?1:-1):2*p-1;}
static void audio_cb(void*u,Uint8*st,int bytes){(void)u;int16_t*o=(int16_t*)st;static u32 nz=77;static float nv;
  static float mf[4];static int mstep=-1,mheld;
  for(int i=0;i<bytes/2;i++){float x=0;
    if(song>=0&&music_on){const Song*s=&songs[song];int sl=RATE*30/s->bpm,stp=(mpos/sl)%64,in=mpos%sl;float e=1-(float)in/sl;
      if(stp!=mstep){mstep=stp;int c=s->ch[stp/8]-'a';static const int arp[8]={0,2,4,2,0,4,2,4};
        mf[1]=hz(deg(s,c)-24+(stp%4==3?7:0));mf[2]=hz(deg(s,c+arp[stp%8]));
        char m=s->mel[stp];if(m=='-')mf[0]=0;else if(m!='.'){mf[0]=hz(deg(s,m-'a')+12);mheld=0;}}
      mheld++;
      if(mf[0]>0){float vib=1+.004f*sinf(mheld*.0016f)*(mheld>4000);mph[0]+=mf[0]*vib/RATE;x+=osc(2,mph[0])*.12f*(.35f+.65f*expf(-mheld*.00018f));}
      mph[1]+=mf[1]/RATE;x+=osc(1,mph[1])*.26f*(stp%2?.6f:1)*(.3f+.7f*e);mph[2]+=mf[2]/RATE;x+=osc(0,mph[2])*.045f*e*e;
      nz=nz*1664525+1013904223;float n=(int)(nz>>16&0xff)/128.f-1;
      if(stp%4==2)x+=n*.13f*e*e*e*e;else x+=n*.035f*e*e*e*e*e*e;
      if(stp%4==0&&in<1700){float q=in/1700.f;x+=sinf(28*sqrtf(q))*.32f*(1-q);}
      mpos++;}
    float en=0;for(int k=0;k<4;k++)if(eng_v[k]>0){eng_ph[k]+=eng_f[k]/RATE;if(eng_ph[k]>1000)eng_ph[k]-=1000;
      en+=(osc(3,eng_ph[k])+.6f*osc(0,eng_ph[k]*.5f))*eng_v[k];}
    eng_lp+=(en-eng_lp)*.10f;x+=eng_lp;
    for(int k=0;k<12;k++){Voice*v=&vox[k];if(v->t>=v->len)continue;float e=1-(float)v->t/v->len;
      if(v->type==9){v->ph+=v->f/RATE;if(v->ph>1){v->ph-=1;nz=nz*1664525+1013904223;nv=(int)(nz>>16&0xff)/128.f-1;}x+=nv*v->vol*e;}
      else{v->ph+=v->f/RATE;x+=osc(v->type,v->ph)*v->vol*e;}
      v->f*=v->sl;v->t++;}
    x=clampf(x*.8f,-1,1);o[i]=(int16_t)(x*30000);}}
static void tone(int type,float f,float sl,float vol,float sec){if(!adev)return;SDL_LockAudioDevice(adev);int b=0;
  for(int k=0;k<12;k++){if(vox[k].t>=vox[k].len){b=k;break;}if(vox[k].len-vox[k].t<vox[b].len-vox[b].t)b=k;}
  vox[b]=(Voice){type,f,sl,0,vol,0,(int)(sec*RATE)};SDL_UnlockAudioDevice(adev);}
static void play_song(int s){if(!adev){song=s;return;}SDL_LockAudioDevice(adev);if(song!=s){song=s;mpos=0;}SDL_UnlockAudioDevice(adev);}
enum{S_MOVE,S_OK,S_BEEP,S_GO,S_BOX,S_BOOST,S_HIT,S_THROW,S_BUMP,S_HOP,S_LAP,S_SPLASH,S_SHIELD,S_WIN};
static void sfx(int s,float v){if(v<=.03f)return;switch(s){
  case S_MOVE:tone(2,500,1,.15f*v,.05f);break;case S_OK:tone(2,520,1.0001f,.2f*v,.09f);tone(2,780,1.0001f,.15f*v,.16f);break;
  case S_BEEP:tone(0,440,1,.25f*v,.3f);break;case S_GO:tone(0,880,1,.28f*v,.7f);break;
  case S_BOX:tone(1,600,1.00012f,.35f*v,.2f);tone(2,900,1.00012f,.12f*v,.25f);break;
  case S_BOOST:tone(9,3000,1.00006f,.35f*v,.6f);tone(3,120,1.00009f,.2f*v,.5f);break;
  case S_HIT:tone(9,2200,.9998f,.5f*v,.45f);tone(0,300,.9998f,.25f*v,.5f);break;
  case S_THROW:tone(1,900,.9998f,.4f*v,.2f);break;case S_BUMP:tone(9,900,.9998f,.4f*v,.12f);break;
  case S_HOP:tone(1,260,1.00012f,.3f*v,.12f);break;case S_LAP:tone(2,660,1,.2f*v,.15f);tone(2,990,1,.15f*v,.4f);break;
  case S_SPLASH:tone(9,5000,.9999f,.5f*v,.8f);break;case S_SHIELD:tone(1,440,1.00005f,.3f*v,.5f);break;
  case S_WIN:tone(2,587,1,.2f*v,.8f);tone(2,740,1,.18f*v,.9f);tone(2,880,1,.18f*v,1.2f);break;}}
static void audio_init(void){SDL_AudioSpec a={0};a.freq=RATE;a.format=AUDIO_S16SYS;a.channels=1;a.samples=1024;a.callback=audio_cb;
  adev=SDL_OpenAudioDevice(NULL,0,&a,NULL,0);if(adev)SDL_PauseAudioDevice(adev,0);else fprintf(stderr,"lyd: %s\n",SDL_GetError());}
