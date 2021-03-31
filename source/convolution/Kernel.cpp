
#include "Kernel.hpp"
#include <cassert>
#include <iostream>
#include <cmath>

namespace lst
{

Kernel::Kernel(std::vector<double> const & sequence,
       size_t center)
:sequence(sequence),
center(center)
{
    assert(sequence.size() > 0);
    //kernel length is 2 * center + 1 samples
    //so sequence must be at least this big
    assert( sequence.size() == 2 * center + 1 );
}

void Kernel::ConvolveWith(Kernel const & otherKernel)
{

    const long oldKernelSize = (2 * center + 1);
    const long otherKernelSize = (2 * otherKernel.center + 1);
    const long newKernelSize = oldKernelSize +  otherKernelSize - 1;
    
    if(static_cast<long>(sequence.size()) < newKernelSize)
    {
        sequence.resize(newKernelSize,0);
    }

    auto const & otherSequence = otherKernel.sequence;

    // for each sample of this (possibly newly-resized/recentered) kernel
    for(long n = newKernelSize - 1; n >= 0; --n)
    {
        double sum = 0;
        for(long o = 0; o < otherKernelSize; ++o)
        {
            if(n-o < 0) break;
            if(n-o >= oldKernelSize) continue;
            sum += sequence[n-o] * otherSequence[o];
        }
        sequence[n] = sum;
    }
    center += otherKernel.center;
}

std::string Kernel::serialize() const
{
    std::string result;
    for( auto const & eachSample : sequence )
    {
        result += std::to_string(eachSample) + " ";
    }
    result += "center " + std::to_string(center);
    return result;
}

bool Kernel::operator==(Kernel const & otherKernel) const
{
    const double threshold = 1e-10; // somewhat arbitrary

    bool result = true;

    // compare size
    if(sequence.size() != otherKernel.sequence.size()) result = false;

    // compare values
    for (std::size_t i = 0; i < sequence.size(); ++i)
    {
        if( std::abs(sequence[i] - otherKernel.sequence[i]) > threshold )
        {
            result = false;
            break;
        }
    }
    // compare center
    if(center != otherKernel.center) result = false;

    return result;
}

// Subtracts center from delay amount.
void Kernel::WriteToBufferWithFractionalTimeShift(std::vector<double> & destination, double shift /*samples, not seconds*/) const
{
    // Write fractionally-shifted signal to buffer using interpolated
    // write.
    
    // fraction: distance of interpolated point from previous
    // original sample
    // e.g. shift = 1.4, therefore interpolated samples will
    // be 0.4 samples away from the preceding original sample
    // (and 0.6 samples away from the following original sample)

	// These two paragraphs vcould be improved upon:
	//
    // center will always be positive.
    // it is an advance corresponding to a time shift of
    // -center samples.
    // If shift (method arg) is positive,
    // that corresponds to a delay.
	//
	// Shift intended as positive delay.
	// When the center is greater than shift,
	// shift minus center is negative. This
	// results in a truncation of some leftward
	// portion of the filter when writing into
	// the destination.
    shift -= center;
    
    const double fraction = shift - floor(shift);
    
    if (fraction == 0.){
        // integer shift. no interpolation needed.

        // resize where necessary
        const int lastIndex = sequence.size() - 1 + shift;
        if(lastIndex >= static_cast<int>(destination.size()))
        {
            destination.resize(lastIndex + 1, 0);
        }
        // for each sample in the signal
        for(size_t t = 0; t < sequence.size(); ++t)
        {
            const int index = t + shift;
            
            // ignore samples for t < 0
            if(index < 0) continue;
            
            assert(index >= 0);
            assert(index < static_cast<int>(destination.size()));
            destination[index] += sequence[t];
        }
        
    }
    else
    {  //fractional shift
        
        // resize where necessary
        const int lastIndex = floor(sequence.size() + shift);
        if(lastIndex >= static_cast<int>(destination.size()))
        {
            destination.resize(lastIndex + 1, 0);
        }
        
        // for each signal sample plus one
        for(size_t t = 0; t <= sequence.size(); ++t)
        {
            const int index = floor(t + shift);
            
            // ignore samples for t < 0
            if(index < 0) continue;
            
            // left sample value
            double a = 0; // t = 0
            if(t > 0) a = sequence[t - 1];
            
            // right sample value
            double b = 0; // t = signal.size()
            if(t < sequence.size()) b = sequence[t];
            
            const double interpolatedValue =
            b - (b - a) * fraction;
            
            assert(index >= 0);
            assert(index < static_cast<int>(destination.size()));
            destination[index] += interpolatedValue;
        }
    }
    return;
}

// Subtracts center from delay amount.
void Kernel::WriteToBufferWithIntegerTimeShift(std::vector<double> & destination, long shift /*samples, not seconds*/) const
{
	// These two paragraphs vcould be improved upon:
	//
	// center will always be positive.
	// it is an advance corresponding to a time shift of
	// -center samples.
	// If shift (method arg) is positive,
	// that corresponds to a delay.
	//
	// Shift intended as positive delay.
	// When the center is greater than shift,
	// shift minus center is negative. This
	// results in a truncation of some leftward
	// portion of the filter when writing into
	// the destination.
    shift -= center;
    
    // integer shift. no interpolation needed.

    // resize where necessary
    const long lastIndex = sequence.size() - 1 + shift;
    if(lastIndex >= static_cast<int>(destination.size()))
    {
        destination.resize(lastIndex + 1, 0);
    }
    // for each sample in the signal
    for(size_t t = 0; t < sequence.size(); ++t)
    {
        const long index = t + shift;
        
        // ignore samples for t < 0
        if(index < 0) continue;
        
        assert(index >= 0);
        assert(index < static_cast<int>(destination.size()));
        destination[index] += sequence[t];
    }

    return;
}

// Writes sequence to destination exactly as it is.
void Kernel::WriteToBuffer(std::vector<double> & destination) const
{
	if (destination.size() != sequence.size())
	{
		destination.resize (sequence.size());
	}
	for(size_t i=0; i<sequence.size(); ++i)
	{
		destination[i] = sequence[i];
	}
}
std::size_t Kernel::size() const
{
    assert(sequence.size() == 2 * center + 1);
    return 2 * center + 1;
}

////for printing Kernels
//std::ostream & operator<<(std::ostream & os, Kernel const & kernel)
//{
//    
//    os << kernel.serialize();
//    return os;
//}

} // namespace lst
