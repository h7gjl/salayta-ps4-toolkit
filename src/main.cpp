#include <SDL2/SDL.h>
#include <cstdio>
#include <cstring>
#include <cstdlib>

static const int W = 1920, H = 1080;
static SDL_Window *window = nullptr;
static SDL_Renderer *renderer = nullptr;
static int page = 0, selected = 0;
static bool running = true;
static const char *nav[] = {"OVERVIEW", "DIAGNOSTICS", "STORAGE", "ADD-ONS", "SETTINGS"};
static const int navCount = 5;

static const unsigned char font[][5] = {
 {0x7E,0x11,0x11,0x11,0x7E},{0x7F,0x49,0x49,0x49,0x36},{0x3E,0x41,0x41,0x41,0x22},
 {0x7F,0x41,0x41,0x22,0x1C},{0x7F,0x49,0x49,0x49,0x41},{0x7F,0x09,0x09,0x09,0x01},
 {0x3E,0x41,0x49,0x49,0x7A},{0x7F,0x08,0x08,0x08,0x7F},{0x00,0x41,0x7F,0x41,0x00},
 {0x20,0x40,0x41,0x3F,0x01},{0x7F,0x08,0x14,0x22,0x41},{0x7F,0x40,0x40,0x40,0x40},
 {0x7F,0x02,0x0C,0x02,0x7F},{0x7F,0x04,0x08,0x10,0x7F},{0x3E,0x41,0x41,0x41,0x3E},
 {0x7F,0x09,0x09,0x09,0x06},{0x3E,0x41,0x51,0x21,0x5E},{0x7F,0x09,0x19,0x29,0x46},
 {0x46,0x49,0x49,0x49,0x31},{0x01,0x01,0x7F,0x01,0x01},{0x3F,0x40,0x40,0x40,0x3F},
 {0x1F,0x20,0x40,0x20,0x1F},{0x7F,0x20,0x18,0x20,0x7F},{0x63,0x14,0x08,0x14,0x63},
 {0x07,0x08,0x70,0x08,0x07},{0x61,0x51,0x49,0x45,0x43},
 {0x3E,0x51,0x49,0x45,0x3E},{0x00,0x42,0x7F,0x40,0x00},{0x62,0x51,0x49,0x49,0x46},
 {0x22,0x49,0x49,0x49,0x36},{0x18,0x14,0x12,0x7F,0x10},{0x2F,0x49,0x49,0x49,0x31},
 {0x3E,0x49,0x49,0x49,0x32},{0x01,0x71,0x09,0x05,0x03},{0x36,0x49,0x49,0x49,0x36},
 {0x26,0x49,0x49,0x49,0x3E}
};
static int glyphIndex(char c) {
 if(c>='A'&&c<='Z') return c-'A';
 if(c>='0'&&c<='9') return 26+c-'0';
 return -1;
}
static void color(Uint8 r,Uint8 g,Uint8 b,Uint8 a=255){SDL_SetRenderDrawColor(renderer,r,g,b,a);}
static void rect(int x,int y,int w,int h,Uint8 r,Uint8 g,Uint8 b){color(r,g,b);SDL_Rect q{x,y,w,h};SDL_RenderFillRect(renderer,&q);}
static void text(const char *s,int x,int y,int scale,Uint8 r=220,Uint8 g=230,Uint8 b=245){
 color(r,g,b);
 for(;*s;s++,x+=6*scale){int k=glyphIndex(*s);if(k<0)continue;
  for(int col=0;col<5;col++)for(int row=0;row<7;row++)if(font[k][col]&(1<<row)){
   SDL_Rect q{x+col*scale,y+row*scale,scale,scale};SDL_RenderFillRect(renderer,&q);
  }
 }
}
static void panel(int x,int y,int w,int h){rect(x,y,w,h,19,27,43);rect(x,y,w,3,47,119,190);}
static void drawOverview(){
 text("CONSOLE STATUS",470,190,4,110,190,235);
 panel(470,250,430,190);text("MODEL",500,285,3,120,145,170);text("PS4 PRO",500,340,5);
 panel(930,250,430,190);text("FIRMWARE",960,285,3,120,145,170);text("NOT READ",960,340,5,245,190,90);
 panel(1390,250,430,190);text("GOLDHEN",1420,285,3,120,145,170);text("NOT READ",1420,340,5,245,190,90);
 panel(470,480,1350,250);text("TOOLKIT STATUS",500,515,3,120,145,170);
 text("NATIVE APP SHELL INITIALIZED",500,575,4,95,210,160);
 text("LIVE SYSTEM APIs ARE NOT CONNECTED YET",500,640,3,245,190,90);
}
static void drawDiagnostics(){
 text("LIVE DIAGNOSTICS",470,190,4,110,190,235);
 const char *lines[]={"SYSTEM INFORMATION API     PENDING","GOLDHEN SERVICE CHECK       PENDING","FTP READ-ONLY CONNECTION    PENDING","STORAGE CAPACITY API        PENDING","FILE SCAN ENGINE            DISABLED"};
 for(int i=0;i<5;i++){panel(470,260+i*115,1350,86);text(lines[i],510,290+i*115,3,220,230,245);}
 text("NO TEST IS MARKED SUCCESS WITHOUT A REAL RESULT",470,870,2,245,190,90);
}
static void drawGeneric(const char *heading,const char *line1,const char *line2){
 text(heading,470,190,4,110,190,235);panel(470,270,1350,350);
 text(line1,520,340,4);text(line2,520,430,3,245,190,90);
 text("READ-ONLY MODE - NO FILES WILL BE CHANGED",520,520,2,120,190,220);
}
static void draw(){
 color(8,13,23);SDL_RenderClear(renderer);
 rect(0,0,1920,112,12,20,34);text("SALAYTA",70,36,6,85,190,245);text("PS4 TOOLKIT",390,48,3,205,220,240);
 text("NATIVE HOME BREW",1540,48,2,120,160,185);
 rect(50,150,340,850,13,21,35);
 for(int i=0;i<navCount;i++){int y=190+i*112;if(i==page)rect(70,y-18,300,76,28,67,99);text(nav[i],105,y,3,i==page?255:135,i==page?255:160,i==page?255:190);}
 text("D-PAD NAVIGATE",75,850,2,115,145,170);text("CROSS SELECT",75,890,2,115,145,170);text("CIRCLE BACK",75,930,2,115,145,170);
 if(page==0)drawOverview();
 else if(page==1)drawDiagnostics();
 else if(page==2)drawGeneric("STORAGE MANAGER","FILE SCAN ENGINE IS NOT CONNECTED","NO PATHS HAVE BEEN READ");
 else if(page==3)drawGeneric("ADD-ON INSPECTOR","GAME ADD-ON SCAN IS NOT CONNECTED","NO GAME FILES HAVE BEEN READ");
 else drawGeneric("SETTINGS","SALAYTA PS4 TOOLKIT  -  VERSION 0.1.0","TARGET: PS4 PRO / FIRMWARE 12.52");
 rect(0,1030,1920,50,12,20,34);text("SALAYTA PROJECT",70,1045,2,110,140,165);text("BUILD 0.1.0",1650,1045,2,110,140,165);
 SDL_RenderPresent(renderer);
}
int main(int argc,char **argv){
 (void)argc;(void)argv;
 if(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_JOYSTICK)!=0)return 1;
 window=SDL_CreateWindow("SALAYTA PS4 TOOLKIT",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,W,H,0);
 if(!window){SDL_Quit();return 2;}
 renderer=SDL_CreateRenderer(window,-1,SDL_RENDERER_SOFTWARE);
 if(!renderer){SDL_Surface *s=SDL_GetWindowSurface(window);renderer=SDL_CreateSoftwareRenderer(s);}
 if(!renderer){SDL_DestroyWindow(window);SDL_Quit();return 3;}
 if(SDL_NumJoysticks()>0)SDL_JoystickOpen(0);
 while(running){
  SDL_Event e;
  while(SDL_PollEvent(&e)){
   if(e.type==SDL_QUIT)running=false;
   if(e.type==SDL_JOYHATMOTION){if(e.jhat.value&SDL_HAT_UP)page=(page+navCount-1)%navCount;if(e.jhat.value&SDL_HAT_DOWN)page=(page+1)%navCount;}
   if(e.type==SDL_JOYBUTTONDOWN){
    if(e.jbutton.button==0){selected=page;}
    if(e.jbutton.button==1){page=0;}
    if(e.jbutton.button==6)running=false;
   }
   if(e.type==SDL_KEYDOWN){if(e.key.keysym.sym==SDLK_UP)page=(page+navCount-1)%navCount;if(e.key.keysym.sym==SDLK_DOWN)page=(page+1)%navCount;if(e.key.keysym.sym==SDLK_ESCAPE)running=false;}
  }
  draw();SDL_Delay(16);
 }
 SDL_DestroyRenderer(renderer);SDL_DestroyWindow(window);SDL_Quit();return 0;
}
