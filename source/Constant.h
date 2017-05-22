
#ifndef CONSTANT_H
#define CONSTANT_H

#include <vector>
#include "Source.hpp"

class Constant : public Source
{
public:
    
	Constant(double value);
	double value() const;
    void SetValue(double value);
    
    // Source interface
    void Render(long long time) override;
	std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    
private:
    
	double mValue;
    std::vector<double> buffer;
};

#endif
