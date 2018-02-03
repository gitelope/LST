
// #define NDEBUG

#include <iostream>
#include <cstddef>
#include <memory>

#include "lst/Source.hpp"
#include "lst/WhiteNoise.hpp"
#include "lst/LookupTable.hpp"
#include "lst/LookupOscillator.hpp"
#include "lst/Constant.hpp"
#include "lst/Add.hpp"
#include "lst/VariableLowpassFilter.hpp"
#include "lst/LowpassFilter.hpp"
#include "lst/MonoToStereo.hpp"
#include "lst/AudioPlayer.hpp"
#include "lst/GraphManager.hpp"

int main()
{
    std::cout << "\t\nlow-pass filter performance comparison\n" << std::endl;
    const int sampleRate = 96000, framesPerBuffer = 256;
    const double cutoff = 1000;
    const int buffers = 5000000;
    const double gain = 1;

    // input
    lst::Constant input(5);
    
    // cutoff for VLPF
    lst::Constant cutoffStream(cutoff);

    lst::LowpassFilter staticFilter(cutoff, gain, input);
    lst::VariableLowpassFilter variableFilter(cutoffStream, gain, input);

    lst::GraphManager lpfManager(staticFilter);
    lpfManager.PrepareToPlay(sampleRate, framesPerBuffer);

    lst::GraphManager vlpfManager(variableFilter);
    vlpfManager.PrepareToPlay(sampleRate, framesPerBuffer);
    {
        std::chrono::time_point<std::chrono::system_clock> start, end;
        start = std::chrono::system_clock::now();
        for (int buffer = 0; buffer < buffers; ++buffer)
        {
            auto const & out = lpfManager.out();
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
            auto const & out = vlpfManager.out();
        }
        end = std::chrono::system_clock::now();
        
        std::chrono::duration<double> elapsed_seconds = end-start;
        std::cout << "elapsed time for variable filters: " << elapsed_seconds.count() << "s\n" << std::endl;
    }
    

    return 0;
}
