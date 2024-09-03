
#ifndef LST_LookupOscillator2_hpp
#define LST_LookupOscillator2_hpp

#include "../LookupTable.hpp"
#include "../../Source.hpp"

namespace lst
{

class LookupOscillator2 : public Source
{
public:

    LookupOscillator2 (double gain,
                       Source & frequency,
                       LookupTable & waveTable);

    //Source
    void Render (long long time, size_t samplesRequested) override;
    std::vector<double> out() const override;
    void PrepareToPlay (double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source

private:

    void incrementPhaseASample (double frequency);
    void incrementPhase (double increment);
    void SetSampleRate (double sampleRate);

    double gain;
    double sampleRate {0};
    double phase {0};
    Source & frequency;

    LookupTable & table;
    std::vector<double> buffer;
};

} // namespace lst

#endif
