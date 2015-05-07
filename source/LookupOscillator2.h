
#ifndef LOSCIL2_H
#define LOSCIL2_H

#include "LookupTable.h"
#include "Source.h"
#include <vector>
#include <memory>

class LookupOscillator2 : public Source{
	
public:
	
    LookupOscillator2(double vol,
                      SharedSource & freq,
                      double frameRate,
                      std::size_t framesPerBuffer,
                      std::shared_ptr<LookupTable> & table);
    
    //Source
    std::vector<double> const & out() override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //end Source
	
private:
    
    void LookupBuffer(std::vector<double> const & freq);
	void incrementPhaseASample(double frequency);
	void incrementPhase(double increment);
    void SetSampleRate(double sampleRate);
    void ResetHistory();
    
    double gain;
    SharedSource freqSource;
	double frameRate;
    double phase;

    std::shared_ptr<LookupTable> table;
    std::vector<double> buffer;
    bool alreadyVisited;
};

#endif
