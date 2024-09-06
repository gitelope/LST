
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

    Chorus (Source & input, double dryGain, int tableSize, InterpolationStrategy);

    // Source interface
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double sampleRate, int framesPerBuffer) override;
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

    Buffer outputBuffer;
};

} // namespace lst

#endif
