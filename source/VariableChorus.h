
#ifndef __LST__VariableChorus__
#define __LST__VariableChorus__

#include "Source.h"
#include "VariableMixer.h"
#include "Add.h"
#include "Constant.h"
#include "LookupOscillator.h"
#include "VariableDelayTap.h"
#include "MultiTapDelay.h"
#include <memory>
#include <vector>
#include "VariableChorusTap.h"

using SharedVariableChorus = std::shared_ptr<class VariableChorus>;

class VariableChorus : public Source{
public:
    VariableChorus(double lowestFrequency=0.5);
    
    //Source interface
    std::vector<double> const & out(unsigned long long int time) override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //end Source
    
    void SetMasterGain(SharedSource & masterGain);
    void SetSampleRate(double sampleRate);
    void SetInput(SharedSource & input);
    
    void CreateNewTap(SharedSource & gain,
                      SharedSource & baseDelay/*seconds*/,
                      SharedSource & depth/*seconds*/,
                      SharedSource & modulationRate/*Hz*/);
    
    void CreateNewTapWithWaveform(SharedSource & gain,
                                  SharedSource & baseDelay/*seconds*/,
                                  SharedSource & depth/*seconds*/,
                                  SharedSource & modulationRate/*Hz*/,
                                  SharedLookupTable & waveform);
    
    void SetTapGain(std::size_t tapNumber, SharedSource & gain);
    void SetTapDelay(std::size_t tapNumber, SharedSource & delay);
    void SetTapDepth(std::size_t tapNumber, SharedSource & depth);
    void SetTapFrequency(std::size_t tapNumber, SharedSource & frequency);
    
    void SetTap(std::size_t tapNumber, SharedSource &  gain,
                SharedSource &  delay, SharedSource &  depth, SharedSource &  frequency);

    //resizes delay line if not big enough,
    //else does nothing. will not shrink.
    void RequestDelayLineLength(double seconds);
    void ResetHistory();
    void GenerateSineTable(std::size_t length);
    
    std::string serialized();
    
private:
    //can Mixer be an object?
    SharedVariableMixer mixer;
    std::vector<SharedVariableChorusTap> chorusTaps;
    SharedMultiTapDelay multiTapDelay;
    
    bool alreadyVisited;
    bool prepared;
    
    SharedWritableTable sineTable;
    
    double sampleRate;
    double lowestFrequency; //lowest mod freq
    
    std::vector<double> outputBuffer;
    
    
};

#endif
