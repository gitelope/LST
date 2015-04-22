#ifndef MIXER_H
#define MIXER_H

#include "Source.h"
#include <vector>
#include <memory>
#include "BufferSizeObserver.h"

class Mixer :  public Source, public BufferSizeObserver{
public:
    
	Mixer(std::size_t framesPerBuffer);
    void AddSource(SharedSource & source, double gain=1.);
    
    //Source
	std::vector<double> const & out() override;
    void ResetVisitedStatus() override;
    //end Source
    
    //BufferSizeObserver
    void SetFramesPerBuffer(std::size_t fpb) override;
    //end BufferSizeObserver
    
private:
    
	void AddToBuffer(std::vector<double> const & v, double gain);
    void ZeroBuffer();
    
    std::vector<SharedSource> soundSources;
    std::vector<double> mGains;
    std::vector<double> buffer;
    bool alreadyVisited;
};

#endif