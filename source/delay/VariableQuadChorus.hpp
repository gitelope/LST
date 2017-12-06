
#ifndef __LST__VariableQuadChorus__
#define __LST__VariableQuadChorus__

#include "Source.hpp"
#include "Mixer.hpp"
#include "Add.hpp"
#include "Constant.hpp"
#include "LookupOscillator.hpp"
#include "VariableDelayTap.hpp"
#include "MultiTapDelay.hpp"
#include <memory>
#include <vector>
#include "ChorusTap.hpp"
#include "VariableChorus.hpp"
#include "Multiply.hpp"
#include "Cosine.hpp"
#include "Sine.hpp"

class VariableQuadChorus : public Source {

public:

    VariableQuadChorus(Source & input,
                       Source & baseDelay,
                       Source & depth,
                       Source & frequency,
                       Source & wetDryMix,
                       Source & masterGain,
                       double maxBaseDelay,
                       double maxDepth,
                       double maxRate,
                       size_t wavetableSize,
                       InterpolationStrategy,
                       bool antiAliasing);

    //Source interface
    void Render(long long time) override;
    std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    //end Source

private:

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
