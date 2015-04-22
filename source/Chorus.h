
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

class ChorusTap : public Source{
public:
    ChorusTap(double baseDelay, double chorusDepth, double modulationFrequency,
              std::shared_ptr<LookupTable> & waveform, double sampleRate,
              std::size_t framesPerBuffer, std::shared_ptr<MultiTapDelay> & multitap);
    
    //Source interface
    std::vector<double> const & out() override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    
private:
    std::shared_ptr<MultiTapDelay> multiTapDelay;
    
    std::shared_ptr<LookupTable> waveform;
    std::shared_ptr<LookupOscillator> modulator;
    std::shared_ptr<Constant> baseTapLengthInSeconds;
    std::shared_ptr<Sum> modulatedTapLengthInSeconds;
    
    std::shared_ptr<VariableDelayTap> variableDelayTap;
    
    bool alreadyVisited;
    
    std::vector<double> outputBuffer;
};

class Chorus : public Source{
public:
    Chorus();
    Chorus(double sampleRate, std::size_t framesPerBuffer);
    
    //Source interface
    std::vector<double> const & out() override;
    void ResetVisitedStatus() override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;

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
    
    void ClearDelayLine();
    void SetSampleRate(double sampleRate);

private:
    std::shared_ptr<Mixer> mixer;
    std::vector<ChorusTap> chorusTaps;
    std::shared_ptr<MultiTapDelay> multiTapDelay;

    bool alreadyVisited = false;
    
    std::shared_ptr<LookupTable> sineTable;

    double sampleRate = 0;
    std::size_t framesPerBuffer = 0;

    std::vector<double> outputBuffer;
};

#endif
