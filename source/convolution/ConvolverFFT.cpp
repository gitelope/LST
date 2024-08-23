
#include "ConvolverFFT.hpp"
#include <cmath>
#include <cassert>
#include <iostream>
#include "../../OouraFFT/ooura_sg_fast.hpp"

namespace lst
{

ConvolverFFT::ConvolverFFT (std::vector<double> const & impulseResponse, Source & inputSignal)
:inputSignal (&inputSignal)
,impulseResponse (impulseResponse)
,ip (1) // used by Ooura's FFT
{
    assert (impulseResponse.size() > 0);
    ip[0] = 0; // only have to do once
}

void ConvolverFFT::Render (long long /*time*/, size_t samplesRequested)
{
    assert (output.size() > 0); // m
    assert (impulseResponse.size() > 0); // n
    assert (isPowerOf2 (static_cast<int> (X.size())));
    assert (isPowerOf2 (static_cast<int> (H.size())));
    assert (X.size() == H.size());

    // convolutionLength may be shorter than the
    // workspace size and the ring buffer size.
    const size_t convolutionLength = samplesRequested + impulseResponse.size() - 1;

    assert (X.size() >= convolutionLength);
    assert (H.size() >= convolutionLength);

    // get buffer from input signal
    auto const & input = inputSignal->out();
    assert (samplesRequested <= input.size());
    assert (input.size() == output.size());

    // copy input to workspace
    // shouldn't ever need to resize() here.
    for (size_t i = 0; i < samplesRequested; ++i)
    {
        X[i] = input[i];
    }
    // ...and pad with zeros.
    for (size_t i = samplesRequested; i < X.size(); ++i)
    {
        X[i] = 0;
    }

    // transform input
    const int FORWARD = 1;
    // execute fft (without normalization)
    rdft (static_cast<int> (X.size()), FORWARD, X.data(), ip.data(), w.data());

    // Ooura's packing (f is signal buffer after transform)
    // first element:    X[0]     0
    // middle elements:  X[2*i]   X[2*i+1]
    // last element:     X[1]     0

    // pointwise multiply two (half-complex) transforms
    // into X
    // r := 2*i, c := r+1;
    // first element:   X[0]*Y[0]                 0
    // middle element:  X[r]*Y[r] - X[c]*Y[c]     X[r]*Y[c] + X[c]*Y[r]
    // last element:    X[1]*Y[1]                 0

    /*
     pseudocode for the multiply into input workspace
     
     // first element
     X[0] := X[0]*Y[0]

     // last element
     X[1] := X[1]*Y[1]

     // middle elements
     for (i = 1; i < N/2; ++i)
     {
         r := 2 * i; c := 2 * i + 1;
         X[r] := X[r]*Y[r] - X[c]*Y[c];
         X[c] := X[r]*Y[c] + X[c]*Y[r];
     }

     */

    // pointwise complex multiply in the frequency domain
    // normalization by 2/N
    // X *= 2/N * H

    // note: instead of N (next pow 2 after m+n-1), use m + n - 1
    //const double A = 2./(framesPerBuffer+impulseResponse.size()-1); // normalization
    //const double A = 1.;
    const double A = 2./(X.size());

    X[0] *= A * H[0]; // first element
    X[1] *= A * H[1]; // last element

    // middle elements
    for (size_t i = 1; i < X.size()/2; ++i)
    {
        const size_t real = 2*i;
        const size_t imag = 2*i + 1;
        const double a = X[real]; const double b = X[imag];
        const double c = H[real]; const double d = H[imag];
        X[real] = A * (a*c - b*d);
        X[imag] = A * (a*d + b*c);
    }

    // inverse transform
    const int BACKWARD = -1;
    rdft (static_cast<int> (X.size()), BACKWARD, X.data(), ip.data(), w.data());

    // Add (don't overwrite) convolution to ring buffer.
    const auto L = ringBuffer.size();
    //
    for (size_t i = 0; i < convolutionLength; ++i)
    {
        ringBuffer [(i+writeLocation) % L] += X [i];
    }
    // For each requested sample of output,
    // copy over corresponding sample in ring buffer,
    // zeroing out the ring buffer sample afterwards.
    for (size_t i = 0; i < samplesRequested; ++i)
    {
        const auto j = (i + writeLocation) % L;
        output [i] = ringBuffer [j];
        ringBuffer [j] = 0;
    }
    writeLocation += samplesRequested;
}

std::vector<double> ConvolverFFT::out() const
{
    return output;
}
void ConvolverFFT::PrepareToPlay (double /*sampleRate*/, std::size_t framesPerBuffer)
{
    PrepareVectors (framesPerBuffer);
    CopyIRtoWorkspaceAndTransform();
}

std::vector<Source *> ConvolverFFT::children()
{
    return {inputSignal};
}

void ConvolverFFT::PrepareVectors (size_t blockSize)
{
    output.resize (blockSize); // m
    const auto largestConvolutionPossible = blockSize + impulseResponse.size() - 1; // L = m + n - 1
    ringBuffer.assign (largestConvolutionPossible, 0);

    // Determine size of workspaces.
    // Find the smallest power of 2,
    // N,
    // greater than or equal to
    // the largest possible convolution,
    // m + n - 1.
    size_t N = largestConvolutionPossible;
    if (!isPowerOf2 (static_cast<int> (N)))
    {
        const int power = static_cast<int> (ceil (log2 (N)));
        N = static_cast<size_t> (round (pow (2, power)));
    }
    assert (isPowerOf2 (static_cast<int> (N)));

    // size workspaces
    X.resize  (N);
    H.resize  (N);
    ip.resize (static_cast<size_t> (ceil (sqrt (N/2)) + 2));
    w.resize  (N/2);
}

void ConvolverFFT::CopyIRtoWorkspaceAndTransform ()
{
    // copy IR to workspace
    assert (impulseResponse.size() > 0);
    for (size_t i = 0; i < impulseResponse.size(); ++i)
    {
        H[i] = impulseResponse[i];
    }
    // zero-out region after IR
    for (size_t i = impulseResponse.size(); i < H.size(); ++i)
    {
        H[i] = 0;
    }
    assert (H.size() >= output.size() + impulseResponse.size() - 1);
    assert (isPowerOf2 ( static_cast<int> (H.size()) ));
    // transform IR
    const int FORWARD = 1;
    // execute fft (without normalization)
    rdft (static_cast<int> (H.size()), FORWARD, H.data(), ip.data(), w.data());
}

} // namespace lst
