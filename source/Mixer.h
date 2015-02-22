#ifndef MIXER_H
#define MIXER_H

#include "Source.h"
#include <vector>
#include <memory>

class Mixer :  public Source{
public:
    
	Mixer(std::size_t framesPerBuffer);
    void AddSource(std::shared_ptr<Source> & source, double gain);
    
    //Source
	std::vector<double> const & out();
    void ResetVisitedStatus();
    
    
private:
    
	void AddToBuffer(std::vector<double> const & v, double gain);
    void ZeroBuffer();
    
    std::vector<std::shared_ptr<Source>> soundSources;
    std::vector<double> mGains;
    std::vector<double> buffer;
    bool alreadyVisited;
};

#endif