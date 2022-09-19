
#ifndef LST_VariableLookupOscillator_hpp
#define LST_VariableLookupOscillator_hpp

#include "../LookupTable.hpp"
#include "../../Source.hpp"

namespace lst
{

class VariableLookupOscillator : public Source
{
public:
    
    VariableLookupOscillator (Source & gain, Source & freq, LookupTable & table);

    //Source
    void Render (long long time, size_t samplesRequested) override;
	std::vector<double> out() const override;
    void PrepareToPlay (double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source

private:

    void incrementPhaseASample (double frequency);

    double sampleRate {0};
    double phase {0};
    Source & gain;
    Source & frequency;

    LookupTable & table;
    std::vector<double> buffer;
};

} // namespace lst

#endif
