
#ifndef __LST__VariableChorus__
#define __LST__VariableChorus__

#include "Source.hpp"
#include "VariableMixer.h"
#include "Add.h"
#include "Constant.h"
#include "LookupOscillator.h"
#include "VariableDelayTap.h"
#include "MultiTapDelay.h"
#include <memory>
#include <deque>
#include "VariableChorusTap.h"

class VariableChorus : public Source {
public:
    VariableChorus(double lowestFrequency=0.5);
    
    //Source interface
    void Render( long long time ) override;
    std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    //end Source
    
    void SetMasterGain(Source * masterGain);
    void SetSampleRate(double sampleRate);
    void SetInput(Source * input);
    
    void CreateNewTap(Source * gain,
                      Source * baseDelay/*seconds*/,
                      Source * depth/*seconds*/,
                      Source * modulationRate/*Hz*/);
    
    void CreateNewTapWithWaveform(Source * gain,
                                  Source * baseDelay/*seconds*/,
                                  Source * depth/*seconds*/,
                                  Source * modulationRate/*Hz*/,
                                  LookupTable * waveform);
    
    void SetTapGain(std::size_t tapNumber, Source * gain);
    void SetTapDelay(std::size_t tapNumber, Source * delay);
    void SetTapDepth(std::size_t tapNumber, Source * depth);
    void SetTapFrequency(std::size_t tapNumber, Source * frequency);
    
    void SetTap(std::size_t tapNumber, Source *  gain,
                Source *  delay, Source *  depth, Source *  frequency);

    //resizes delay line if not big enough,
    //else does nothing. will not shrink.
    void ReserveMaximumDelayInSeconds(double seconds);
    void ResetHistory();
    void GenerateSineTable(std::size_t length);
    
    std::string serialized() const;
    
private:

    VariableMixer mixer;
    std::deque<VariableChorusTap> chorusTaps; // Won't invalidate iterators when adding new elements like vector. Provides random access, unlike list.
    MultiTapDelay multiTapDelay;
    WritableTable sineTable;

    double sampleRate;
    double lowestFrequency; //lowest mod freq

    std::vector<double> outputBuffer;
};

#endif
