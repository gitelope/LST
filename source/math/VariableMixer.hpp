
#ifndef LST_VariableMixer_hpp
#define LST_VariableMixer_hpp

#include "Constant.hpp"

namespace lst
{

class VariableMixer : public Source
{
public:

    VariableMixer (Source & masterGain);
    void AddSource (Source & source, Source & gain);

    //Source
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double sampleRate, int framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source

private:

    void AddToBuffer (Buffer const & v,
                      Buffer const & channelGain,
                      Buffer const & masterGain,
                      int samplesRequested);

    void ZeroBuffer();

    Source & masterGain;
    std::vector<Source *> soundSources;
    std::vector<Source *> gains;

    Buffer output;
};

} // namespace lst

#endif
