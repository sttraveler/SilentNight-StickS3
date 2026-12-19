#pragma once
#include <M5Unified.h>
#include "../render/PixelRenderTarget.h"
namespace scene {
struct SceneContext { M5Canvas* canvas; render::PixelRenderTarget* pixelTarget; uint16_t screenWidth,screenHeight; bool shakeTriggered; };
class MusicBoxScene final {
public:
    const char* name() const {return "Silent Night";}
    void enter(SceneContext&);
    void exit(SceneContext&);
    void onOrientationChanged(SceneContext&,uint16_t,uint16_t) {}
    void update(SceneContext&,uint32_t);
    void render(SceneContext&);
    void onBtnAClick(SceneContext&);
    bool playing() const {return playing_;}
private:
    bool playing_=false;
    float angle_=0,light_=0,speed_=0, dust_=4, time_=0;
};
}
