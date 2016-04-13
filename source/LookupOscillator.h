
#ifndef LOSCIL_H
#define LOSCIL_H

#include <vector>
#include <memory>
#include "LookupTable.h"
#include "Source.h"

using SharedLookupOscillator = std::shared_ptr<class LookupOscillator>;

class LookupOscillator : public Source{
	
public:
    
	LookupOscillator(double gain, double frequency,
           SharedLookupTable & table);
    
    void SetGain(double gain);
    void SetFrequency(double frequency);
    double gain();
    double frequency();
    std::size_t tableSize(){return table->size();}
    
    //Source
	std::vector<double> const & out( unsigned long long int time ) override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //end Source
    
private:
    
    void incrementPhaseASample();
	void incrementPhase(double increment);
    void ResetHistory();
    void SetSampleRate(double sampleRate);
    
	double frameRate, frequency_, phase, gain_;
    SharedLookupTable table;
    std::vector<double> buffer;
    bool alreadyVisited;
};

#endif
