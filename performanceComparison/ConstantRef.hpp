
#ifndef CONSTANTREF_HPP
#define CONSTANTREF_HPP

#include <vector>
#include "SourceRef.hpp"

//using SharedConstantRef = std::shared_ptr<class ConstantRef>;

class ConstantRef : public SourceRef
{
public:
    
	ConstantRef(double value);
	double value();
    void SetValue(double value);
    
    // SourceRef interface
    std::vector<double> const & out(long long time) override;
    void PrepareToPlay(double sampleRate, std::size_t framesPerBuffer) override;
    
private:
    
	double mValue;
    std::vector<double> buffer;
};

#endif
