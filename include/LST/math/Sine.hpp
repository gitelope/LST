

#ifndef LST_Sine_hpp
#define LST_Sine_hpp

#include <LST/Source.hpp>

namespace lst
{

class Sine : public Source
{
public:

    Sine (Source & input);

    // Source interface
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double sampleRate, int framesPerBuffer) override;
    std::vector<Source *> const & children() override;
    // end Source

private:

    Source & input;
    Buffer buffer;
    std::vector<Source *> children_ {&input};
};

} // namespace lst

#endif

/*
 // use lookup table instead of std::sin()
 class Sine : public Source {
 
 public:
 
 Sine(Source * input, size_t wavetableSize, InterpolationStrategy is);
 
 // Source interface void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
 void PrepareToPlay (double sampleRate, int framesPerBuffer) override;
 std::vector<Source *> const & children() override;
 // end Source
 
 //void SetInput(SharedSource & inputSignal);
 
 private:
 
 Source * input;
 LookupTable wavetable;
 Buffer output;
 const double twoPi = 2. * M_PI;
 
 };
 */
