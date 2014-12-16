
#ifndef TABPLAY_H
#define TABPLAY_H

#include <vector>
#include <memory>
#include "SampleTable.h"
#include "SoundSource.h"

class TabPlay: public SoundSource{
    
public:
	TabPlay(int framesPerBuffer,
            std::shared_ptr<SampleTable> & table, bool repeat);
    
    void Reset();
    void MovePlayHeadBackSamples(long samples); //this could use a more descriptive name
	
    std::vector<double> const & fillBuffer(size_t frames);
    void ResetVisitedStatus();
    
private:
    std::shared_ptr<SampleTable> wavetable;
	size_t mCurrentSample;
    std::vector<double> mBuffer;
    bool mRepeat;
    bool mVisited;
    int mFramesPerBuffer;
};

#endif