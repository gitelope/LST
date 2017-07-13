
#ifndef LOSCIL_H
#define LOSCIL_H

#include <vector>
#include <memory>
#include "LookupTableNew.hpp"
#include "Source.hpp"

class LookupOscillator : public Source {

public:

	LookupOscillator(double gain, double frequency,
           LookupTableNew * table);

    void SetGain(double gain);
    void SetFrequency(double frequency);
    double gain() const;
    double frequency() const;
    std::size_t tableSize(){return table->size();}

    //Source
    void Render(long long time) override;
	std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    //end Source

private:

    void incrementPhaseASample();
    void ResetHistory();
    void SetSampleRate(double sampleRate);

	double frameRate, frequency_, phase, gain_;
    LookupTableNew * table;
    std::vector<double> buffer;
};

#endif
