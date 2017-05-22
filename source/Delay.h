
#ifndef DELAY_H
#define DELAY_H

#include "LookupTable.h"
#include "Source.hpp"
#include "WritableTable.h"
#include <vector>
#include <memory>

class Delay : public Source
{

public:
    
    Delay(double delayTime);
    Delay(double delayTime, Source * inputSignal);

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
    void SetSampleRate(double sampleRate);

    double delayTime, sampleRate;
    std::size_t writeLocation; //location of write head in samples
    WritableTable table;
    std::vector<double> buffer; //not inititialized in the ctor
    Source * soundSource;
};

#endif
