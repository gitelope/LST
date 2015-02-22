#ifndef SAMPLEINTERLEAVER_H
#define SAMPLEINTERLEAVER_H

#include <vector>
#include <memory>
#include "Source.h"

/// Takes multiple Sources and interlaces their output on a per sample basis.

/// For use with class Audio, which wraps PortAudio. Multichannel audio needs to be interlaced before passing on to the callback.

class SampleInterleaver : public Source{

public:
    
    SampleInterleaver();
	SampleInterleaver(double gain, std::size_t framesPerBuffer);

    long channels() const;
    
    std::vector<double> const & out();
    
	void AddInput(std::shared_ptr<Source> input);
    void ResetVisitedStatus();
	
private:

    void AddChannelToOutputBuffer(int channel, std::vector<double> const & inputBuffer);
    
	std::vector<std::shared_ptr<Source>> soundSources;
	double mGain;
	std::vector<double> buffer;
	bool alreadyVisited;
    std::size_t mFramesPerBuffer;
};

#endif
