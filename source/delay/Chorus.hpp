
#ifndef LST_Chorus_hpp
#define LST_Chorus_hpp

#include "Source.hpp"
#include "LookupTable.hpp"
#include "MultiTapDelay.hpp"
#include "ChorusTap.hpp"
#include "Mixer.hpp"

#include <deque>

namespace lst
{

class Chorus : public Source
{
    
public:

    Chorus(double masterGain, Source & input, size_t tableSize, InterpolationStrategy);

    // Source interface
    void Render(long long time) override;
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
    std::deque<ChorusTap> chorusTaps; // Deque will not shift elements, invalidating pointers held externally as vector will. Offers random access, unlike list.
    MultiTapDelay multiTapDelay;
    LookupTable sineTable;

    std::vector<double> outputBuffer;
};

} // namespace lst

#endif
