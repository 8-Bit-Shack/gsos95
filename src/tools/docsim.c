// ES5503-Nachbau (Rechnung wie MAME): Schreibprotokoll je Takt -> Ausgabe je Kanal (Oszillatorpaar)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
static uint8_t RAM[65536]; static int RES[8]={9,10,11,12,13,14,15,16};
typedef struct { uint32_t acc; int freq, vol, ptr, size, res, ctl; } Osc;
static Osc O[32];
static void wr(int r,int v){ int o=r&31;
  switch(r>>5){ case 0:O[o].freq=(O[o].freq&0xFF00)|v;break; case 1:O[o].freq=(O[o].freq&0xFF)|(v<<8);break;
  case 2:O[o].vol=v;break; case 4:O[o].ptr=v;break;
  case 5: if((O[o].ctl&1)&&!(v&1)) O[o].acc=0; O[o].ctl=v; break;
  case 6:O[o].size=(v>>3)&7;O[o].res=v&7;break; } }
static int step(int k){ Osc*o=&O[k]; if(o->ctl&1) return 0;
  int rs=RES[o->res]-o->size; uint32_t ws=256u<<o->size; uint32_t alt=o->acc>>rs;
  o->acc=(o->acc+o->freq)&0xFFFFFF; int mode=(o->ctl>>1)&3;
  int d=RAM[((o->ptr<<8)+(alt&(ws-1)))&0xFFFF];
  if(d==0||alt>=ws){
    if(mode==0&&d!=0){ o->acc-=ws<<rs; alt-=ws; d=RAM[((o->ptr<<8)+alt)&0xFFFF]; }
    else { o->ctl|=1; if(mode==3){ Osc*p=&O[k^1]; p->ctl&=~1; p->acc=0; } return 0; } }
  return (d-128)*o->vol; }
int main(int c,char**v){ // ram log out o0 nch
  FILE*f=fopen(v[1],"rb"); fread(RAM,1,65536,f); fclose(f);
  for(int i=0;i<32;i++){O[i].ctl=1;}
  int o0=atoi(v[4]), nch=atoi(v[5]);
  f=fopen(v[2],"rb"); FILE*g=fopen(v[3],"wb"); int32_t rec[3]; int have=fread(rec,4,3,f)==3; // tick, reg, val ; reg<0: n samples
  int16_t buf[16];
  while(have){ if(rec[1]<0){ for(int i=0;i<rec[2];i++){ for(int ch=0;ch<nch;ch++){ int a=step(o0+2*ch); int b=step(o0+2*ch+1); int s=(a+b)/2; buf[ch]=s; } fwrite(buf,2,nch,g);} }
    else wr(rec[1],rec[2]); have=fread(rec,4,3,f)==3; }
  fclose(g); return 0; }
