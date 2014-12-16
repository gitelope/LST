#ifndef MIXER_H
#define MIXER_H

#include "SoundSource.h"
#include <vector>
#include <memory>

class Mixer :  public SoundSource{
public:
    
	Mixer(int framesPerBuffer);
    void AddSoundSource(std::shared_ptr<SoundSource> & source, double gain);
    
    //SoundSource
	std::vector<double> const & fillBuffer(size_t framesPerBuffer);
    void ResetVisitedStatus();
    
    
private:
    
	void AddToBuffer(std::vector<double> const & v, double gain);
    void ZeroBuffer();
    
    std::vector<std::shared_ptr<SoundSource>> mSoundSources;
    std::vector<double> mGains;
    std::vector<double> mBuffer;
    bool mVisited;
};

#endif