
// #define NDEBUG

#include <iostream>
#include <cstddef>
#include <memory>

#include "Source.hpp"
#include "MonoToStereo.hpp"
#include "AudioPlayer.hpp"
#include "Constant.hpp"
#include "ConstantRef.hpp"
#include "LowpassFilter.hpp
#include "LowpassFilterRef.hpp"

int main()
{
    std::cout << "\t\nreturning vector vs. vector ref\n" << std::endl;
    const size_t framesPerBuffer = 256;
    const double sampleRate = 96000;
    const double cutoff = 5000;
    const double gain = 1;
    const int buffers = 1e7;
    const double value = 5;
    
    SharedSource constant = std::make_shared<Constant>(value);
    SharedSourceRef constantRef = std::make_shared<ConstantRef>(value);
    
    SharedLowpass LPF = std::make_shared<LowpassFilter>(cutoff,gain,constant);
    SharedLowpassRef LPFref = std::make_shared<LowpassFilterRef>(cutoff,gain,constantRef);

    LPF->PrepareToPlay(sampleRate, framesPerBuffer);
    LPFref->PrepareToPlay(sampleRate, framesPerBuffer);
    
    std::chrono::time_point<std::chrono::system_clock> start, end;

    {
        start = std::chrono::system_clock::now();
        for (int b = 0; b < buffers; ++b)
        {
            const auto buffer = LPF->out(b*framesPerBuffer);
        }
        end = std::chrono::system_clock::now();
        std::chrono::duration<double> elapsed_seconds = end-start;
        std::cout << "LPF (buffers per second): " << buffers/elapsed_seconds.count() << std::endl;
    }
    {
        start = std::chrono::system_clock::now();
        for (int b = 0; b < buffers; ++b)
        {
            const auto buffer = LPFref->out(b*framesPerBuffer);
        }
        end = std::chrono::system_clock::now();
        std::chrono::duration<double> elapsed_seconds = end-start;
        std::cout << "LPFref (buffers per second): " << buffers/elapsed_seconds.count() << std::endl;
    }
    return 0;
}
