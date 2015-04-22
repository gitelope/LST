
#ifndef TABPLAY_H
#define TABPLAY_H

#include <vector>
#include <memory>
#include "SampleTable.h"
#include "Source.h"
#include "BufferSizeObserver.h"

class TabPlay: public Source, public BufferSizeObserver{
    
public:
	TabPlay(std::size_t framesPerBuffer,
            std::shared_ptr<SampleTable> & table, bool repeat);
    
    void Reset();
    void MovePlayHeadBackSamples(long samples); //this could use a more descriptive name
	
    //Source
    std::vector<double> const & out() override;
    void ResetVisitedStatus() override;
    //end Source
    
    //BufferSizeObserver
    void SetFramesPerBuffer(std::size_t);
    //end BufferSizeObserver
    
private:
    std::shared_ptr<SampleTable> wavetable;
    std::size_t mSampleIndex;
    std::vector<double> buffer;
    bool mRepeat;
    bool alreadyVisited;
};

#endif