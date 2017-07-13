
#ifndef __LST__QuadChorus__
#define __LST__QuadChorus__

#include "Source.hpp"
#include "Mixer.h"
#include "Add.h"
#include "Constant.h"
#include "LookupOscillator.h"
#include "VariableDelayTap.h"
#include "MultiTapDelay.h"
#include <memory>
#include <list>
#include "ChorusTap.h"
#include "Chorus.h"

class QuadChorus : public Source {
    
public:

    explicit QuadChorus(size_t wavetableSize);

    //Source interface
    void Render(long long time) override;
    std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    //end Source

    void RegisterInput(Source * input);

    void Set(double gain, double baseDelay, double depth, double frequency, double mix);
    void SetGain(double gain);
    void SetBaseDelay(double baseDelay);
    void SetDepth(double depth);
    void SetRate(double frequency);
    void SetWetDryMix(double mix);

private:

    Chorus chorus;
    double delay, depth;
    std::list<LookupTableNew> waveforms; // to avoid potential invalidation of iterators
    const int numTaps = 4; //this is quad chorus

    std::vector<double> outputBuffer;
};

#endif
