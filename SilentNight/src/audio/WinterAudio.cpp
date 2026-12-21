#include "WinterAudio.h"
#include <math.h>
#include <string.h>
#ifndef __wasm__
#include <M5Unified.h>
constexpr uint8_t SYSTEM_VOLUME=200;
#endif
namespace audio {
WinterAudio winter;
namespace {
constexpr unsigned eighth=5600, endNote=144*eighth, repeatAt=endNote+48000;
// Original arrangement of the traditional Gruber melody. Each row is 12 eighth notes.
struct Note {uint8_t key, duration;};
constexpr Note melody[]={
 {79,3},{81,1},{79,2},{76,6},
 {79,3},{81,1},{79,2},{76,6},
 {86,4},{86,2},{83,6},
 {84,4},{84,2},{79,6},
 {81,4},{81,2},{84,3},{83,1},{81,2},
 {79,3},{81,1},{79,2},{76,6},
 {81,4},{81,2},{84,3},{83,1},{81,2},
 {79,3},{81,1},{79,2},{76,6},
 {86,4},{86,2},{89,3},{86,1},{83,2},
 {84,6},{88,6},
 {84,2},{79,2},{76,2},{79,3},{77,1},{74,2},
 {72,12}
};
constexpr uint8_t chords[][4]={{60,67,76,67},{55,62,71,65},{53,60,69,65},{57,64,72,64}};
constexpr uint8_t harmony[]={0,0,0,0,1,1,0,0,2,2,0,0,2,2,0,0,1,1,0,0,0,1,0,0};
int16_t pcm(float v){return int16_t((v>0.97f?0.97f:v<-.97f?-.97f:v)*32767);}
}
float WinterAudio::noise(){
    noise_^=noise_<<13;noise_^=noise_>>17;noise_^=noise_<<5;
    return float(noise_>>16)/32768.f-1.f;
}
void WinterAudio::bell(int midi,float vol){
    float f=440.f*powf(2.f,(midi-69)/12.f);
    // Lightly inharmonic steel tines. Recurrence keeps trig out of the sample loop.
    const float ratios[]={1,2.008f,3.986f,5.43f};
    const float weights[]={1,.29f,.115f,.055f};
    const float decay[]={.999865f,.99960f,.99918f,.9983f};
    for(int j=0;j<4;j++){
        float a=6.2831853f*f*ratios[j]/16000.f;
        if(a>3.04f)continue;
        auto& v=tones_[slot_++%28];
        v={0,-sinf(a),2*cosf(a),decay[j],vol*weights[j]};
    }
    click_+=vol*.10f;
}
void WinterAudio::score(unsigned beat){
    unsigned start=0;
    for(auto n:melody){
        if(beat==start){bell(n.key,n.duration>=4?.32f:.275f);pulse_=1;break;}
        start+=n.duration;
    }
    if(beat<6){
        // C4 E4 G4 arpeggio under the first phrase.
        if(beat==0)bell(60,.132f);
        if(beat==1)bell(64,.107f);
        if(beat==2)bell(67,.108f);
        return;
    }
    unsigned step=beat%6;
    if(beat<139 && (step==0||step==2||step==3||step==5)){
        int i=step==0?0:step==2?1:step==3?2:3;
        bell(chords[harmony[beat/6]][i],i==0?.12f:i==2?.073f:.055f);
    }
}
void WinterAudio::wind(){
    if(!energy_){
        speed_=1;
        startup_=5600; // leave space for the first ratchet ticks
    }
    energy_+=18ULL*16000;
    ++pendingTurns_;
    mode_=Music;
}
void WinterAudio::reset(){
    energy_=pendingTurns_=0;windSample_=startup_=0;lastBeat_=999;
    speed_=1;fraction_=ratchet_=metal_=metalOld_=0;
    mode_=Quiet;position_=slot_=echoPos_=0;pulse_=click_=0;
    memset(tones_,0,sizeof tones_);memset(echo_,0,sizeof echo_);
    service();
}
void WinterAudio::samples(int16_t* dst,unsigned count){
    for(unsigned i=0;i<count;i++){
        float out=0;
        if(mode_==Music){
            // A steel comb keeps its tuning as the cylinder slows down.
            // Smoothstep eases the last eight seconds. Rewinding restores speed gently.
            const float rem=energy_>=128000?1.f:float((uint32_t)energy_)/128000.f;
            float target=rem*rem*(3.f-2.f*rem);
            speed_+=(target-speed_)*(target>speed_?.00014f:.002f);
            if(startup_) --startup_;
            else {
                unsigned beat=position_/eighth;
                if(beat!=lastBeat_ && position_<endNote)score(beat);
                lastBeat_=beat;
                fraction_+=speed_;
                if(fraction_>=1.f){
                    fraction_-=1.f;
                    if(++position_==repeatAt)position_=0;
                }
            }
            float sum=click_*noise();click_*=.965f;pulse_*=.99966f;
            for(auto& v:tones_)if(v.gain>.00006f){
                float next=v.coeff*v.y-v.old;
                v.old=v.y;v.y=next;sum+=next*v.gain;v.gain*=v.decay;
            }
            float reflected=echo_[echoPos_]/32768.f;
            out=sum+reflected*.17f;
            echo_[echoPos_]=pcm(sum+reflected*.25f);
            if(++echoPos_==2369)echoPos_=0;
            if(pendingTurns_){
                // Twelve teeth and a final latch, one 480 ms revolution per press.
                if(windSample_%640==0)ratchet_=windSample_==7040?.24f:.123f+.036f*noise();
                if(++windSample_==7680){windSample_=0;--pendingTurns_;}
            }
            float impulse=ratchet_*noise();
            ratchet_*=.974f;
            float ring=1.51f*metal_-.917f*metalOld_+impulse;
            metalOld_=metal_;metal_=ring;
            out+=impulse*.8f+ring*.35f;
            if(energy_<64000)out*=float((uint32_t)energy_)/64000.f;
            if(--energy_==0){
                mode_=Quiet; pulse_=0;click_=0;
                memset(tones_,0,sizeof tones_);memset(echo_,0,sizeof echo_);
            }
        }
        dst[i]=pcm(out);
    }
}
void WinterAudio::service(){
#ifndef __wasm__
    static int16_t buffers[3][960];
    static unsigned index=0;
    static bool running=false;
    if(mode_==Quiet){
        if(running){M5.Speaker.stop(1);M5.Speaker.end();running=false;}
        return;
    }
    if(!running){
        if(!M5.Speaker.begin())return;
        M5.Speaker.setVolume(SYSTEM_VOLUME);running=true;
    }
    if(M5.Speaker.isPlaying(1)<2){
        samples(buffers[index],960);
        if(M5.Speaker.playRaw(buffers[index],960,16000,false,1,1,false))index=(index+1)%3;
    }
#endif
}
}
