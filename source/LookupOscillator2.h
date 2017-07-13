
#ifndef LOSCIL2_H
#define LOSCIL2_H

#include "LookupTableNew.hpp"
#include "Source.hpp"
#include <vector>
#include <memory>

class LookupOscillator2 : public Source{
	
public:
	
    LookupOscillator2(double gain,
                      Source * frequency,
                      LookupTableNew * waveTable);
    
    //Source
    void Render(long long time) override;
	std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    //end Source
	
private:

    void LookupBuffer(std::vector<double> const & freq);
	void incrementPhaseASample(double frequency);
	void incrementPhase(double increment);
    void SetSampleRate(double sampleRate);
    void ResetHistory();

    double gain, frameRate, phase;
    Source * freqSource;

    LookupTableNew * table;
    std::vector<double> buffer;
};

#endif
