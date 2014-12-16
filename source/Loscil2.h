
#ifndef LOSCIL2_H
#define LOSCIL2_H

#include "LookupTable.h"
#include "SoundSource.h"
#include <vector>
#include <memory>

class Loscil2 : public SoundSource{
	
public:
	
    Loscil2(double vol,
            std::shared_ptr<SoundSource> & freq,
            double frameRate, int framesPerBuffer,
            std::shared_ptr<LookupTable> & table);
    
    char * getMessage(); //what's this?
    
    //SoundSource
    std::vector<double> const & fillBuffer(size_t frames);
    void ResetVisitedStatus();
	
private:
    
    void LookupBuffer(std::vector<double> const & freq);
	void incrementPhaseASample();
	void incrementPhase(double increment);
    
	double mFrameRate;
	double frequency;
	double phase, phaseIncrement;
	double volume;
	char message[20]; //Do I need this?
    std::shared_ptr<LookupTable> mTable;
    std::shared_ptr<SoundSource> mFreqSource;
    std::vector<double> mBuffer;
    bool mVisited;
};

#endif
