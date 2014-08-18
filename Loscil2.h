
#ifndef LOSCIL2_H
#define LOSCIL2_H

#include "LookupTable.h"
#include "SoundSource.h"
#include <vector>

class Loscil2 : public SoundSource{
	
public:
	
    Loscil2(double vol, SoundSource & freq, double frameRate, int framesPerBuffer, LookupTable & table);
	//what's this?
    char* getMessage();  //get message
    
    //SoundSource
    std::vector<double> const & fillBuffer(int frames);
    void ResetVisitedStatus();
	
	
private:
    
    void LookupBuffer(std::vector<double> freq);
	void incrementPhaseASample();
	void incrementPhase(double increment);
    
	double mFrameRate;
	double frequency;
	double phase, phaseIncrement;
	double volume;
	char message[20]; //Do I need this?
	LookupTable * mTable;
	SoundSource* mFreqSource;
    std::vector<double> mBuffer;
    bool mVisited;
};

#endif
