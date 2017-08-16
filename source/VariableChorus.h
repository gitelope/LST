
#ifndef __LST__VariableChorus__
#define __LST__VariableChorus__

#include "Source.hpp"
#include "VariableMixer.h"
#include "Add.h"
#include "Constant.h"
#include "LookupOscillator.h"
#include "VariableDelayTap.h"
#include "MultiTapDelay.h"
#include <memory>
#include <deque>
#include "VariableChorusTap.h"
#include "LookupTable.hpp"
#include "LowpassFilter.h"

class VariableChorus : public Source {
public:
    VariableChorus(Source & input, Source & dryGain, Source & masterGain, size_t defaultWavetableSize, InterpolationStrategy);

    void SetAntiAliasing(bool status);

    // max depth and max rate needed to calculate max relative frequency
    // in order to set cutoff for (lowpass) anti-aliasing filter on the input.
    // max depth and max base delay are used to request max delay needed from
    // (multi-tap) delay.
    void CreateNewTap(Source & gain,
                      Source & baseDelay/*seconds*/,
                      Source & depth/*seconds*/,
                      Source & modulationRate/*Hz*/,
                      double maxBaseDelay,
                      double maxDepth,
                      double maxRate);
    
    void CreateNewTapWithWaveform(Source & gain,
                                  Source & baseDelay/*seconds*/,
                                  Source & depth/*seconds*/,
                                  Source & modulationRate/*Hz*/,
                                  LookupTable & waveform,
                                  double maxBaseDelay,
                                  double maxDepth,
                                  double maxRate);

    //Source interface
    void Render( long long time ) override;
    std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    //end Source

    // std::string serialized() const;
    
private:

    void ResetHistory();

    Source * input;
    LowpassFilter inputFilter;
    VariableMixer mixer;
    std::deque<VariableChorusTap> chorusTaps; // Won't invalidate iterators when adding new elements like vector. Provides random access, unlike list.
    MultiTapDelay multiTapDelay;
    LookupTable sineTable; // used as default wave table when not supplied by client.

    double maxDepthTimesRate;

    std::vector<double> outputBuffer;
};

#endif
