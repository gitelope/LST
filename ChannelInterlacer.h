#ifndef CHANNELINTERLACER_H
#define CHANNELINTERLACER_H

//#include <vector>
#include "SoundSource.h"

class ChannelInterlacer : public SoundSource{
public:
    
	ChannelInterlacer(double gain, int framesPerBuffer);
    //delete.  just for debugging:
	int sizeOfBufferVector();
    void toArray(std::vector<double>* v, double* a);
	void AddInput(SoundSource * input);
  
    //SoundSource
    std::vector<double> const & fillBuffer(int frames);
    //implement ResetVisitedStatus() to make concrete class
    
private:
    
    long channels();
    void AddChannelToOutputBuffer(int channel, std::vector<double> const & inputBuffer);
	
    int mFramesPerBuffer;
	std::vector<SoundSource*> mSoundSources;
	double mGain;
	std::vector<double> bufferVector;
};

#endif
