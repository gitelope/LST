
#ifndef TABPLAY_H
#define TABPLAY_H

#include <vector>
#include <memory>
#include "SampleTable.h"
#include "Source.h"

using SharedTabPlay = std::shared_ptr<class TabPlay>;

class TabPlay: public Source {
    
public:
	TabPlay(SharedSampleTable & table, bool repeat);
    
    void ResetHistory();
    //void SetPhase(double phase); // 0 to 1
    
    //Source
    std::vector<double> out(long long time) override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //end Source
    
private:
    SharedSampleTable wavetable;
    std::size_t sampleIndex;
    std::vector<double> buffer;
    long long currentTimeInSamples;
    bool repeat;
};

#endif