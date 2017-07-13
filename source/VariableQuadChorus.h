
#ifndef __LST__VariableQuadChorus__
#define __LST__VariableQuadChorus__

#include "Source.hpp"
#include "Mixer.h"
#include "Add.h"
#include "Constant.h"
#include "LookupOscillator.h"
#include "VariableDelayTap.h"
#include "MultiTapDelay.h"
#include <memory>
#include <vector>
#include "ChorusTap.h"
#include "VariableChorus.h"
#include "Multiply.h"
#include "Cosine.hpp"
#include "Sine.hpp"

class VariableQuadChorus : public Source {

public:
    explicit VariableQuadChorus(size_t wavetableSize);

    //Source interface
    void Render(long long time) override;
    std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    //end Source

    void SetInput(Source * input);

    void SetGain(Source * gain);
    void SetBaseDelay(Source * delay);
    void SetDepth(Source * depth);
    void SetRate(Source * frequency);
    void SetWetDryMix(Source * mix);
    void Set(Source * gain, Source * baseDelay, Source * depth, Source * frequency, Source * wetDryMix);

    //increases if necessary. doesn't shrink.
    void ReserveMaximumDelayInSeconds(double seconds);

private:
    VariableChorus chorus; // the only child of this class
    const int numTaps = 4; //this is quad chorus

    std::deque<LookupTableNew> lookupTables;
    Constant zero, one;

    Constant piOverTwo;
    Multiply normalizedMix;
    Cosine dryGain;

    Sine sine;
    Constant multiplier;
    Multiply wetGain;

    std::vector<double> outputBuffer;
};

#endif
