
#ifndef DELAY_H
#define DELAY_H

#include "LookupTable.h"
#include "Source.h"
#include "WritableTable.h"
#include <vector>
#include <memory>

using SharedDelay = std::shared_ptr<class Delay>;

class Delay : public Source{
public:
    
    Delay(double delayTime);
    Delay(double delayTime, SharedSource & inputSignal);

    //Source
	std::vector<double> const & out() override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //end Source
    
    void SetDelayTime(double delayTime);
    void SetInput(SharedSource & input);
private:
    
    void WriteSamples(std::vector<double> const & newSamples);
    void ResetHistory();
    void SetSampleRate(double sampleRate);
    
    double delayTime, sampleRate;
    std::size_t writeLocation; //location of write head in samples
	//double readLocation; //location of read head in seconds
    WritableTable table;
    std::vector<double> buffer; //not inititialized in the ctor
    SharedSource soundSource;
    bool alreadyVisited;
    bool prepared;

};

#endif
