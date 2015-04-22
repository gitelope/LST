
#ifndef LOSCIL_H
#define LOSCIL_H

#include <vector>
#include <memory>
#include "LookupTable.h"
#include "Source.h"
#include "BufferSizeObserver.h"


class LookupOscillator : public Source, public BufferSizeObserver{
	
public:
    
	LookupOscillator(double volume, double frequency,
           double frameRate, std::size_t framesPerBuffer,
           std::shared_ptr<LookupTable> & table);
    
    void SetFrequency(double frequency);
    
    //Source
	std::vector<double> const & out() override;
    void ResetVisitedStatus() override;
    //end Source
    
    //BufferSizeObserver
    void SetFramesPerBuffer(std::size_t) override;
    //end BufferSizeObserver
    
private:
    
    void incrementPhaseASample();
	void incrementPhase(double increment);
    
	double mFrameRate;
	double mFrequency;
    double mPhase=0;
    double mPhaseIncrement;
	double gain;
    std::shared_ptr<LookupTable> table;
    std::vector<double> buffer;
    bool alreadyVisited;
};

#endif
