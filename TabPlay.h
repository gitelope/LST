
#ifndef TABPLAY_H
#define TABPLAY_H

#include <vector>
#include "SampleTable.h"
#include "SoundSource.h"

class TabPlay: public SoundSource{
public:
	
    TabPlay(int framesPerBuffer, SampleTable * table, bool repeat);
    
    //SoundSource
    std::vector<double> const & fillBuffer(int frames);
    void ResetVisitedStatus();
	
    
private:
	SampleTable * wavetable;
	int currentSample;
    std::vector<double> mBuffer;
    bool mRepeat;
    bool mVisited;
};

#endif
