
// #define NDEBUG

#include <iostream>
#include <cstddef>
#include <memory>

#include "Source.hpp"
#include "WhiteNoise.h"
#include "WritableTable.h"
#include "WaveformGenerator.h"
#include "LookupOscillator.h"
#include "Constant.h"
#include "Add.h"
#include "VariableLowpassFilter.h"
#include "LowpassFilter.h"
#include "MonoToStereo.h"
#include "Audio.h"
#include "WhiteNoise.h"

int main()
{
    std::cout << "\t\nlow-pass filter performance comparison\n" << std::endl;
    const int sampleRate = 96000, framesPerBuffer = 256;
    const double cutoff = 1000;
    const int buffers = 5000000;
    const double gain = 1;

    // input
    SharedSource input = std::make_shared<Constant>(5);
    
    // cutoff for VLPF
    SharedSource cutoffStream = std::make_shared<Constant>(cutoff);

    auto staticFilter = LowpassFilter( cutoff, gain, input);
    auto variableFilter = VariableLowpassFilter( cutoffStream, gain, input);
    
    staticFilter.PrepareToPlay(sampleRate, framesPerBuffer);
    variableFilter.PrepareToPlay(sampleRate, framesPerBuffer);
    {
        std::chrono::time_point<std::chrono::system_clock> start, end;
        start = std::chrono::system_clock::now();
        for (int buffer = 0; buffer < buffers; ++buffer)
        {
            auto const & out = staticFilter.out(buffer * framesPerBuffer);
        }
        end = std::chrono::system_clock::now();
        
        std::chrono::duration<double> elapsed_seconds = end-start;
        std::cout << "elapsed time for static filter: " << elapsed_seconds.count() << "s\n" << std::endl;
    }
    {
        std::chrono::time_point<std::chrono::system_clock> start, end;
        start = std::chrono::system_clock::now();
        for (int buffer = 0; buffer < buffers; ++buffer)
        {
            auto const & out = variableFilter.out(buffer * framesPerBuffer);
        }
        end = std::chrono::system_clock::now();
        
        std::chrono::duration<double> elapsed_seconds = end-start;
        std::cout << "elapsed time for variable filters: " << elapsed_seconds.count() << "s\n" << std::endl;
    }
    

    return 0;
}
