#ifndef SAMPLEINTERLEAVER_H
#define SAMPLEINTERLEAVER_H

#include <vector>
#include <memory>
#include "SoundSource.h"

/// Takes multiple SoundSources and interlaces their output on a per sample basis.

/// For use with class Audio, which wraps PortAudio. Multichannel audio needs to be interlaced before passing on to the callback.

class SampleInterleaver : public SoundSource{

public:
    
    SampleInterleaver();
	SampleInterleaver(double gain, int channels, int framesPerBuffer);

	int sizeOfBufferVector() const;
    
    std::vector<double> const & fillBuffer(int frames);
    
	void AddChannelToOutputBuffer(int channel, std::vector<double> const & inputBuffer);
    
	bool SetInput(int channel, std::shared_ptr<SoundSource> & input);
    void ResetVisitedStatus();
	
private:
	
	std::vector<std::shared_ptr<SoundSource>> mSoundSources;
	int mChannels;
	double mGain;
	std::vector<double> mBuffer;
	bool mVisited;
    
	long channels() const;
};

#endif
