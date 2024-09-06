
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
    int channels() const;

    //Source
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double sampleRate, int framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source

private:

    void AddChannelToOutputBuffer (int channel,
                                   Buffer const & inputBuffer,
                                   int samplesRequested);

    std::vector<Source *> soundSources;
    double gain;
    Buffer buffer;
};

} // namespace lst

#endif
