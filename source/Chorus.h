
#ifndef __LST__Chorus__
#define __LST__Chorus__

#include "Source.hpp"
#include "Mixer.h"
#include "Add.h"
#include "Constant.h"
#include "LookupOscillator.h"
#include "VariableDelayTap.h"
#include "MultiTapDelay.h"
#include <memory>
#include <deque>
#include "ChorusTap.h"

class Chorus : public Source
{
    
public:

    Chorus( double lowestFrequency = 0.5 );
    
    //Source interface
    void Render(long long time) override;
	std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    //end Source

    void SetMasterGain(double masterGain);
    void SetSampleRate(double sampleRate);
    void RegisterInput(Source * input);

    void CreateNewTap(double gain,
                      double baseDelay/*seconds*/,
                      double chorusDepth/*seconds*/,
                      double modulationFrequency/*Hz*/);

    void CreateNewTapWithWaveform(double gain,
                      double baseDelay/*seconds*/,
                      double chorusDepth/*seconds*/,
                      double modulationFrequency/*Hz*/,
                      LookupTable * waveform);
    
    void SetTapGain(std::size_t tapNumber, double gain);
    void SetTapDelay(std::size_t tapNumber, double delay);
    void SetTapDepth(std::size_t tapNumber, double depth);
    void SetTapFrequency(std::size_t tapNumber, double frequency);
    
    void SetTap(std::size_t tapNumber, double gain,
                double delay, double depth, double frequency);
    
    void ReserveMaximumDelayInSeconds(double seconds);
    void ResetHistory();
    void GenerateSineTable(std::size_t length);
    
    std::string serialized() const;

private:

    Mixer mixer;
    std::deque<ChorusTap> chorusTaps; // Deque will not shift elements, invalidating pointers held externally as vector will. Offers random access, unlike list.
    MultiTapDelay multiTapDelay;

    WritableTable sineTable;

    double sampleRate;
    double lowestFrequency; //lowest mod freq

    std::vector<double> outputBuffer;
};

#endif
