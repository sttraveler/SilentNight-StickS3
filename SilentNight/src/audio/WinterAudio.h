#pragma once
#include <stdint.h>
namespace audio {
// The board and the browser consume the same 16 kHz mono stream.
class WinterAudio {
public:
    enum Mode { Quiet, Music };
    void wind();
    uint64_t remaining() const { return energy_; }
    float speed() const { return energy_ ? speed_ : 0; }
    float keyPhase() const { return float(windSample_)/7680.f; }

    void reset();
    void service();
    void samples(int16_t* dst, unsigned count);
    Mode mode() const {return mode_;}
    float pulse() const {return pulse_;}
    bool resting() const {return position_>=144*5600;}
private:
    struct Voice { float y,old,coeff,decay,gain; };
    Voice tones_[28]{};
    unsigned slot_=0,position_=0,noise_=23487931,echoPos_=0;
    int16_t echo_[2369]{};
    float pulse_=0, click_=0;
    // Store actual running time independently of the musical clock.
    uint64_t energy_=0, pendingTurns_=0;
    unsigned windSample_=0, lastBeat_=999, startup_=0;
    float speed_=1, fraction_=0, ratchet_=0, metal_=0, metalOld_=0;
    Mode mode_=Quiet;
    float noise();
    void bell(int midi,float volume);
    void score(unsigned beat);
};
extern WinterAudio winter;
}
