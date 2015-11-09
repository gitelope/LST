
#include "Kernel.h"
#include <cassert>
#include <iostream>

Kernel::Kernel(std::vector<double> const & sequence,
       size_t center)
:sequence(sequence),
center(center)
{
    //kernel length is 2 * center + 1 samples
    //so sequence must be at least this big
    assert( sequence.size() >= 2 * center + 1 );
}

void Kernel::ConvolveWith(Kernel const & otherKernel){

    long oldKernelSize = (2 * center + 1);
    long otherKernelSize = (2 * otherKernel.center + 1);
    long newKernelSize = oldKernelSize +  otherKernelSize - 1;
    
    if(static_cast<long>(sequence.size()) < newKernelSize){
        sequence.resize(newKernelSize,0);
    }

    auto const & otherSequence = otherKernel.sequence;

    // for each sample of this (possibly newly-resized/recentered) kernel
    for(long n = newKernelSize - 1; n >= 0; --n){
        double sum = 0;
        for(long o = 0; o < otherKernelSize; ++o){
            if(n-o < 0) break;
            if(n-o >= oldKernelSize) continue;
            sum += sequence[n-o] * otherSequence[o];
        }
        sequence[n] = sum;
    }
    center += otherKernel.center;
}

std::string Kernel::serialize() const{
    std::string result;
    for( auto const & eachSample : sequence ){
        result += std::to_string(eachSample) + " ";
    }
    result += "center " + std::to_string(center);
    return result;
}

bool Kernel::operator==(Kernel const & otherKernel) const{
    return sequence == otherKernel.sequence && center == otherKernel.center;
}
////for printing Kernels
//std::ostream & operator<<(std::ostream & os, Kernel const & kernel)
//{
//    
//    os << kernel.serialize();
//    return os;
//}