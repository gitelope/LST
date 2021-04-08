
#ifndef LST_Multiply_hpp
#define LST_Multiply_hpp

#include "Source.hpp"

namespace lst
{

class Multiply : public Source
{
public:

	Multiply(Source & A, Source & B);

    // Source interface
    void Render(long long time, size_t uniqueTaskID) override;
	std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source

private:

    Source & sourceA;
    Source & sourceB;
    std::vector<double> buffer;
    double sampleRate;

	void ComputeProduct(std::vector<double> const & A, std::vector<double> const & B);
};

} // namespace lst

#endif
