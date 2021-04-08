
#ifndef LST_Mixer_hpp
#define LST_Mixer_hpp

#include "Source.hpp"

namespace lst
{

class Mixer :  public Source
{

public:

	explicit Mixer(double masterGain);
    void AddSource(Source & source, double gain);
    
    //Source
    void Render(long long time, size_t uniqueTaskID) override;
	std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source
    
private:
    
	void AddToBuffer(std::vector<double> const & v, double gain);
    void ZeroBuffer();
    
    double masterGain, sampleRate;
    std::vector<Source *> soundSources;
    std::vector<double> gains;
    std::vector<double> buffer;
};

} // namespace lst

#endif
