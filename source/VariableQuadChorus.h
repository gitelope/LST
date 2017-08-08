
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
    VariableQuadChorus(Source & input, Source & baseDelay, Source & depth, Source & frequency, Source & wetDryMix, Source & masterGain, size_t wavetableSize);

    //Source interface
    void Render(long long time) override;
    std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    //end Source

    /*
    void SetMasterGain(Source & masterGain);
    void SetBaseDelay(Source & delay);
    void SetDepth(Source & depth);
    void SetRate(Source & frequency);

    void Set(Source & masterGain, Source & baseDelay, Source & depth, Source & frequency, Source & wetDryMix);
     */

    //increases if necessary. doesn't shrink.
    void ReserveMaximumDelayInSeconds(double seconds);

private:

    void SetWetDryMix(Source & mix);

    const int numTaps = 4; //this is quad chorus

    std::deque<LookupTable> lookupTables;

    Constant piOverTwo;
    Multiply normalizedMix;
    Cosine dryGain;

    Sine sine;
    Constant multiplier;
    Multiply wetGain;
    
    VariableChorus chorus; // the only child of this class

    std::vector<double> outputBuffer;
};

#endif
