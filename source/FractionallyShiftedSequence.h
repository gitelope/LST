
#ifndef FractionallyShiftedSequence_h
#define FractionallyShiftedSequence_h

#include <vector>

class FractionallyShiftedSequence{
    
public:
    
    FractionallyShiftedSequence(std::vector<double> const & sequence, double delay);
    double delay() const;
    
private:
    
    std::vector<double> sequence;
    double delayInSamples;
};

#endif
