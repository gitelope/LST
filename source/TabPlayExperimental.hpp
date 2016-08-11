
#ifndef TabPlayExperimental_hpp
#define TabPlayExperimental_hpp

#include <vector>
#include <memory>
#include <thread>
#include "SampleTable.h"
#include "Source.h"

// takes a start and stop time.
// when not running, phase does not advance
// and silence is output.

using SharedTabPlayExperimental = std::shared_ptr<class TabPlayExperimental>;

class TabPlayExperimental: public Source{
    
public:
    
    TabPlayExperimental(SharedSampleTable & table, bool repeat,
                        double startTimeInSeconds, double endTimeInSeconds);
    ~TabPlayExperimental();
    void ResetHistory();
    //void SetPhase(double phase); // 0 to 1
    
    //Source
    std::vector<double> out(unsigned long long int time) override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //end Source
    
private:

    SharedSampleTable wavetable;
    std::size_t sampleIndex;
    std::vector<double> buffer;
    bool repeat, alreadyVisited;
    
    std::mutex outMutex;
    
    // Outside of these times,
    // do not advance phase nor return anything but 0.
    double startTimeInSeconds, endTimeInSeconds;
    double sampleRate;
};

#endif
