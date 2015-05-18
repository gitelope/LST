#ifndef MIXER_H
#define MIXER_H

#include "Source.h"
#include <vector>
#include <memory>

class Mixer :  public Source{
public:
    
	Mixer(std::size_t framesPerBuffer, double masterGain=1.);
    void AddSource(SharedSource & source, double gain=1.);
    void SetMasterGain(double gain);
    void SetChannelGain(std::size_t channel, double gain);
    
    //Source
	std::vector<double> const & out() override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //end Source
    
private:
    
	void AddToBuffer(std::vector<double> const & v, double gain);
    void ZeroBuffer();
    
    double masterGain;
    std::vector<SharedSource> soundSources;
    std::vector<double> mGains;
    std::vector<double> buffer;
    bool alreadyVisited;
};

#endif