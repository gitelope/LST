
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
          double sampleRate, std::shared_ptr<Source> & inputSignal);
    void WriteSamples(std::vector<double> const & newSamples);

    //Source
	std::vector<double> const & out();
    void ResetVisitedStatus();
    //end Source
    
private:
    
    std::size_t writeLocation; //location of write head in samples
	double readLocation; //location of read head in seconds
    WritableTable table;
    std::vector<double> buffer;
    std::shared_ptr<Source> soundSource;
    bool alreadyVisited;
};

#endif
