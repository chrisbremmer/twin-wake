#include <gb/gb.h>
#include <gb/cgb.h>

typedef uint8_t U;
typedef int8_t S;
typedef uint16_t W;

const U letters[][5]={
{62,9,9,9,62},{63,37,37,37,26},{30,33,33,33,18},{63,33,33,18,12},
{63,37,37,37,33},{63,5,5,5,1},{30,33,41,41,58},{63,4,4,4,63},
{33,33,63,33,33},{16,32,32,32,31},{63,4,10,17,32},{63,32,32,32,32},
{63,2,4,2,63},{63,2,4,8,63},{30,33,33,33,30},{63,9,9,9,6},
{30,33,41,17,46},{63,9,9,25,38},{18,37,37,37,24},{1,1,63,1,1},
{31,32,32,32,31},{15,16,32,16,15},{63,16,8,16,63},{51,12,12,12,51},
{3,4,56,4,3},{49,41,37,35,33},
{30,49,45,35,30},{0,34,63,32,0},{50,41,41,41,38},{18,33,37,37,26},
{12,10,9,63,8},{23,37,37,37,25},{30,37,37,37,24},{1,1,57,5,3},
{26,37,37,37,26},{6,41,41,41,30}
};
const W bg[]={
RGB(2,3,8),RGB(5,8,15),RGB(10,19,24),RGB(28,31,31),
RGB(2,3,8),RGB(9,5,14),RGB(24,9,12),RGB(31,24,7),
RGB(2,3,8),RGB(4,9,13),RGB(6,20,20),RGB(9,31,27),
RGB(2,3,8),RGB(6,6,14),RGB(15,12,24),RGB(31,14,24)};
const W obj[]={
0,RGB(5,13,25),RGB(9,29,31),RGB(31,31,31),
0,RGB(10,7,19),RGB(20,12,31),RGB(31,23,31),
0,RGB(18,3,9),RGB(31,10,6),RGB(31,28,15),
0,RGB(10,12,5),RGB(31,24,3),RGB(31,31,31),
0,RGB(4,14,12),RGB(6,30,19),RGB(29,31,26)};
const char art[][65]={
"0000000000000000000000000000000000000000000000000000000000000000",
"0000000000000000000000000002000000000000000000000000000000000000",
"0000000000020000002320000002000000000000000000000000000000000000",
"0000000000000000000000000111222200000000000000000000000000000000",
"2222222211111111111111111111111111111111000000000011111101222222",
"3333222222222211211111112111111121111111211111112111111121111111",
"0011100001222100123332101231321012333210122222100111110000000000",
"0000111100012222001221110122111112211111121111111211111112111111",
"1111111111222211123333211232232112322321123333211122221111111111",
"3111311131131113113111311311131131113111311311131131113113111311",
"0000000000000000000000000000000000000000000000000000000000000000",
"0000000000000000000000000000000000000000000000000000000000000000",
// ship
"0300000002330000002333320333333301222222001233330233100001100000",
"0000000000000000221000003333330022222333111111000000000000000000",
"0000000000000000000022200233333300002220000000000000000000000000",
"0000000000000000012222222333333312222222000000000000000000000000",
"2000000203200230013333101232232112111121012222100201102001000010",
"0000000000110000013310000133100000110000000000000000000000000000",
"0000000002000020000330000033330000333300000330000200002000000000",
"3000200001000003000000100000000000000000010000003000002000020003",
"0001111100122222012333331233111112311111123111111231111112311111",
"0000000000033000003333000333333003333330003333000003300000000000",
"0000000000000000023333322333333302333332000000000000000000000000",
"0000000000000000002220001233320000222000000000000000000000000000"
};
U buf[16];
void graphics(void){
 U i,j,k,v,a,b;
 for(i=0;i!=24;i++){
  for(j=0;j<8;j++){
   a=b=0;
   for(k=0;k<8;k++){
    v=art[i][8*j+k]-48;
    a=a*2+(v&1); b=b*2+(v>>1);
   }
   buf[j*2]=a;buf[j*2+1]=b;
  }
  set_bkg_data(i,1,buf); set_sprite_data(i,1,buf);
 }
 for(i=0;i<36;i++){
  for(j=0;j<8;j++){
   a=0;
   for(k=0;k<5;k++) if(j&&(letters[i][k]&(1<<(j-1))))a|=64>>k;
   buf[j*2]=buf[j*2+1]=a;
  }
  set_bkg_data(32+i,1,buf);
 }
}
U glyph(U c){return c==' '?0:c<65?58+c-48:32+c-65;}
void label(U x,U y,const char *s,U pal){
 while(*s){
  VBK_REG=1;set_bkg_tile_xy(x,y,pal);VBK_REG=0;
  set_bkg_tile_xy(x++,y,glyph(*s++));
 }
}
void logo(void){
 const char *word="TWINWAKE";
 U i,j,k,u,v,m;
 W row;
 for(i=0;i<8;i++)for(u=0;u<4;u++){
  for(j=0;j<8;j++){
   row=0;m=j+(u&2)*4;
   if(m>=2&&m<14)for(k=0;k<5;k++)
    if(letters[word[i]-65][k]&(1<<((m-2)/2)))row|=0xc000>>(2*k+(14-m)/4);
   v=(u&1)?(U)row:row>>8;
   buf[2*j]=m==10?0:v;buf[2*j+1]=v;
  }
  j=2+i*2+(u&1)+(i>=4);k=3+(u>>1);
  set_bkg_data(70+i*4+u,1,buf);
  VBK_REG=1;set_bkg_tile_xy(j,k,i<4?2:1);VBK_REG=0;
  set_bkg_tile_xy(j,k,70+i*4+u);
 }
}
void tone(W pitch,U env,U sweep){
 NR10_REG=sweep;NR11_REG=0x80;NR12_REG=env;NR13_REG=pitch;NR14_REG=128|(pitch>>8);
}
void blast(U noise){
 NR41_REG=0;NR42_REG=0xb2;NR43_REG=noise;NR44_REG=128;
}
U stage,hp,x,y,oldx[64],oldy[64],p,ex,ey,keys,prev,shield,kills,power;
U gate,pair,ty,by,lit[2],src[2],flash,over,freeze,seconds,sub;
W frame;
typedef struct {U x,y;} Point;
Point shot[14],foe[5],orb[4],spark;
S vel[4];
U age;
void field(void){
 U i,j,t; W r=413;
 move_bkg(0,0);
 VBK_REG=1;fill_bkg_rect(0,0,32,18,stage?3:0);VBK_REG=0;
 for(j=0;j<16;j++)for(i=0;i<32;i++){
  r=(r>>1)^((r&1)?0xb400u:0);
  t=(U)r<42?1:(U)r<47?2:(U)r<54?3:0;
  if(j==0||j==15)t=(i%7==0)?9:4;
  set_bkg_tile_xy(i,j,t);
 }
}
void spr(U n,U a,U b,U tile,U pal){
 set_sprite_tile(n,tile);set_sprite_prop(n,pal);move_sprite(n,a+8,b+16);
}
void pilot(U n,U a,U b,U pal){
 spr(n,a-8,b-4,12,pal);spr(n+1,a,b-4,13,pal);
 spr(n+2,a-15,b-4,(frame&4)?23:14,pal==1?1:3);
}
void input(void){vsync();prev=keys;keys=joypad();}
void screen(const char *head,const char *line){
 U i;
 DISPLAY_OFF;HIDE_WIN;for(i=0;i<40;i++)hide_sprite(i);field();
 if(!head){
  logo();pilot(0,74,60,0);pilot(3,103,60,1);
  label(3,9,"A  HOLD TO FIRE",0);
  label(3,10,"B  HOLD FOR ECHO",3);
  label(1,12,"HIT BOTH GATE EYES",1);
  label(3,13,"WITH TWO SHIPS",1);
 }else{
  label(4,5,head,1);label(2,8,line,0);
 }
 label(4,16,"START  LAUNCH",2);DISPLAY_ON;
 do{input();}while(!(keys&~prev&J_START));
 tone(1700,0xa2,0x15);
}
void hint(void){
 const char *msg=gate?(freeze?"LINK BROKEN  ":"SPLIT FIRE   "):power?"RAPID CANNON ":"3 KO FOR X2  ";
 const char *echo=(keys&J_B)?"ECHO ON":"B  ECHO";
 U i;
 for(i=0;i<13;i++)set_win_tile_xy(i,1,glyph(msg[i]));
 for(i=0;i<7;i++)set_win_tile_xy(13+i,1,glyph(echo[i]));
}
void hud(void){
 const char *s=gate?"LINK":"WAVE";
 U i;
 for(i=0;i<4;i++)set_win_tile_xy(i,0,glyph(s[i]));
 set_win_tile_xy(5,0,59+stage);
 set_win_tile_xy(8,0,glyph('H'));set_win_tile_xy(9,0,58+hp);
 set_win_tile_xy(11,0,glyph(power?'X':'K'));set_win_tile_xy(12,0,58+(power?2:kills));
 hint();
 set_win_tile_xy(15,0,glyph(gate?'T':' '));
 set_win_tile_xy(16,0,gate?58+seconds/10:0);set_win_tile_xy(17,0,gate?58+seconds%10:0);
 set_win_tile_xy(19,0,gate?58+2-pair:0);
}
void start(void){
 U i;
 DISPLAY_OFF;for(i=0;i<40;i++)hide_sprite(i);field();
 VBK_REG=1;fill_win_rect(0,0,20,1,2);fill_win_rect(0,1,13,1,1);fill_win_rect(13,1,7,1,3);VBK_REG=0;
 fill_win_rect(0,0,20,2,0);move_win(7,128);SHOW_WIN;
 x=28;y=64;hp=4;
 for(i=0;i<64;i++){oldx[i]=x;oldy[i]=y;}
 for(i=0;i<14;i++) shot[i].x=0;
 for(i=0;i<5;i++)foe[i].x=0;
 for(i=0;i<4;i++)orb[i].x=0;
 gate=pair=frame=shield=flash=freeze=over=age=kills=power=p=seconds=0;

 hud();DISPLAY_ON;
}
void targets(void){
 ty=stage?(pair?48:24):(pair?20:40);by=128-ty;
 lit[0]=lit[1]=0;
}
// Armor, hinges and the central gun remain behind the two live eyes.
void boss(void){
 U i,j,t;
 DISPLAY_OFF;field();gate=1;targets();seconds=10;sub=60;
 for(i=14;i<20;i++)for(j=1;j<15;j++){
  U d=j>7?15-j:j;
  if(i==14&&d<2)continue;
  t=i==14?5:(i==15&&d==1)?7:i==19?9:d==7?8:d==6?4:5;
  if(i>=16&&d<6)t=d==1?4:i==18?9:d==3?6:5;
  VBK_REG=1;set_bkg_tile_xy(i,j,((d==7||i==19)?1:stage?3:0)|(j>7?64:0)|(i==17?32:0));VBK_REG=0;
  set_bkg_tile_xy(i,j,t);
 }
 for(i=0;i<5;i++)foe[i].x=0;
 tone(900,0xb4,0x34);hud();DISPLAY_ON;
}
U near(U a,U b,U r){return (U)(a-b+r)<=2*r;}
void hit(void){
 if(shield)return;
 shield=70;blast(0x61);
 if(!--hp)over=1;
 hud();
}
void boom(U a,U b){
 spark.x=a;spark.y=b;age=12;blast(0x42);
}
void attack(U a,U b){
 U i;
 for(i=0;i<4;i++)if(!orb[i].x){
  orb[i].x=a;orb[i].y=b;
  vel[i]=near(y,b,14)?0:y>b?1:-1;break;
 }
}
void enemies(void){
 U i;
 Point *e;
 const U lanes[]={64,40,88,64,32,96,64,48,80,64,24,104};
 if(!gate&&frame<288&&frame%24==0){
  i=(frame/24)%5;
  foe[i].x=160;foe[i].y=lanes[stage?11-frame/24:frame/24];
 }
 for(i=0;i<5;i++){
  e=&foe[i];
  if(e->x){
   e->x-=2;
   if(stage&&((frame&1)==0))e->y+=((frame+8*i)&32)?1:-1;
   if(e->x==104&&i%2)attack(e->x,e->y);
   if(near(e->x,x,9)&&near(e->y,y,6)){e->x=0;hit();}
  }
 }
 if(gate&&!freeze&&(frame%(stage?46:70)==0))attack(113,64);
 for(i=0;i<4;i++){
  e=&orb[i];
  if(e->x){
   if(e->x<=2){e->x=0;continue;}
   e->x-=2;e->y+=vel[i];
   if(near(e->x,x,7)&&near(e->y,y,5)){e->x=0;hit();}
  }
 }
}
void fire(U a,U b,U n){
 U i;
 for(i=n;i<14;i+=2)if(!shot[i].x){
  shot[i].x=a+6;shot[i].y=b;
  if(!n){NR21_REG=128;NR22_REG=0x51;NR23_REG=150;NR24_REG=135;}
  break;
 }
}
void shots(void){
 U i,j;
 Point *s,*e;
 if((keys&J_A)&&!(frame&(power?7:15))){
  fire(x,y,0);if(keys&J_B)fire(ex,ey,1);
 }
 for(i=0;i<14;i++){
  s=&shot[i];if(!s->x)continue;
  s->x+=4;
  if(gate&&s->x>=114){
   s->x=0;
   if(freeze)continue;
   j=s->y<64?0:1;
   if(near(s->y,j?by:ty,power?10:8)){
    lit[j]=15;src[j]=i&1;tone(j?1810:1700,0x72,0);
    // A single cannon cannot open both eyes, even with staggered shots.
    if(lit[1-j]&&src[0]!=src[1]){
     boom(116,s->y);freeze=32;pair++;hud();
    }
   }
  }else if(s->x>160)s->x=0;
  else for(j=0;j<5;j++){
   e=&foe[j];
   if(e->x&&near(s->x,e->x,7)&&near(s->y,e->y,power?8:5)){
    boom(e->x,e->y);s->x=e->x=0;
    if(!power&&++kills==3){power=1;tone(1320,0xb4,0x16);}
    hud();break;
   }
  }
 }
}
void draw(void){
 U i,j,b,pal;
 for(i=0;i<40;i++)hide_sprite(i);
 if(!(shield&4))pilot(0,x,y,0);
 if(keys&J_B)pilot(3,ex,ey,1);
 else if(!near(y,ey,5))spr(3,ex-4,ey-4,19,1);
 if(gate)for(i=0;i<2;i++){
  b=(i?by:ty)-8;pal=freeze?4:lit[i]?0:2;
  for(j=0;j<4;j++)spr(6+i*4+j,108+8*(j&1),b+4*(j&2),20,pal|(j&1?32:0)|(j&2?64:0));
  spr(14+i,112,b+4,(freeze||lit[i])?21:16,freeze?4:lit[i]?0:3);
 }
 for(i=0;i<4;i++)if(orb[i].x)spr(16+i,orb[i].x-3,orb[i].y-3,17,2);
 for(i=0;i<5;i++)if(foe[i].x)spr(20+i,foe[i].x-4,foe[i].y-4,16,2);
 for(i=0;i<14;i++)if(shot[i].x)spr(25+i,shot[i].x-4,shot[i].y-4,power?22:15,(i&1)?1:power?3:0);
 if(age){age--;spr(39,spark.x-4,spark.y-4,age>6?18:19,3);}
}
void play(void){
 start();
 while(!over){
  input();
  if((keys&~prev)&J_START){
   do{input();}while(!((keys&~prev)&J_START));
  }
  if((keys^prev)&J_B)hint();
  if(keys&J_LEFT&&x>16)x-=2;
  if(keys&J_RIGHT&&x<94)x+=2;
  if(keys&J_UP&&y>14)y-=2;
  if(keys&J_DOWN&&y<114)y+=2;
  ex=oldx[p];ey=oldy[p];oldx[p]=x;oldy[p]=y;p=(p+1)&63;
  if(shield)shield--;
  if(frame==352)boss();
  if(!gate)SCX_REG=(U)frame;
  else{
   if(lit[0])lit[0]--;
   if(lit[1])lit[1]--;
   if(freeze){
    SCX_REG=(freeze&2)?2:0;
    if(!--freeze){
     if(pair==2){over=3;break;}
     targets();hint();tone(1900,0xa3,0);
    }
   }else if(!--sub){
    sub=60;
    if(!--seconds){over=2;break;}
    if(seconds<=3)tone(1100,0x92,0);
    hud();
   }
  }
  enemies();shots();draw();frame++;
 }
}
void main(void){
 DISPLAY_OFF;
 cpu_fast();
 NR52_REG=128;NR50_REG=119;NR51_REG=255;
 set_bkg_palette(0,4,bg);set_sprite_palette(0,5,obj);graphics();
 SHOW_BKG;SHOW_SPRITES;DISPLAY_ON;
 screen(0,0);
 while(1){
  play();
  if(over==3){
   tone(1450,0xc6,0x16);
   if(stage){stage=0;screen("ORBIT CLEAR","BOTH GATES OPEN");}
   else {stage=1;screen("GATE 1 OPEN","NEXT  VIOLET RIM");}
  }else screen(over==1?"HULL LOST":"GATE CLOSED","RETRY THIS WAVE");
 }
}
