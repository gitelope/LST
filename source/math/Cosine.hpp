

#ifndef LST_Cosine_hpp
#define LST_Cosine_hpp

#include "../Source.hpp"

namespace lst
{

class Cosine : public Source
{
public:

    Cosine (Source & input);
    
    // Source interface
    void Render (long long time, size_t samplesRequested) override;
	std::vector<double> out() const override;
    void PrepareToPlay (double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source

private:
    
    Source & input;
    std::vector<Source *> children_ {&input};
    std::vector<double> output;
};

} // namespace lst

#endif
