
#ifndef TABPLAY_H
#define TABPLAY_H

#include <vector>
#include <memory>
#include "SampleTable.h"
#include "Source.h"

using SharedTabPlay = std::shared_ptr<class TabPlay>;

class TabPlay: public Source{
    
public:
	TabPlay(SharedSampleTable & table, bool repeat);
    
    void ResetHistory();
    void MovePlayHeadBackSamples(long samples); //this could use a more descriptive name
	
    //Source
    std::vector<double> const & out() override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //end Source
    
private:
    SharedSampleTable wavetable;
    std::size_t sampleIndex;
    std::vector<double> buffer;
    bool repeat, alreadyVisited;
};

#endif