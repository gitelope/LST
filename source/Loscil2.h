
#ifndef LOSCIL2_H
#define LOSCIL2_H

#include "LookupTable.h"
#include "Source.h"
#include <vector>
#include <memory>

class Loscil2 : public Source{
	
public:
	
    Loscil2(double vol,
            std::shared_ptr<Source> & freq,
            double frameRate, std::size_t framesPerBuffer,
            std::shared_ptr<LookupTable> & table);
    
    char * getMessage(); //what's this?
    
    //Source
    std::vector<double> const & out();
    void ResetVisitedStatus();
	
private:
    
    void LookupBuffer(std::vector<double> const & freq);
	void incrementPhaseASample();
	void incrementPhase(double increment);
    
    double gain;
    std::shared_ptr<Source> freqSource;
	double frameRate;
	double frequency;
    double phase = 0;
    double phaseIncrement;
	
    std::shared_ptr<LookupTable> table;
    std::vector<double> buffer;
    bool alreadyVisited = false;
};

#endif
