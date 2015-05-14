
#ifndef __LST__Chorus__
#define __LST__Chorus__

#include "Source.h"
#include "Mixer.h"
#include "Sum.h"
#include "Constant.h"
#include "LookupOscillator.h"
#include "VariableDelayTap.h"
#include "MultiTapDelay.h"
#include <memory>
#include <vector>
#include "ChorusTap.h"

class Chorus : public Source{
public:
    Chorus();
    Chorus(double sampleRate, std::size_t framesPerBuffer, double lowestFrequency);
    
    //Source interface
    std::vector<double> const & out() override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;

    void SetSampleRate(double sampleRate);
    void RegisterInput(std::shared_ptr<Source> & input);

    void CreateNewTap(double gain,
                      double baseDelay/*seconds*/,
                      double chorusDepth/*seconds*/,
                      double modulationFrequency/*Hz*/);

    void CreateNewTapWithWaveform(double gain,
                      double baseDelay/*seconds*/,
                      double chorusDepth/*seconds*/,
                      double modulationFrequency/*Hz*/,
                      std::shared_ptr<LookupTable> & waveform);
    
    void ResetHistory();
    void GenerateSineTable(std::size_t length);

private:
    //can Mixer be an object?
    std::shared_ptr<Mixer> mixer;
    std::vector<std::shared_ptr<ChorusTap>> chorusTaps;
    std::shared_ptr<MultiTapDelay> multiTapDelay;

    bool alreadyVisited = false;
    
    std::shared_ptr<LookupTable> sineTable;

    double sampleRate;
    std::size_t framesPerBuffer;
    double lowestFrequency; //lowest mod freq

    std::vector<double> outputBuffer;
};

#endif
