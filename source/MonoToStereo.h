
#ifndef MONOTOSTEREO_H
#define MONOTOSTEREO_H

#include <vector>
#include <memory>
#include "Source.hpp"

using SharedMonoToStereo = std::shared_ptr<class MonoToStereo>;

class MonoToStereo : public Source{

public:    
    MonoToStereo(SharedSource & monoSource);
	
    //Source interface
    void Render(long long time) override;
	std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    //std::vector<Source &> children() override;
    //end Source
    
private:
    SharedSource source;
	std::vector<double> interlacedStereoBuffer;
};

#endif
