
#ifndef LST_VariableLookupOscillator_hpp
#define LST_VariableLookupOscillator_hpp

#include "LookupTable.hpp"
#include "Source.hpp"

namespace lst
{

class VariableLookupOscillator : public Source
{
public:
    
    VariableLookupOscillator(Source & gain,
                      Source & freq,
                      LookupTable & table);
    
    //Source
    void Render(long long time, size_t uniqueTaskID) override;
	std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source
    
private:
    
    void LookupBuffer(std::vector<double> const & gain, std::vector<double> const & freq);
    void incrementPhaseASample(double frequency);
    void SetSampleRate(double sampleRate);
    void ResetHistory();

    double frameRate, phase;
    Source & gain;
    Source & frequency;
    
    LookupTable & table;
    std::vector<double> buffer;
};

} // namespace lst

#endif
