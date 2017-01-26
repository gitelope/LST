#ifndef SAMPLEINTERLEAVER_H
#define SAMPLEINTERLEAVER_H

#include <vector>
#include <memory>
#include "Source.h"

/// Takes multiple Sources and interleaves their output.

/// For use with class Audio, which wraps PortAudio. Multichannel audio needs to be interlaced before passing on to the callback.

using SharedSampleInterleaver = std::shared_ptr<class SampleInterleaver>;

class SampleInterleaver : public Source {

public:

	SampleInterleaver(double gain);

    void AddInput(SharedSource input);
    long channels() const;
    
    //Source
    std::vector<double> out(long long time) override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //end Source
	
private:

    void AddChannelToOutputBuffer(int channel, std::vector<double> const & inputBuffer);
    
	std::vector<SharedSource> soundSources;
    double gain, sampleRate;
	std::vector<double> buffer;
    long long currentTimeInSamples;
    bool prepared;
    std::size_t framesPerBuffer;
};

#endif
