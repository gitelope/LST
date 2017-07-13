
#ifndef __LST__Chorus__
#define __LST__Chorus__

#include "Source.hpp"
#include "Mixer.h"
#include "Constant.h"
#include "LookupOscillator.h"
#include "VariableDelayTap.h"
#include "MultiTapDelay.h"
#include <memory>
#include <deque>
#include "ChorusTap.h"
#include "LookupTableNew.hpp"

class Chorus : public Source
{
    
public:

    explicit Chorus(size_t tableSize);

    //Source interface
    void Render(long long time) override;
	std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    //end Source

    void SetMasterGain(double masterGain);
    void RegisterInput(Source * input);

    void CreateNewTap(double gain,
                      double baseDelay/*seconds*/,
                      double chorusDepth/*seconds*/,
                      double modulationFrequency/*Hz*/);

    void CreateNewTapWithWaveform(double gain,
                      double baseDelay/*seconds*/,
                      double chorusDepth/*seconds*/,
                      double modulationFrequency/*Hz*/,
                      LookupTableNew * waveform);
    
    void SetTapGain(std::size_t tapNumber, double gain);
    void SetTapDelay(std::size_t tapNumber, double delay);
    void SetTapDepth(std::size_t tapNumber, double depth);
    void SetTapFrequency(std::size_t tapNumber, double frequency);
    
    void SetTap(std::size_t tapNumber, double gain,
                double delay, double depth, double frequency);
    
    void ReserveMaximumDelayInSeconds(double seconds);
    void ResetHistory();

    std::string serialized() const;

private:

    void GenerateSineTable(std::size_t length);

    Mixer mixer;
    std::deque<ChorusTap> chorusTaps; // Deque will not shift elements, invalidating pointers held externally as vector will. Offers random access, unlike list.
    MultiTapDelay multiTapDelay;

    LookupTableNew sineTable;

    double sampleRate;

    std::vector<double> outputBuffer;
};

#endif
