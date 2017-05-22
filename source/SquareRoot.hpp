

#ifndef SquareRoot_hpp
#define SquareRoot_hpp

#include "Source.hpp"
#include <vector>
//#include <memory>

class SquareRoot : public Source {
    
public:
    
    //SquareRoot();
    SquareRoot(SharedSource & input);
    
    //Source interface
    void Render(long long time) override;
	std::vector<double> out() const override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    std::vector<Source *> children() override;
    //end Source
    
    //void SetInput(SharedSource & inputSignal);
    
private:
    
    SharedSource input;
    std::vector<double> buffer;
};

#endif
