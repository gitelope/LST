
#ifndef LST_SampleInterleaver_hpp
#define LST_SampleInterleaver_hpp

#include "../Source.hpp"

/// Takes multiple Sources and interleaves their output.

/// For use with class Audio, which wraps PortAudio. Multichannel audio needs to be interlaced before passing on to the callback.

namespace lst
{

class SampleInterleaver : public Source
{
public:

	SampleInterleaver (double gain);

    void AddInput (Source & input);
    long channels() const;
    
    //Source
    void Render (long long time, size_t samplesRequested) override;
	std::vector<double> out() const override;
    void PrepareToPlay (double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source
	
private:

    void AddChannelToOutputBuffer (int channel,
                                   std::vector<double> const & inputBuffer,
                                   size_t samplesRequested);

	std::vector<Source *> soundSources;
    double gain, sampleRate;
	std::vector<double> buffer;
    std::size_t framesPerBuffer;
};

} // namespace lst

#endif
