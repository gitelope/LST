
#ifndef LST_VariableMixer_hpp
#define LST_VariableMixer_hpp

#include "Constant.hpp"

namespace lst
{

class VariableMixer : public Source
{
public:
    
    VariableMixer(Source & masterGain);
    void AddSource(Source & source, Source & gain);
    
    //Source
    void Render (long long time, size_t samplesRequested) override;
	std::vector<double> out() const override;
    void PrepareToPlay (double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source

private:
    
    void AddToBuffer (std::vector<double> const & v,
                      std::vector<double> const & channelGain,
                      std::vector<double> const & masterGain,
                      size_t samplesRequested);

    void ZeroBuffer();

    double sampleRate;

    Source & masterGain;
    std::vector<Source *> soundSources;
    std::vector<Source *> gains;

    std::vector<double> buffer;
};

} // namespace lst

#endif
