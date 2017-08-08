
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
#include "LookupTable.hpp"

class VariableChorus : public Source {
public:
    VariableChorus(Source & input, Source & dryGain, Source & masterGain, size_t wavetableSize);
    
    //Source interface
    void Render( long long time ) override;
    std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    //end Source

    void CreateNewTap(Source & gain,
                      Source & baseDelay/*seconds*/,
                      Source & depth/*seconds*/,
                      Source & modulationRate/*Hz*/);
    
    void CreateNewTapWithWaveform(Source & gain,
                                  Source & baseDelay/*seconds*/,
                                  Source & depth/*seconds*/,
                                  Source & modulationRate/*Hz*/,
                                  LookupTable & waveform);

    //resizes delay line if not big enough,
    //else does nothing. will not shrink.
    void ReserveMaximumDelayInSeconds(double seconds);
    void ResetHistory();

    std::string serialized() const;
    
private:

    void SetMasterGain(Source & masterGain);
    void GenerateSineTable(std::size_t length);

    VariableMixer mixer;
    std::deque<VariableChorusTap> chorusTaps; // Won't invalidate iterators when adding new elements like vector. Provides random access, unlike list.
    MultiTapDelay multiTapDelay;
    LookupTable sineTable; // used as default wave table when not supplied by client.

    double sampleRate;

    std::vector<double> outputBuffer;
};

#endif
