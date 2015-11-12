
#ifndef FractionallyShiftedSignal_h
#define FractionallyShiftedSignal_h

#include <vector>

class FractionallyShiftedSignal{
    
public:
    
    FractionallyShiftedSignal(std::vector<double> const & signal, double shift);
    
    // Write signal to buffer using interpolated
    // write to add fractional shift.
    void WriteToBuffer(std::vector<double> & destination) const;
    double shift() const;
    
private:
    
    std::vector<double> signal;
    double shift_; // integer samples
};

#endif
