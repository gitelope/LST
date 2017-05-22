
#ifndef LST_VariableMixer_h
#define LST_VariableMixer_h

#include "Source.hpp"
#include <vector>
#include <memory>
#include "Constant.h"

class VariableMixer :  public Source{
public:
    
    VariableMixer();
    //explicit VariableMixer(Source * masterGain);

    void SetMasterGain(Source * gain);
    void AddSource(Source * source, Source * gain);
    void SetChannelGain(size_t channel, Source * gain);
    
    //Source
    void Render(long long time) override;
	std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    //end Source

private:
    
    void AddToBuffer(std::vector<double> const & v, std::vector<double> const & channelGain, std::vector<double> const & masterGain);
    void ZeroBuffer();

    double sampleRate;

    Source * masterGain;
    std::vector<Source *> soundSources;
    std::vector<Source *> gains;
    Constant unityMasterGain = Constant(1.);

    std::vector<double> buffer;
};

#endif
