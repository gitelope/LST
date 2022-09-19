
#ifndef LST_VariableQuadChorus_hpp
#define LST_VariableQuadChorus_hpp

#include "../math/Constant.hpp"
#include "../math/Multiply.hpp"
#include "../math/Cosine.hpp"
#include "../math/Sine.hpp"
#include "VariableChorus.hpp"
#include <list>

namespace lst
{

class VariableQuadChorus : public Source
{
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
                       InterpolationStrategy wavetableInterpolation,
                       InterpolationStrategy inputHistoryInterpolation,
                       bool antiAliasing);

    // Source interface
    void Render (long long time, size_t samplesRequested) override;
    std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source

private:

    const int numTaps = 4; //this is quad chorus

    std::list<LookupTable> lookupTables;

    Constant piOverTwo;
    Multiply normalizedMix;
    Cosine dryGain;

    Sine sine;
    Constant multiplier;
    Multiply wetGain;
    
    VariableChorus chorus; // the only child of this class

    std::vector<double> outputBuffer;
};

}

#endif
