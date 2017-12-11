
#ifndef LST_VariableDelayTap_hpp
#define LST_VariableDelayTap_hpp

#include "MultiTapDelay.hpp"

/// Returns audio from a MultiTapDelay according to its delay time.

class VariableDelayTap : public lst::Source {
    
public:

    VariableDelayTap(MultiTapDelay & multitap,
             Source & tapTime);
    
    double tapTimeInSamples() const;
    
    //Source
    void Render(long long time) override;
    std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;

private:

    MultiTapDelay & multiTapDelay;
    std::vector<double> buffer;
    Source & tapTime; //input signal used for variable tap length
    double sampleRate;
};

#endif
