
#ifndef DELAY_H
#define DELAY_H

#include "LookupTable.h"
#include "Source.h"
#include "WritableTable.h"
#include <vector>
#include <memory>

class Delay : public Source{
public:
    
    Delay(double delayTime, int maxDelayInSamples, std::size_t framesPerBuffer,
          double sampleRate, SharedSource & inputSignal);
    void WriteSamples(std::vector<double> const & newSamples);

    //Source
	std::vector<double> const & out() override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //end Source
    
private:
    
    double delayTime;
    double sampleRate;
    std::size_t writeLocation; //location of write head in samples
	double readLocation; //location of read head in seconds
    WritableTable table;
    std::vector<double> buffer;
    SharedSource soundSource;
    bool alreadyVisited;
    
    void ResetHistory();
    void SetSampleRate(double sampleRate);
};

#endif
