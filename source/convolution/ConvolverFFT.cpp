// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/convolution/ConvolverFFT.hpp>
#include <LST/FFT/ooura_sg_fast.hpp>
#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>

namespace lst
{

ConvolverFFT::ConvolverFFT (Buffer const & impulseResponse_, Source & inputSignal_)
:inputSignal (inputSignal_)
,impulseResponse (impulseResponse_)
{
    assert (impulseResponse.size() > 0);
}

void ConvolverFFT::Render (long long /*time*/, int samplesRequested)
{
    assert (output.size() > 0); // m
    assert (impulseResponse.size() > 0); // n
    assert (isPowerOf2 (X.size()));
    assert (isPowerOf2 (H.size()));
    assert (X.size() == H.size());

    // convolutionLength may be shorter than the
    // workspace size and the ring buffer size.
    const int convolutionLength = samplesRequested + impulseResponse.size() - 1;

    assert (X.size() >= convolutionLength);
    assert (H.size() >= convolutionLength);

    // get buffer from input signal
    Buffer const & input = inputSignal.out();
    assert (samplesRequested <= input.size());
    assert (input.size() == output.size());

    // copy input to workspace
    // shouldn't ever need to resize() here.
    for (int i = 0; i < samplesRequested; ++i)
    {
        X[i] = input[i];
    }
    // ...and pad with zeros.
    for (int i = samplesRequested; i < X.size(); ++i)
    {
        X[i] = 0;
    }

    // transform input
    const int FORWARD = 1;
    // execute fft (without normalization)
    rdft (X.size(), FORWARD, X.data(), ip.data(), w.data());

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
    for (int i = 1; i < X.size()/2; ++i)
    {
        const int real = 2*i;
        const int imag = 2*i + 1;
        const double a = X[real]; const double b = X[imag];
        const double c = H[real]; const double d = H[imag];
        X[real] = A * (a*c - b*d);
        X[imag] = A * (a*d + b*c);
    }

    // inverse transform
    const int BACKWARD = -1;
    rdft (X.size(), BACKWARD, X.data(), ip.data(), w.data());

    // Add (don't overwrite) convolution to ring buffer.
    const auto L = ringBuffer.size();
    //
    for (int i = 0; i < convolutionLength; ++i)
    {
        ringBuffer [(i+writeLocation) % L] += X [i];
    }
    // For each requested sample of output,
    // copy over corresponding sample in ring buffer,
    // zeroing out the ring buffer sample afterwards.
    for (int i = 0; i < samplesRequested; ++i)
    {
        const int j = (i + writeLocation) % L;
        output [i] = ringBuffer [j];
        ringBuffer [j] = 0;
    }
    // Kept within the ring buffer, so it never overflows on long renders.
    writeLocation = (writeLocation + samplesRequested) % L;
}

Buffer const & ConvolverFFT::out() const
{
    return output;
}
void ConvolverFFT::PrepareToPlay (double /*sampleRate*/, int framesPerBuffer)
{
    PrepareBuffers (framesPerBuffer);
    CopyIRtoWorkspaceAndTransform();
}

std::vector<Source *> const & ConvolverFFT::children()
{
    return children_;
}

void ConvolverFFT::PrepareBuffers (int blockSize)
{
    output.resize (blockSize); // m
    const auto largestConvolutionPossible = blockSize + impulseResponse.size() - 1; // L = m + n - 1
    ringBuffer.assign (largestConvolutionPossible, 0);
    writeLocation = 0;

    // Determine size of workspaces.
    // Find the smallest power of 2,
    // N,
    // greater than or equal to
    // the largest possible convolution,
    // m + n - 1.
    int N = largestConvolutionPossible;
    if (!isPowerOf2 (N))
    {
        const int power = static_cast<int> (std::ceil (std::log2 (N)));
        assert (power >=0 && power <= 30); // (int max is 2^31 - 1)
        N = static_cast<int> (1u << power); // N = 2 ^ power
    }
    // If both input blockSize is 1 and IR size is 1, convolution size will be 1:
    // L = m + n - 1 = 1
    // The output is simple scalar multiplication:
    // output[0] = input[0] * IR[0].
    // Ooura's rdft() needs an FFT size that is a power of 2 greater than or equal to 2,
    // so we increase the size to 2 (from 1) if needed.
    N = std::max (N, 2);
    assert (isPowerOf2 (N) && N >= 2); // required for Ooura's rdft()

    // size workspaces
    X.resize  (N);
    H.resize  (N);

    // Ooura's tables for a larger FFT also serve smaller ones, so ip and w
    // only grow, and rdft() rebuilds the tables itself when N grows past them.
    // On the first call, resize fills ip with zeros, and ip[0] == 0 makes
    // rdft() build them.
    const auto ipSize = static_cast<std::size_t> (std::ceil (std::sqrt (N/2)) + 2);
    if (ip.size() < ipSize)
    {
        ip.resize (ipSize);
    }
    if (w.size() < N/2)
    {
        w.resize (N/2);
    }
}

void ConvolverFFT::CopyIRtoWorkspaceAndTransform ()
{
    // copy IR to workspace
    assert (impulseResponse.size() > 0);
    for (int i = 0; i < impulseResponse.size(); ++i)
    {
        H[i] = impulseResponse[i];
    }
    // zero-out region after IR
    for (int i = impulseResponse.size(); i < H.size(); ++i)
    {
        H[i] = 0;
    }
    assert (H.size() >= output.size() + impulseResponse.size() - 1);
    assert (isPowerOf2 (H.size()));
    // transform IR
    const int FORWARD = 1;
    // execute fft (without normalization)
    rdft (H.size(), FORWARD, H.data(), ip.data(), w.data());
}

} // namespace lst
