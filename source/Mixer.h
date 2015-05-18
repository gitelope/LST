#ifndef MIXER_H
#define MIXER_H

#include "Source.h"
#include <vector>
#include <memory>

class Mixer :  public Source{
public:
    
	Mixer(std::size_t framesPerBuffer);
    void AddSource(SharedSource & source, double gain=1.);
    void SetGain(std::size_t channel, double gain);
    
    //Source
	std::vector<double> const & out() override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //end Source
    
private:
    
	void AddToBuffer(std::vector<double> const & v, double gain);
    void ZeroBuffer();
    
    std::vector<SharedSource> soundSources;
    std::vector<double> mGains;
    std::vector<double> buffer;
    bool alreadyVisited;
};

#endif