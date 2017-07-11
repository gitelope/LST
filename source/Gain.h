
#ifndef LST_Gain_h
#define LST_Gain_h

#include "Source.hpp"
#include <vector>
#include <memory>

class Gain : public Source
{
public:
    
    Gain(double gain);
    Gain(double gain, Source * input);
    
    //Source interface
    void Render(long long time) override;
	std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    //end Source
    
    void SetGain(double gain);
    void SetInput(Source * inputSignal);

private:
    
    Source * input;
    double gain;
    std::vector<double> buffer;
};

#endif
