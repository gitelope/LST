
#ifndef LST_Chorus_hpp
#define LST_Chorus_hpp

#include "../Source.hpp"
#include "../sampling/LookupTable.hpp"
#include "MultiTapDelay.hpp"
#include "ChorusTap.hpp"
#include "../math/Mixer.hpp"

#include <list>

namespace lst
{

class Chorus : public Source
{
    
public:

    Chorus(Source & input, double dryGain, size_t tableSize, InterpolationStrategy);

    // Source interface
    void Render (long long time, size_t samplesRequested) override;
	std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source

    void CreateNewTap(double gain,
                      double baseDelay/*seconds*/,
                      double chorusDepth/*seconds*/,
                      double modulationFrequency/*Hz*/);

    void CreateNewTapWithWaveform(double gain,
                      double baseDelay/*seconds*/,
                      double chorusDepth/*seconds*/,
                      double modulationFrequency/*Hz*/,
                      LookupTable & waveform);

    void ResetHistory();

    std::string serialized() const;

private:
    
    void ReserveMaximumDelayInSeconds(double seconds);

    Mixer mixer;
    std::list<ChorusTap> chorusTaps; // List will not shift elements, invalidating pointers or references to them as vector will.
    MultiTapDelay multiTapDelay;
    LookupTable sineTable;
    std::vector<Source *> children_ {&mixer};

    std::vector<double> outputBuffer;
};

} // namespace lst

#endif
