#ifndef LST_Mixer_h
#define LST_Mixer_h

#include "Source.hpp"
#include <vector>
#include <memory>

class Mixer :  public Source
{
public:
    
    Mixer();
	explicit Mixer(double masterGain);
    void AddSource(Source * source, double gain);
    void SetMasterGain(double gain);
    void SetChannelGain(std::size_t channel, double gain);
    
    //Source
    void Render(long long time) override;
	std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    //end Source
    
private:
    
	void AddToBuffer(std::vector<double> const & v, double gain);
    void ZeroBuffer();
    
    double masterGain, sampleRate;
    std::vector<Source *> soundSources;
    std::vector<double> gains;
    std::vector<double> buffer;
};

#endif