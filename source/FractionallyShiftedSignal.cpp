
#include "FractionallyShiftedSignal.h"
#include <cmath>
#include <cassert>

FractionallyShiftedSignal::FractionallyShiftedSignal(std::vector<double> const & signal, double shift)
:signal(signal),
shift_(shift)
{}

void FractionallyShiftedSignal::WriteToBuffer(std::vector<double> & destination) const{

    // Write fractionally-shifted signal to buffer using interpolated
    // write.

    // fraction: distance of interpolated point from previous
    // original sample
    // e.g. shift = 1.4, therefore interpolated samples will
    // be 0.4 samples away from the preceding original sample
    // (and 0.6 samples away from the following original sample)
    
    const double fraction = shift_ - floor(shift_);
    
    if (fraction == 0.){ // integer shift. no interpolation needed.
        // allocate where necessary
        const int lastIndex = signal.size() - 1 + shift_;
        if(lastIndex >= static_cast<int>(destination.size())){
            destination.resize(lastIndex + 1, 0);
        }
        // for each sample in the signal
        for( size_t t = 0; t < signal.size(); ++t){
            const int index = t + shift_;
            
            // ignore samples for t < 0
            if(index < 0) continue;

            assert(index >= 0);
            assert(index < static_cast<int>(destination.size()));
            destination[index] += signal[t];
        }
        
    }
    else{  //fractional shift
        
        // allocate where necessary
        const int lastIndex = floor(signal.size() + shift_);
        if(lastIndex >= static_cast<int>(destination.size())){
            destination.resize(lastIndex + 1, 0);
        }
        
        // for each signal sample plus one
        for( size_t t = 0; t <= signal.size(); ++t){
            const int index = floor(t + shift_);

            // ignore samples for t < 0
            if(index < 0) continue;

            // left sample value
            double a = 0.; // t = 0
            if(t > 0) a = signal[t - 1];

            // right sample value
            double b = 0.; // t = signal.size()
            if(t < signal.size()) b = signal[t];

            const double interpolatedValue =
            (b - a) * fraction + a;

            assert(index >= 0);
            assert(index < static_cast<int>(destination.size()));
            destination[index] += interpolatedValue;
        }
    }
    return;
}

double FractionallyShiftedSignal::shift() const{
    return shift_;
}