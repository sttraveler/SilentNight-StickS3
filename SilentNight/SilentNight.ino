/*
 * Silent Night — A Christmas Music Box
 *
 * Made with curiosity, patience,
 * and a little Christmas magic.
 *
 * December 2026
 * sttraveler & ChatGPT
 *
 * Merry Christmas, wherever you are.
 */

#include <M5Unified.h>
#include "src/scene/MusicBoxScene.h"
#include "src/audio/WinterAudio.h"

static M5Canvas screen(&M5.Display);
static render::PixelRenderTarget pixels;
static scene::MusicBoxScene box;
static scene::SceneContext ctx{&screen, &pixels, 135, 240, false};
static bool imuReady=false, haveSample=false;
static uint32_t lastPoll=0, lastShake=0, lastFrame=0;
static float gx=0,gy=0,gz=0;

void setup(){
    auto cfg=M5.config();
    cfg.internal_spk=true;
    cfg.internal_mic=false;
    M5.begin(cfg);
    M5.Display.setRotation(0);
    M5.Display.setBrightness(80);
    M5.BtnA.setHoldThresh(300);
    screen.setColorDepth(16);
    screen.setPsram(false);
    if(!screen.createSprite(135,240)){
        screen.setPsram(true);
        if(!screen.createSprite(135,240))return;
    }
    imuReady=M5.Imu.isEnabled() || M5.Imu.begin();
    box.enter(ctx);
    lastFrame=micros();
}

static void shake(uint32_t now){
    if(!imuReady || now-lastPoll<20)return;
    lastPoll=now;
    float x,y,z;
    if(!M5.Imu.getAccelData(&x,&y,&z))return;
    if(!haveSample){gx=x;gy=y;gz=z;haveSample=true;return;}
    float dx=x-gx,dy=y-gy,dz=z-gz;
    if(dx*dx+dy*dy+dz*dz>0.64f*0.64f && now-lastShake>=550){
        ctx.shakeTriggered=true;
        lastShake=now;
    }
    gx+=0.48f*dx; gy+=0.48f*dy; gz+=0.48f*dz;
}

void loop(){
    M5.update();
    if(M5.BtnA.wasClicked())box.onBtnAClick(ctx);
    audio::winter.service();
    shake(millis());
    uint32_t now=micros(),dt=now-lastFrame;
    if(dt<33333 || !screen.getBuffer())return;
    lastFrame=now;
    box.update(ctx,dt/1000);
    ctx.shakeTriggered=false;
    box.render(ctx);
    screen.pushSprite(0,0);
}
