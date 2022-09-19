
#ifndef LST_VariableChorus_hpp
#define LST_VariableChorus_hpp

#include "../math/VariableMixer.hpp"
#include "VariableChorusTap.hpp"
#include "MultiTapDelay.hpp"
#include "../sampling/LookupTable.hpp"
#include "../filters/LowpassFilter.hpp"

#include <list>

namespace lst
{

class VariableChorus : public Source
{
public:

    VariableChorus (Source & input, Source & dryGain, Source & masterGain, size_t defaultWavetableSize, InterpolationStrategy defaultSineTableInterpolation, InterpolationStrategy inputHistoryInterpolation, bool antialiasing);

    // max depth and max rate needed to calculate max relative frequency
    // in order to set cutoff for (lowpass) anti-aliasing filter on the input.
    // max depth and max base delay are used to request max delay needed from
    // (multi-tap) delay.
    void CreateNewTap (Source & gain,
                      Source & baseDelay/*seconds*/,
                      Source & depth/*seconds*/,
                      Source & modulationRate/*Hz*/,
                      double maxBaseDelay,
                      double maxDepth,
                      double maxRate);
    
    void CreateNewTapWithWaveform (Source & gain,
                                  Source & baseDelay/*seconds*/,
                                  Source & depth/*seconds*/,
                                  Source & modulationRate/*Hz*/,
                                  LookupTable & waveform,
                                  double maxBaseDelay,
                                  double maxDepth,
                                  double maxRate);

    // Source interface
    void Render (long long time, size_t samplesRequested) override;
    std::vector<double> out() const override;
    void PrepareToPlay (double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source

    // std::string serialized() const;
    
private:

    void ResetHistory();

    LowpassFilter inputFilter;
    VariableMixer mixer;
    std::list<VariableChorusTap> chorusTaps; // Won't invalidate external iterators or references when adding new elements like vector.
    MultiTapDelay multiTapDelay;
    LookupTable sineTable; // used as default wave table when not supplied by client.

    double maxDepthTimesRate {0};

    std::vector<double> outputBuffer;
};

} // namespace lst
#endif
