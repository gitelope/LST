
#ifndef Delay_h
#define Delay_h

#include "Source.hpp"
#include "LookupTable.hpp"
#include <vector>
#include <memory>

class Delay : public Source
{

public:

    //Delay(double delayTime);
    Delay(double delayTime, Source & inputSignal, InterpolationStrategy is);

    //Source
    void Render(long long time) override;
	std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    //end Source

    void SetDelayTime(double delayTime);
    void SetInput(Source * input);

private:

    void WriteSamples(std::vector<double> const & newSamples);
    void ResetHistory();

    double delayTime, sampleRate;
    std::size_t writeLocation; //location of write head in samples
    LookupTable table;
    std::vector<double> buffer; //not inititialized in the ctor
    Source * soundSource;
};

#endif
