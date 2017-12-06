
#ifndef LST_ChorusTap_h
#define LST_ChorusTap_h

#include "Source.hpp"
#include <memory>
#include "LookupTable.hpp"
#include "LookupOscillator.hpp"
#include "MultiTapDelay.hpp"
#include "Constant.hpp"
#include "Add.hpp"
#include "VariableDelayTap.hpp"
#include <cassert>

/// A variable delay tap to pull audio from a MultiTapDelay. Takes a waveform which is scaled by a depth value and offset by a constant base delay to create a time-varying delay. Useful for vibrato and chorus.

class ChorusTap : public Source {

public:
    ChorusTap(double baseDelay, double chorusDepth, double modulationFrequency, LookupTable & waveform, MultiTapDelay & multitap);

    //Source interface
    void Render(long long time) override;
    std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    //end Source

    std::string serialized() const;

private:

    double sampleRate;

    MultiTapDelay & multiTapDelay;
    LookupOscillator modulator;
    Constant baseTapLengthInSeconds;
    Add modulatedTapLengthInSeconds;
    VariableDelayTap variableDelayTap;

    std::vector<double> outputBuffer;
};

#endif
