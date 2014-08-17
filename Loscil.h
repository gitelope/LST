
#ifndef LOSCIL_H
#define LOSCIL_H

#include "Table.h"
#include "SoundSource.h"
#include <vector>

class Loscil : public SoundSource{
	
public:
    
	Loscil(double volume, double frequency, double frameRate, int framesPerBuffer, Table * table);
    void SetFrequency(double frequency);
    
    //SoundSource
	std::vector<double> const & fillBuffer(int frames);
    void ResetVisitedStatus();
    
private:
    
    void incrementPhaseASample();
	void incrementPhase(double increment);
    
	double mFrameRate;
	double mFrequency;
	double mPhase, mPhaseIncrement;
	double mVolume;
	Table * mTable;
    std::vector<double> mBuffer;
    bool mVisited;
};

#endif
