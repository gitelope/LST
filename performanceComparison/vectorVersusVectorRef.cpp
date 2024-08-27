
#define NDEBUG

#include <iostream>
#include <cstddef>
#include <memory>

#include <Source.hpp>
#include <multichannel/MonoToStereo.hpp>
#include <io/AudioPlayer.hpp>
#include <math/Constant.hpp>
#include "ConstantRef.hpp"
#include <filters/LowpassFilter.hpp>
#include "LowpassFilterRef.hpp"

// This may no longer be a fair comparison since LowpassFilter may have changed
// and LowpassFilterRef has not.

int main()
{
    std::cout << "\t\nreturning vector vs. vector ref\n" << std::endl;
    const size_t framesPerBuffer = 256;
    const double sampleRate = 96000;
    const double cutoff = 5000;
    const double gain = 1;
    const int buffers = 1e7;
    const double value = 5;

    lst::Constant constant(value);
    ConstantRef constantRef(value);

    lst::LowpassFilter LPF(cutoff,gain,constant);
    LowpassFilterRef LPFref(cutoff,gain,constantRef);

    constant.PrepareToPlay(sampleRate, framesPerBuffer);
    LPF.PrepareToPlay(sampleRate, framesPerBuffer);
    LPFref.PrepareToPlay(sampleRate, framesPerBuffer);

    std::chrono::time_point<std::chrono::system_clock> start, end;

    {
        start = std::chrono::system_clock::now();
        for (int b = 0; b < buffers; ++b)
        {
            // no GraphManager actually needed since child is a Constant
            // and is always ready. Constant::Render(ull) is a no-op.
            LPF.Render (0,framesPerBuffer);
            const auto buffer = LPF.out();
        }
        end = std::chrono::system_clock::now();
        std::chrono::duration<double> elapsed_seconds = end-start;
        std::cout << "LPF (buffers per second): " << buffers/elapsed_seconds.count() << std::endl;
    }
    {
        start = std::chrono::system_clock::now();
        for (int b = 0; b < buffers; ++b)
        {
            // uses old system which does not use a GraphManager.
            const auto buffer = LPFref.out (static_cast<long long>(static_cast<size_t>(b) * framesPerBuffer));
        }
        end = std::chrono::system_clock::now();
        std::chrono::duration<double> elapsed_seconds = end-start;
        std::cout << "LPFref (buffers per second): " << buffers/elapsed_seconds.count() << std::endl;
    }
    return 0;
}
