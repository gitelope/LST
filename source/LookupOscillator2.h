
#ifndef LOSCIL2_H
#define LOSCIL2_H

#include "LookupTable.h"
#include "Source.h"
#include "BufferSizeObserver.h"
#include <vector>
#include <memory>

class LookupOscillator2 : public Source, public BufferSizeObserver{
	
public:
	
    LookupOscillator2(double vol,
            SharedSource & freq,
            double frameRate, std::size_t framesPerBuffer,
            std::shared_ptr<LookupTable> & table);
    
    char * getMessage(); //what's this?
    
    //Source
    std::vector<double> const & out() override;
    void ResetVisitedStatus() override;
    //end Source
    
    //BufferSizeObserver
    void SetFramesPerBuffer(std::size_t) override;
    //end BufferSizeObserver
	
private:
    
    void LookupBuffer(std::vector<double> const & freq);
	void incrementPhaseASample();
	void incrementPhase(double increment);
    
    double gain;
    SharedSource freqSource;
	double frameRate;
	double frequency;
    double phase = 0;
    double phaseIncrement;
	
    std::shared_ptr<LookupTable> table;
    std::vector<double> buffer;
    bool alreadyVisited = false;
};

#endif
