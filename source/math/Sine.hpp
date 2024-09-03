

#ifndef LST_Sine_hpp
#define LST_Sine_hpp

#include "../Source.hpp"

namespace lst
{

class Sine : public Source
{
public:

    Sine (Source & input);

    // Source interface
    void Render (long long time, size_t samplesRequested) override;
    std::vector<double> out() const override;
    void PrepareToPlay (double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source

private:

    Source & input;
    std::vector<double> buffer;
};

} // namespace lst

#endif

/*
 // use lookup table instead of sin()
 class Sine : public Source {
 
 public:
 
 Sine(Source * input, size_t wavetableSize, InterpolationStrategy is);
 
 // Source interface void Render (long long time, size_t samplesRequested) override;
    std::vector<double> out() const override;
 void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
 std::vector<Source *> children() override;
 // end Source
 
 //void SetInput(SharedSource & inputSignal);
 
 private:
 
 Source * input;
 LookupTable wavetable;
 std::vector<double> output;
 const double twoPi = 2. * M_PI;
 
 };
 */
