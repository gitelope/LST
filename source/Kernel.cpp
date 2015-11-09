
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

    size_t oldKernelSize = (2 * center + 1);
    size_t otherKernelSize = (2 * otherKernel.center + 1);
    size_t newKernelSize = oldKernelSize +  otherKernelSize - 1;
    
    if(sequence.size() < newKernelSize){
        sequence.resize(newKernelSize,0);
    }

    auto const & otherSequence = otherKernel.sequence;

    // for each sample of this (possibly newly-resized/recentered) kernel
    for(int n = newKernelSize - 1; n >= 0; --n){
        for(int o = 0; o < otherKernelSize; ++o){
            if(n-o < 0) break;
            if(n-o >= oldKernelSize) continue;
            sequence[n] += sequence[n-o] * otherSequence[o];
        }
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

////for printing Kernels
//std::ostream & operator<<(std::ostream & os, Kernel const & kernel)
//{
//    
//    os << kernel.serialize();
//    return os;
//}