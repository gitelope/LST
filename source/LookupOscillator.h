
#ifndef LOSCIL_H
#define LOSCIL_H

#include <vector>
#include <memory>
#include "LookupTable.h"
#include "Source.h"

class LookupOscillator : public Source{
	
public:
    
	LookupOscillator(double gain, double frequency,
           std::shared_ptr<LookupTable> & table);
    
    void SetGain(double gain);
    void SetFrequency(double frequency);
    std::size_t tableSize(){return table->size();}
    
    //Source
	std::vector<double> const & out() override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //end Source
    
private:
    
    void incrementPhaseASample();
	void incrementPhase(double increment);
    void ResetHistory();
    void SetSampleRate(double sampleRate);
    
	double mFrameRate;
	double mFrequency;
    double mPhase; //, mPhaseIncrement;
	double gain;
    std::shared_ptr<LookupTable> table;
    std::vector<double> buffer;
    bool alreadyVisited, prepared;
};

#endif
