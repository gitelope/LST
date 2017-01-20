
#ifndef __LST__Chorus__
#define __LST__Chorus__

#include "Source.h"
#include "Mixer.h"
#include "Add.h"
#include "Constant.h"
#include "LookupOscillator.h"
#include "VariableDelayTap.h"
#include "MultiTapDelay.h"
#include <memory>
#include <vector>
#include "ChorusTap.h"

using SharedChorus = std::shared_ptr<class Chorus>;

class Chorus : public Source
{
    
public:

    Chorus( double lowestFrequency = 0.5 );
    
    //Source interface
    std::vector<double> out(long long time) override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //end Source

    void SetMasterGain(double masterGain);
    void SetSampleRate(double sampleRate);
    void RegisterInput(SharedSource & input);

    void CreateNewTap(double gain,
                      double baseDelay/*seconds*/,
                      double chorusDepth/*seconds*/,
                      double modulationFrequency/*Hz*/);

    void CreateNewTapWithWaveform(double gain,
                      double baseDelay/*seconds*/,
                      double chorusDepth/*seconds*/,
                      double modulationFrequency/*Hz*/,
                      SharedLookupTable & waveform);
    
    void SetTapGain(std::size_t tapNumber, double gain);
    void SetTapDelay(std::size_t tapNumber, double delay);
    void SetTapDepth(std::size_t tapNumber, double depth);
    void SetTapFrequency(std::size_t tapNumber, double frequency);
    
    void SetTap(std::size_t tapNumber, double gain,
                double delay, double depth, double frequency);
    
    void SetDelayLineLength(double seconds);
    void ResetHistory();
    void GenerateSineTable(std::size_t length);
    
    std::string serialized();

private:

    SharedMixer mixer; // would a unique ptr<Mixer> or Mixer be better here?
    std::vector<SharedChorusTap> chorusTaps;
    SharedMultiTapDelay multiTapDelay;

    long long currentTimeInSamples;
    bool prepared;

    SharedWritableTable sineTable;

    double sampleRate;
    double lowestFrequency; //lowest mod freq

    std::vector<double> outputBuffer;
    
    
};

#endif
