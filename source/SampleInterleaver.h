#ifndef SAMPLEINTERLEAVER_H
#define SAMPLEINTERLEAVER_H

#include <vector>
#include <memory>
#include "Source.h"

/// Takes multiple Sources and interlaces their output on a per sample basis.

/// For use with class Audio, which wraps PortAudio. Multichannel audio needs to be interlaced before passing on to the callback.

using SharedSampleInterleaver = std::shared_ptr<class SampleInterleaver>;

class SampleInterleaver : public Source{

public:
    
    SampleInterleaver();
	SampleInterleaver(double gain, std::size_t framesPerBuffer);

    void AddInput(SharedSource input);
    long channels() const;
    
    //Source
    std::vector<double> const & out() override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //end Source
	
private:

    void AddChannelToOutputBuffer(int channel, std::vector<double> const & inputBuffer);
    
	std::vector<SharedSource> soundSources;
    double gain, sampleRate;
	std::vector<double> buffer;
    bool alreadyVisited, prepared;
    std::size_t framesPerBuffer;
};

#endif
