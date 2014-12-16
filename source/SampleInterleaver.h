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
	SampleInterleaver(double gain, int framesPerBuffer);

    long channels() const;
    
    std::vector<double> const & fillBuffer(size_t frames);
    
	void AddInput(std::shared_ptr<SoundSource> input);
    void ResetVisitedStatus();
	
private:

    void AddChannelToOutputBuffer(int channel, std::vector<double> const & inputBuffer);
    
	std::vector<std::shared_ptr<SoundSource>> mSoundSources;
	double mGain;
	std::vector<double> mBuffer;
	bool mVisited;
    
	
};

#endif
