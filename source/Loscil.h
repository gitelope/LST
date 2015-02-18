
#ifndef LOSCIL_H
#define LOSCIL_H

#include <vector>
#include <memory>
#include "LookupTable.h"
#include "SoundSource.h"


class Loscil : public SoundSource{
	
public:
    
	Loscil(double volume, double frequency,
           double frameRate, std::size_t framesPerBuffer,
           std::shared_ptr<LookupTable> & table);
    
    void SetFrequency(double frequency);
    
    //SoundSource
	std::vector<double> const & out();
    void ResetVisitedStatus();
    
private:
    
    void incrementPhaseASample();
	void incrementPhase(double increment);
    
	double mFrameRate;
	double mFrequency;
	double mPhase, mPhaseIncrement;
	double mVolume;
    std::shared_ptr<LookupTable> mTable;
    std::vector<double> buffer;
    bool alreadyVisited;
};

#endif
