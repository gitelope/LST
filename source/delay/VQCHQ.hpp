
#ifndef LST_VQCHQ_hpp
#define LST_VQCHQ_hpp

#include "MultiTapDelay.hpp"
#include "Multiply.hpp"
#include "Gain.hpp"
#include "Sine.hpp"
#include "Cosine.hpp"
#include "Add.hpp"
#include "Subtract.hpp"
#include <list>
#include "VariableDelayTap.hpp"
#include "VariableMixer.hpp"

namespace lst
{

class TimeInSeconds : public Source
{
public:
    // Source interface
    void Render(long long time) override;
    std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source
private:
    std::vector<double> outputBuffer;
    double samplePeriod;
};

class VQCHQ : public Source
{
public:

    VQCHQ(Source & input,
          Source & baseDelay,
          Source & depth,
          Source & frequency,
          Source & wetDryMix,
          Source & masterGain,
          double maxBaseDelay,
          double maxDepth,
          double maxRate,
          size_t wavetableSize,
          InterpolationStrategy,
          bool antiAliasing);

    // Source interface
    void Render(long long time) override;
    std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source

private:

    MultiTapDelay multiTapDelay;
    TimeInSeconds time;
    Multiply ft; // frequency * time
    Gain two_pi_f_t;
    Sine sin_2_pi_f_t;
    Cosine cos_2_pi_f_t;
    Multiply depth_sin_2_pi_f_t;
    Multiply depth_cos_2_pi_f_t;

    Add delay0, delay1;
    Subtract delay2, delay3;

    std::vector<VariableDelayTap> variableDelayTaps;

    Gain tapGain;
    Constant one; Subtract dryGain;

    VariableMixer outputMix; // the only child of this class

    std::vector<double> outputBuffer;
};

}

#endif

