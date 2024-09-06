
#ifndef LST_Mixer_hpp
#define LST_Mixer_hpp

#include "../Source.hpp"

namespace lst
{

class Mixer :  public Source
{

public:

    explicit Mixer (double masterGain);
    void AddSource (Source & source, double gain);

    //Source
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double sampleRate, int framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source

private:

    void AddToBuffer (Buffer const & v, double gain, int samplesRequested);
    void ZeroBuffer();

    double masterGain;
    std::vector<Source *> soundSources;
    std::vector<double> gains;
    Buffer output;
};

} // namespace lst

#endif
