#include "MusicBoxScene.h"
#include "../audio/WinterAudio.h"
#include "../render/PixelRenderTarget.h"
#include <M5Unified.h>
#include <math.h>
namespace scene {
namespace {
using R=render::PixelRenderTarget;
constexpr int cx=31;
constexpr float tau=6.2831853f;
uint16_t color(unsigned c,float k=1.f){
    int r=int((c>>16)*k),g=int(((c>>8)&255)*k),b=int((c&255)*k);
    uint16_t v=(r>>3)<<11|(g>>2)<<5|(b>>3);
    return (v>>8)|(v<<8);
}
void ellipse(R& p,int x,int y,int w,int h,unsigned c,float k=1){
    for(int j=-h;j<=h;j++){
        int a=int(w*sqrtf(1.f-float(j*j)/(h*h))+.4f);
        p.drawHLine(x-a,y+j,2*a+1,color(c,k));
    }
}
void cross(R& p,int x,int y,float k){
    p.drawHLine(x-1,y,3,color(0xffb230,k));p.drawVLine(x,y-1,3,color(0xffb230,k));
    p.putPixel(x,y,color(0xffffc4,k));
}
void base(R& p,float light,float angle){
    const float k=.66f+.34f*light;
    for(int x=11;x<=47;x+=36) {
        p.fillRect(x,98,6,5,color(0x60300c,k));p.fillRect(x+1,100,4,3,color(0xc3721c,k));
        p.drawVLine(x+2,100,3,color(0xffcc61,k));
    }
    // Cylindrical walnut case, with brass inlay following the rim curvature.
    for(int i=-27;i<=27;i++){
        float w=sqrtf(1-i*i/729.f);int shift=int(5*w);
        float shine=.46f+.35f*w+.19f*cosf(i*.23f);
        p.drawVLine(cx+i,72+shift,24,color(0x411805,shine*k));
        p.drawVLine(cx+i,79+shift,12,color(0x813519,shine*k));
        p.drawVLine(cx+i,80+shift,2,color(0x48200d,k));
        p.drawVLine(cx+i,92+shift,2,color(0xad5019,shine*k));
        for(int dy=0;dy<=16;dy+=16){
            p.drawVLine(cx+i,75+shift+dy,2,color(0xcf751e,shine*k));
            p.putPixel(cx+i,75+shift+dy,color(0xffcd60,shine*k));
        }
    }
    cross(p,31,90,k);p.putPixel(27,90,color(0xe19826,k));p.putPixel(35,90,color(0xe19826,k));
    p.fillRect(58,83,5,3,color(0xb96519,k));p.drawHLine(59,83,5,color(0xffda69,k));
    float turn=tau*audio::winter.keyPhase();
    int dy=int(roundf(3*cosf(turn))),size=dy<0?-dy:dy;
    for(int j=-1;j<=1;j+=2){
        int y=84+j*dy,x=63+int(roundf(j*sinf(turn)));
        ellipse(p,x,y,3,size?size:1,0xf4a738,k);
        if(size>=2)ellipse(p,x,y,1,1,0x090401);
        p.drawHLine(x-1,y-size,3,color(j==1?0xffdb75:0xffbe52,k));
    }
    ellipse(p,cx,72,28,7,0x74340e,k);
    ellipse(p,cx,71,27,7,0xffbd43,k);
    ellipse(p,cx,71,25,6,0x9d4818,k);
    for(int j=0;j<5;j++)ellipse(p,cx,71,23-j*3,5-j,0xffc557,(.51f+j*.11f)*k);
    for(int j=0;j<12;j++){
        float q=angle+j*tau/12;
        p.putPixel(cx+int(26*cosf(q)),71+int(6*sinf(q)),color(0xffeb99,k));
    }
}
void fir(R& p,int x,int y,float light,float angle,float pulse){
    float k=.68f+.32f*light;
    p.fillRect(x-2,y-9,5,10,color(0x713618,k));p.drawVLine(x-1,y-7,7,color(0xad5422,k));
    for(int t=3;t>=0;t--){
        int w=6+t*2,top=y-37+t*7;
        for(int i=-w;i<=w;i++){
            int d=i<0?-i:i,first=top+d*(10+t)/w;
            int last=top+11+t-(d%4==2);
            unsigned shade=i<0?0x23633a:0x124329;
            p.drawVLine(x+i,first,last-first+1,color(shade,k));
            p.drawVLine(x+i,last-1,2,color(0x0a301e,k));
            if(d<w)p.putPixel(x+i,first,color(0x3d8550,k));
        }
    }
    for(int j=0;j<9;j++){
        int a=x+int((3+j*.8f)*cosf(angle+j*2.56f)),b=y-30+j*3;
        float l=.26f+light*(.58f+.16f*pulse);
        if(light>.25f)p.fillCircle(a,b,1,color(0xb77d24,l));
        p.putPixel(a,b,color(0xfff6ac,l));
    }
    int sy=y-40;
    const char* star[]={"...*...","..***..","*******",".*****.","..***..",".**.**."};
    for(int j=0;j<6;j++)for(int i=0;i<7;i++)if(star[j][i]=='*')
        p.putPixel(x+i-3,sy+j-2,color(0xffb32c,k));
    cross(p,x,sy,k);
}
// Front half of the orbit. Project each point before rounding to a pixel so
// the head follows a smaller circle than the rump, with no pose swap at 90°.
void nearDeer(R& p, float c, float s, float k){
    const int y=71+int(roundf(4.45f*s));
    const int face=c<0?-1:1;
    const float side=fabsf(c);
    auto X=[&](float forward,float across=0.f){
        return int(roundf(cx+(forward-14)*c+across*s));
    };
    const auto milk=color(0xffefc4,k), gold=color(0xe7ac62,k);
    const auto hoof=color(0x391c0d,k), ivory=color(0xfffbde,k);
    const auto caramel=color(0xd99751,k), coat=color(0xf5c77e,k);
    const auto horn=color(0xf6ab34,k);
    auto span=[&](int a,int b,int h,uint16_t ink){
        p.drawHLine(a<b?a:b,y-h,(a<b?b-a:a-b)+1,ink);
    };
    auto stroke=[&](int a,int h,int b,int end,uint16_t ink){
        int len=h-end;
        if(len==0){span(a,b,h,ink);return;}
        if((b>a?b-a:a-b)>len){
            int n=(b>a?b-a:a-b);
            for(int j=0;j<=n;j++)
                p.putPixel(a+(b>a?j:-j),y-h+int(roundf(float(len)*j/n)),ink);
            return;
        }
        for(int i=0;i<=len;i++)
            p.putPixel(a+int(roundf(float(b-a)*i/len)),y-h+i,ink);
    };
    // The shadow follows the hoof line, narrowing as the deer turns.
    ellipse(p,X(-2),y,4+int(roundf(4*side)),1,0x904317,.7f);
    // Legs on the far side of the figurine are in shadow.
    for(int layer=-1;layer<=1;layer+=2){
        int t=layer*face;
        bool near=layer==1;
        int floorFront=int(roundf(s*2));
        int back=X(near?-9:-4,-2*t),front=X(near?0:4,1.4f*t);
        int knee=X(near?-8:-5,-1.8f*t);
        auto leg=near?milk:gold;
        auto hind=side<.28f?milk:leg;
        stroke(X(near?-6:-5,-1.5f*t),8,knee,4,hind);
        stroke(knee,4,back,0,hind);
        if(side>.16f)stroke(X(near?0:1,1.2f*t),8,front,floorFront,leg);
        p.putPixel(back,y,hoof);
        if(side>.16f)p.putPixel(front,y-floorFront,hoof);
    }
    int head=X(4), hip=X(-5),chest=X(1);
    // The horns diverge from the crown instead of sliding across it.
    for(int t=-1;t<=1;t+=2){
        bool near=t!=face;
        int root=X(near?2:4,1.3f*t);
        int bend=X(near?-2:4,3.25f*t);
        int tip=X(near?-3.5f:5,3.35f*t);
        stroke(tip,24,bend,21,horn);
        stroke(bend,21,root,19,horn);
        int fork=X(near?-6.7f:5,5.0f*t);
        stroke(fork,22,bend,21,horn);
        p.putPixel(fork,y-23,horn);
        stroke(X(near?-1:3,1.6f*t),23,bend,21,horn);
    }
    // Neck, ears and the back of the head. The muzzle slips behind the cheek.
    for(int h=10;h<=15;h++){
        int mid=X(2+(h-10)*.34f);
        span(mid-1,mid+1,h,milk);
        if(s>.42f)p.putPixel(mid,y-h,gold);
    }
    for(int t=-1;t<=1;t+=2){
        int ear=X(t==face?2:0,5*t);
        if(t==face && side>.61f)continue;
        int base=X(3,1.7f*t);
        stroke(ear,19,base,17,milk);
        span(ear,base,18,coat);
    }
    if(side>.34f){
        int nose=X(10);
        span(head,nose,17,milk);span(head,X(8),16,milk);
        if(side>.49f)p.putPixel(nose,y-18,hoof);
    }
    for(int h=15;h<=19;h++){
        int r=(h==15||h==19)?1:2;
        span(head-r,head+r,h,milk);
        if(s>.32f)span(head-r+1,head+r-1,h,coat);
    }
    if(side>.55f)p.putPixel(X(4)+face*int(roundf(s*2)),y-17,hoof);
    // Narrow haunch and a lighter belly, with separate anchors for the tail.
    for(int h=6;h<=11;h++){
        int w=(h==11||h==6)?1:2;
        int back=hip-face*w,front=chest+face*w;
        if(h==6 && side>.45f) {
            span(back,hip+face,h,milk);
            span(chest-face,front,h,milk);
            continue;
        }
        span(back,front,h,h==11?gold:milk);
        if(s>.22f)span(back,hip+face*w,h,h==6?gold:coat);
        if(h==6 && side<.42f){
            p.putPixel(hip-2,y-h,milk);
            p.putPixel(hip+2,y-h,milk);
        }
        if(side<.4f && h<10 && h>6)span(hip-1,hip+1,h,gold);
        if(h==7 && side>.43f)span(hip+face,chest-face,h,gold);
        if(h==11 && side>.27f)p.putPixel(back,y-h,caramel);
        if(h==10 && side>.4f)p.putPixel(X(-2),y-h,coat);
    }
    for(int t=-1;t<=1;t+=2)
        p.putPixel(X(-5,1.6f*t),y-9,ivory);
    int tail=X(-9);
    stroke(tail,12,X(-6),9,ivory);
    p.putPixel(X(-8),y-10,ivory);
    if(s>.5f)span(X(-8)-face,X(-7),11,ivory);
    if(s>.7f){
        p.putPixel(hip,y-8,caramel);
        p.putPixel(hip,y-7,caramel);
        p.putPixel(hip,y-9,ivory);
        if(side<.12f){
            span(hip-1,hip+1,11,ivory);
            span(hip-1,hip+1,10,ivory);
        }
    }
}

void farDeer(R& p,int x,int y,int facing,float k,float side){
    if(side<.23f){
        // Front and rear poses as the turntable passes its near and far points.
        const unsigned coat=0xffecc2;
        for(int sign=-1;sign<=1;sign+=2){
            p.drawVLine(x+3*sign,y-8,8,color(0xffde99,k));
            p.putPixel(x+3*sign,y,color(0x351709,k));
            p.drawVLine(x+5*sign,y-24,6,color(0xe29632,k));
            p.drawHLine(x+(sign<0?-7:3),y-21,5,color(0xffbb46,k));
            p.putPixel(x+7*sign,y-22,color(0xfbb244,k));
            p.drawVLine(x+3*sign,y-21,4,color(0xffc24c,k));
            p.drawHLine(x+(sign<0?-6:3),y-17,4,color(coat,k));
        }
        ellipse(p,x,y-9,4,5,coat,k);
        p.fillRect(x-2,y-15,5,6,color(coat,k));
        ellipse(p,x,y-15,4,4,coat,k);
        for(int i=-2;i<=2;i+=4)p.putPixel(x+i,y-15,color(0x2b1207));
        p.drawHLine(x-1,y-12,2,color(0x5b3116,k));
        return;
    }
    // Profile sprite anchored at the hooves, facing toward the centre.
    static const char* art[]={
    ".....a........a.....",
    "..a..a.a....a.a.....",
    "..aa.aa.....aa......",
    "...aaaa......a......",
    "......aaaa..aa......",
    ".........aaawwww....",
    ".......wwwwwwwwwww.b",
    "........wpwwwbwwwww.",
    "..........wwwwwwww..",
    "...........wwwww....",
    "...........www......",
    "...........www......",
    "w.........swww......",
    "ww.......sswww......",
    ".wssssssssswww......",
    "..swwswwswwww.......",
    "..wwwwwwwwwww.......",
    "..wwwwwwwwww........",
    "..wwsssssww.........",
    "..ww.s...wws........",
    ".ww..s...ww.s.......",
    ".w..s....w..s.......",
    "w...s....w...s......",
    "w....s...w...s......",
    "b....b...b...b......"};
    for(int j=0;j<25;j++)for(int i=0;art[j][i];i++){
        char ch=art[j][i];if(ch=='.')continue;
        unsigned c=ch=='a'?0xf6ab34:ch=='s'?0xe7ac62:ch=='b'?0x2e1409:ch=='p'?0xff9981:0xffefc4;
        p.putPixel(x+int(roundf(facing*(i-9)*(.52f+.48f*side))),y-24+j,color(c,k));
    }
}
}
void MusicBoxScene::enter(SceneContext&){playing_=false;angle_=speed_=light_=time_=0;dust_=4;}
void MusicBoxScene::exit(SceneContext&){playing_=false;audio::winter.reset();}
void MusicBoxScene::onBtnAClick(SceneContext&){audio::winter.wind();playing_=true;}
void MusicBoxScene::update(SceneContext& ctx,uint32_t ms){
    float dt=(ms>100?100:ms)*.001f;
    playing_=audio::winter.mode()==audio::WinterAudio::Music;
    bool active=playing_&&!audio::winter.resting();
    speed_+=((active?audio::winter.speed():0.f)-speed_)*dt*2.5f;
    light_+=((active?audio::winter.speed():0.f)-light_)*dt*1.9f;
    angle_+=speed_*dt*tau/12.f;if(angle_>tau)angle_-=tau;
    time_+=dt*speed_;dust_+=dt;
    if(playing_ && ctx.shakeTriggered && dust_>.65f)dust_=0;
}
void MusicBoxScene::render(SceneContext& ctx){
    if(!ctx.canvas||!ctx.pixelTarget)return;
    auto& p=*ctx.pixelTarget;if(!p.configure(68,120,2))return;
    float pulse=audio::winter.pulse(),l=light_*(.87f+.13f*pulse);
    for(int y=0;y<120;y++)for(int x=0;x<68;x++){
        int dx=x-cx,dy=y-68;
        float f=1-(dx*dx+2*dy*dy)/1280.f;
        p.putPixel(x,y,f>0?color(0xff790c,f*f*(.055f+.30f*l)):0);
    }
    base(p,light_,angle_);
    float c=cosf(angle_),s=sinf(angle_);
    int tx=cx+int(11*c),ty=70-int(4*s),dx=cx-int(14*c),dy=71+int(5*s);
    // The deer looks inward. On the near arc it faces away from us.
    int face=c>=0?1:-1;
    if(s<0)ellipse(p,dx,dy,8,1,0x904317,.7f);
    if(s<0)farDeer(p,dx,dy,face,.55f+.29f*l,fabsf(c));
    fir(p,tx,ty,light_,angle_,pulse);
    if(s>=0)nearDeer(p,c,s,.72f+.28f*l);
    for(int j=0;j<2;j++){
        float t=time_*.25f+j*.5f+.14f;t-=floorf(t);
        float v=light_*sinf(t*3.14159f);if(v<.05f)continue;
        int x=12+10*j+int(2*sinf(t*tau)), y=37-int(t*23);
        auto gold=color(0xffc649,v);
        p.fillRect(x-1,y,3,2,gold);p.drawVLine(x+1,y-4,5,gold);
        p.drawHLine(x+1,y-4,3,gold);p.putPixel(x+3,y-3,gold);
    }
    if(dust_<3.f)for(int i=0;i<45;i++){
        float t=(dust_-.014f*(i%19))/(1.5f+.12f*(i%9));if(t<0||t>=1)continue;
        float a=i*2.4f;
        int x=cx+int(cosf(a)*(10+t*29)+3*sinf(a+t*7));
        int y=70-int(t*(71+i%32)-t*t*56)+int(3*sinf(a));
        float v=(1-t)*(.77f+.23f*cosf(17*t+i));
        if(i%7==0)cross(p,x,y,v);else p.putPixel(x,y,color(0xffcb61,v));
    }
    p.presentNearest(static_cast<uint16_t*>(ctx.canvas->getBuffer()),ctx.screenWidth,ctx.screenHeight);
}
}


