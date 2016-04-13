
#ifndef LOSCIL2_H
#define LOSCIL2_H

#include "LookupTable.h"
#include "Source.h"
#include <vector>
#include <memory>

using SharedLookupOscillator2 = std::shared_ptr<class LookupOscillator2>;

class LookupOscillator2 : public Source{
	
public:
	
    LookupOscillator2(double vol,
                      SharedSource & freq,
                      SharedLookupTable & table);
    
    //Source
    std::vector<double> const & out(unsigned long long int time) override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //end Source
	
private:
    
    void LookupBuffer(std::vector<double> const & freq);
	void incrementPhaseASample(double frequency);
	void incrementPhase(double increment);
    void SetSampleRate(double sampleRate);
    void ResetHistory();
    
    double gain, frameRate, phase;
    SharedSource freqSource;

    SharedLookupTable table;
    std::vector<double> buffer;
    bool alreadyVisited, prepared;
};

#endif
