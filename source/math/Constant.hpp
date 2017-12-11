
#ifndef LST_Constant_hpp
#define LST_Constant_hpp

#include "Source.hpp"

class Constant : public lst::Source
{
public:
    
	Constant(double value);
	double value() const;
    
    //Source interface
    void Render(long long time) override;
	std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    //end Source
    
private:
    
	double mValue;
    std::vector<double> buffer;
};

#endif
