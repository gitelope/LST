
#ifndef __LST__Gain__
#define __LST__Gain__

#include "Source.hpp"
#include <vector>
#include <memory>

using SharedGain = std::shared_ptr<class Gain>;

class Gain : public Source
{
public:
    
    Gain(double gain);
    Gain(double gain, SharedSource & input);
    
    //Source interface
    void Render(long long time) override;
	std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<SharedSource> children() override;
    //end Source
    
    void SetGain(double gain);
    void SetInput(SharedSource & inputSignal);

private:
    
    SharedSource input;
    double gain;
    std::vector<double> buffer;
};

#endif /* defined(__LST__Gain__) */
