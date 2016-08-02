
#include "ConvolverFFT.hpp"
#include <cmath>
#include <cassert>
#include <iostream>
#include "ooura_sg_fast.h"

ConvolverFFT::ConvolverFFT(std::vector<double> const & impulseResponse,
                                 SharedSource & signal)
:inputSignal(signal),
impulseResponse(impulseResponse),
ip(1),
alreadyVisited(false),
prepared(false),
sampleRate(0),
framesPerBuffer(0)
{
    assert(impulseResponse.size() > 0);
    assert(inputSignal != nullptr);
    // could have a size of 0 if IR has length 1
    extra.resize(impulseResponse.size() - 1);
    
    ip[0] = 0; // only have to do once
}

std::vector<double> ConvolverFFT::out( unsigned long long int time )
{
    if(!alreadyVisited)
    {
        alreadyVisited = true;
        prepared = false;
        assert(framesPerBuffer > 0); // m
        assert(impulseResponse.size() > 0); // n
        assert(inputSignal != nullptr);
        const size_t N = framesPerBuffer + impulseResponse.size() - 1;
        //assert(N % 2 == 0); // even length
        assert(X.size() >= N);
        assert(H.size() >= N);
        assert(isPowerOf2( static_cast<int>(X.size()) ));
        assert(isPowerOf2( static_cast<int>(H.size()) ));
        assert(X.size() == H.size());
        
        
        // get buffer from input signal
        auto const & input = inputSignal->out( time );
        assert(input.size() == framesPerBuffer);
        assert(output.size() == framesPerBuffer);
        
        // copy input to workspace
        // shouldn't ever need to resize() here.
        for(size_t i = 0; i < input.size(); ++i)
        {
            X[i] = input[i];
        }
        // ...and append with zeros.
        for(size_t i = input.size(); i < X.size(); ++i)
        {
            X[i] = 0;
        }

        // transform input
        const int FORWARD = 1;
        // execute fft (without normalization)
        rdft(static_cast<int>(X.size()), FORWARD, X.data(), ip.data(), w.data());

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
        for(size_t i = 1; i < X.size()/2; ++i)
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
        rdft(static_cast<int>(X.size()), BACKWARD, X.data(), ip.data(), w.data());

        // shift extra region from last buffer over into output
        
        if(output.size() >= extra.size()){
            for(std::size_t i = 0; i < extra.size(); ++i){
                // copy all of extra to output
                output[i] = extra[i];
                // zero out extra in the process
                extra[i] = 0;
            }
            // zero out the rest (if any) of the output buffer
            for(std::size_t i = extra.size(); i < output.size(); ++i){
                output[i] = 0;
            }
        }
        else if(output.size() < extra.size()){
            // copy over as many elements from extra as there
            // are in output
            for(std::size_t i = 0; i < output.size(); ++i){
                output[i] = extra[i];
            }
            // copy over remaining elements from the end of
            // extra to the beginning of extra
            for(std::size_t i = output.size(); i < extra.size(); ++i){
                extra[i-output.size()] = extra[i];
            }
            // zero out part of extra that was not written to
            for(std::size_t i = extra.size() - output.size(); i < extra.size(); ++i){
                extra[i] = 0;
            }
        }

        // add (don't overwrite) to output/extra
        for(size_t i = 0; i < output.size(); ++i)
        {
            output[i] += X[i];
        }
        for(size_t i = output.size(); i < N; ++i)
        {
            extra[i-output.size()] += X[i];
        }
    }
    return output;
}
void ConvolverFFT::ResetVisitedStatus()
{
    if(alreadyVisited)
    {
        alreadyVisited = false;
        inputSignal->ResetVisitedStatus();
    }
}
void ConvolverFFT::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    if(!prepared || sampleRate != this->sampleRate || framesPerBuffer != output.size())
    {
        alreadyVisited = false;
        prepared = true;
        this->sampleRate = sampleRate;
        this->framesPerBuffer = framesPerBuffer;

        // is this necessary? efficient?
        for(auto & eachSample :  extra) eachSample = 0;
        output.resize(framesPerBuffer);

        assert(impulseResponse.size() > 0);
        
        ResizeVectors();

        assert(inputSignal != nullptr);
        inputSignal->PrepareToPlay(sampleRate, framesPerBuffer);
        
        CopyIRtoWorkspaceAndTransform();
    }
}
void ConvolverFFT::ResizeVectors(){
    const size_t m = framesPerBuffer;
    //assert(m % 2 == 0);
    const size_t n = impulseResponse.size();
    //assert(n % 2 == 1); // IR should be of odd length
    size_t N = m + n - 1;

    if (!isPowerOf2( static_cast<int>(N) ))
    {
        const int power = ceil(log2(N));
        N = round(pow(2,power));
    }
    
    assert( isPowerOf2( static_cast<int>(N) ) );

    X.resize(N);
    H.resize(N);
    ip.resize( static_cast<int>( ceil(sqrt(N/2)) + 2 ) );
    w.resize(N/2);

    // grow if necessary. never shrink so as not to lose history.
    if(extra.size() < N - framesPerBuffer) extra.resize(N - framesPerBuffer);
}

// ** maybe better to avoid this copying **
void ConvolverFFT::AddNewImpulseResponse(std::vector<double> const & newImpulseResponse)
{
    impulseResponse = newImpulseResponse;
    assert(impulseResponse.size() > 0);
    ResizeVectors();
    if(framesPerBuffer > 0) CopyIRtoWorkspaceAndTransform();
}
void ConvolverFFT::AddNewSource(SharedSource const & newSource)
{
    inputSignal = newSource;
}
void ConvolverFFT::CopyIRtoWorkspaceAndTransform(){
    // copy IR to workspace
    assert(impulseResponse.size() > 0);
    for(size_t i = 0; i < impulseResponse.size(); ++i)
    {
        H[i] = impulseResponse[i];
    }
    // zero-out region after IR
    for(size_t i = impulseResponse.size(); i < H.size(); ++i)
    {
        H[i] = 0;
    }
    assert(H.size() >= framesPerBuffer + impulseResponse.size() - 1);
    assert(isPowerOf2( static_cast<int>(H.size()) ));
    // transform IR
    const int FORWARD = 1;
    // execute fft (without normalization)
    rdft(static_cast<int>(H.size()), FORWARD, H.data(), ip.data(), w.data());
}
bool ConvolverFFT::hasSameSource(SharedSource const & source) const{
    return source == inputSignal;
}
