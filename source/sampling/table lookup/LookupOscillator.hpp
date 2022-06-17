
#ifndef LST_LookupOscillator_hpp
#define LST_LookupOscillator_hpp

#include "../LookupTable.hpp"
#include "../../Source.hpp"

namespace lst
{

class LookupOscillator : public Source
{
public:

	LookupOscillator(double gain, double frequency,
           LookupTable & table);

    double gain() const;
    double frequency() const;
    std::size_t tableSize(){return table.size();}

    //Source
    void Render (long long time, size_t samplesRequested) override;
	std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source

private:

    void incrementPhaseASample();
    void ResetHistory();
    void SetSampleRate(double sampleRate);

	double frameRate, frequency_, phase, gain_;
    LookupTable & table;
    std::vector<double> buffer;
};

} // namespace lst

#endif
