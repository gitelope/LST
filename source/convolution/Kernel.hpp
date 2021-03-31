
#ifndef LST_Kernel_hpp
#define LST_Kernel_hpp

#include <vector>

namespace lst
{

class Kernel
{

public:
    
    //kernel length is 2 * center + 1 samples
    Kernel(std::vector<double> const & sequence,
           size_t center);
    
    // ConvolveWith() will resize destination if necessary,
    // but it is better to pre-allocate
    // if performing a series of convolutions.
    //
    // Uses direct convolution which could be replaced by FFT-convolution
    // (given large enough problem size).
    void ConvolveWith(Kernel const & otherKernel);
    std::string serialize() const;
    bool operator==(Kernel const & otherKernel) const;

	// subtracts center from delay amount
    void WriteToBufferWithFractionalTimeShift(std::vector<double> & destination, double shift /*in samples, not seconds*/) const;
	// subtracts center from delay amount
    void WriteToBufferWithIntegerTimeShift(std::vector<double> & destination, long shift /*in samples, not seconds*/) const;
	// writes sequence to destination exactly as it is.
	// does not adjust for center (considered the starting point) as the other two related methods do.
	void WriteToBuffer(std::vector<double> & destination) const;
    
    std::size_t size() const;

private:

    std::vector<double> sequence;
    size_t center; //the distance from the center to an edge
};

} // namespace lst

#endif
