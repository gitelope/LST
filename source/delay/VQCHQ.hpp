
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
#include "LowpassFilter.hpp"

namespace lst
{

class TimeInSeconds : public Source
{
public:
    // Source interface
    void Render(long long time, size_t uniqueTaskID) override;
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
          InterpolationStrategy inputInterpolation,
          bool antiAliasing);

    // Source interface
    void Render(long long time, size_t uniqueTaskID) override;
    std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source

private:

    LowpassFilter inputFilter;
    double maxDepthTimesRate;

    MultiTapDelay multiTapDelay;
    TimeInSeconds time;
    Multiply ft; // frequency * time
    Gain omega_t; // = 2*pi*f*t
    Sine sin_omega_t;
    Cosine cos_omega_t;
    Multiply depth_sin_omega_t;
    Multiply depth_cos_omega_t;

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

