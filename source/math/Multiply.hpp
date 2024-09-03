
#ifndef LST_Multiply_hpp
#define LST_Multiply_hpp

#include "../Source.hpp"

namespace lst
{

class Multiply : public Source
{
public:

    Multiply (Source & A, Source & B);

    // Source interface
    void Render (long long time, size_t samplesRequested) override;
    std::vector<double> out() const override;
    void PrepareToPlay (double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source

private:

    Source & sourceA;
    Source & sourceB;
    std::vector<Source *> children_ {&sourceA, &sourceB};
    std::vector<double> output;
};

} // namespace lst

#endif
