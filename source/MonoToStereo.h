
#ifndef MONOTOSTEREO_H
#define MONOTOSTEREO_H

#include <vector>
#include <memory>
#include "Source.hpp"

class MonoToStereo : public Source{

public:    
    MonoToStereo(Source * monoSource);
	
    //Source interface
    void Render(long long time) override;
	std::vector<double> out() const override; // interleaved stereo output
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    //end Source
    
private:
    Source * source;
	std::vector<double> interlacedStereoBuffer;
};

#endif
