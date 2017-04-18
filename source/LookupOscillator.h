
#ifndef LOSCIL_H
#define LOSCIL_H

#include <vector>
#include <memory>
#include "LookupTable.h"
#include "Source.hpp"

using SharedLookupOscillator = std::shared_ptr<class LookupOscillator>;

class LookupOscillator : public Source {
	
public:
    
	LookupOscillator(double gain, double frequency,
           SharedLookupTable & table);
    
    void SetGain(double gain);
    void SetFrequency(double frequency);
    double gain();
    double frequency();
    std::size_t tableSize(){return table->size();}
    
    //Source
    void Render(long long time) override;
	std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //std::vector<Source &> children() override;
    //end Source
    
private:
    
    void incrementPhaseASample();
	void incrementPhase(double increment);
    void ResetHistory();
    void SetSampleRate(double sampleRate);
    
	double frameRate, frequency_, phase, gain_;
    SharedLookupTable table;
    std::vector<double> buffer;
};

#endif
