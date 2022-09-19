
#ifndef LST_SquareRoot_hpp
#define LST_SquareRoot_hpp

#include "../Source.hpp"

namespace lst
{

class SquareRoot : public Source
{
public:

    SquareRoot (Source & input);
    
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
