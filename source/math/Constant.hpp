
#ifndef LST_Constant_hpp
#define LST_Constant_hpp

#include "Source.hpp"

namespace lst
{

class Constant : public Source
{
public:
    
	Constant(double value);
	double value() const;
    
    // Source interface
    void Render(long long time, size_t uniqueTaskID) override;
	std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    // end Source
    
private:
    
	double mValue;
    std::vector<double> buffer;
};

} // namespace lst

#endif
