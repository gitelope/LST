#ifndef MIXER_H
#define MIXER_H

#include <vector>
#include "SoundSource.h"

class Mixer :  public SoundSource{
public:
    
	Mixer(int framesPerBuffer);
    void AddSoundSource(SoundSource & source, double gain);
    
    //SoundSource
	std::vector<double> const & fillBuffer(int framesPerBuffer);
    void ResetVisitedStatus();
    
    
private:
    
	void AddToBuffer(std::vector<double> const & v, double gain);
    void ZeroBuffer();
    
    std::vector<SoundSource *> mSoundSources;
    std::vector<double> mGains;
    std::vector<double> mBuffer;
    bool mVisited;
};

#endif