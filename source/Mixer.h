#ifndef MIXER_H
#define MIXER_H

#include "Source.h"
#include <vector>
#include <memory>

using SharedMixer = std::shared_ptr<class Mixer>;

class Mixer :  public Source{
public:
    
    Mixer();
	explicit Mixer(double masterGain);
    void AddSource(SharedSource & source, double gain);
    void SetMasterGain(double gain);
    void SetChannelGain(std::size_t channel, double gain);
    
    //Source
	std::vector<double> const & out(unsigned long long int time) override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //end Source
    
private:
    
	void AddToBuffer(std::vector<double> const & v, double gain);
    void ZeroBuffer();
    
    double masterGain, sampleRate;
    std::vector<SharedSource> soundSources;
    std::vector<double> gains;
    std::vector<double> buffer;
    bool alreadyVisited, prepared;
};

#endif