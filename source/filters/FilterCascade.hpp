
#ifndef LST_BiquadCascade_hpp
#define LST_BiquadCascade_hpp

#include "../Source.hpp"
#include "../Buffer.hpp"
#include <vector>
#include <array>

namespace lst
{

class BiquadCascade  : public Source
{
public:

    BiquadCascade (Source & input);
    void AddBiquad (double b0, double b1, double b2, double a1, double a2);
    void AddFirstOrderFilter (double b0, double b1, double a1);
    void Reset (); // zero-out filter memory

    // Source interface
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double sampleRate, int framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source

private:

    Source & input;
    std::vector<Source *> children_ {&input};
    Buffer output;

    // not meant to function on its own as a Source (with its own output buffer, etc.)
    class Biquad
    {
    public:
        Biquad (double b0, double b1, double b2, double a1, double a2);
        void Reset();
        double out (double in);
    private:
        double b0, b1, b2;
        double neg_a1, neg_a2;
        double d1, d2;
    };

    // not meant to function on its own as a Source (with its own output buffer, etc.)
    class FirstOrderFilter
    {
    public:
        FirstOrderFilter (double b0, double b1, double a1);
        void Reset();
        double out (double in);
    private:
        double b0, b1;
        double neg_a1;
        double d;
    };

    std::vector<FirstOrderFilter> firstOrderFilters;
    std::vector<Biquad> biquads;
};

} // namespace lst

#endif
