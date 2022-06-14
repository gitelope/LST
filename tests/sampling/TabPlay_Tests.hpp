
#ifndef TabPlay_Tests_hpp
#define TabPlay_Tests_hpp

#include <sampling/LookupTable.hpp>
#include <sampling/table lookup/TabPlay.hpp>
#include <GraphManager.hpp>
#include "../helper_functions.hpp"

void TestTabPlay (TestLog & log, const double threshold)
{
    auto a = std::vector<double>{1,2,3,4};
    
    const double sampleRate = 1; // arbitrary choice
    const size_t framesPerBuffer = a.size();
    
    lst::LookupTable table(a, lst::InterpolationStrategy::linear);
    
    {
        //one shot (so zeros after table runs out)
        const auto correctOutput = std::vector<double>{1,2,3,4,0,0,0,0};
        const bool repeat = false; //one shot
        lst::TabPlay tabPlay(table,repeat);

        lst::GraphManager graphManager(tabPlay);
        graphManager.PrepareToPlay(sampleRate,framesPerBuffer);

        auto output = graphManager.out();
        const auto output2 = graphManager.out();

        output.insert(output.end(), output2.begin(), output2.end());

        log.Record(areEqual(output, correctOutput, threshold), "TabPlay - output silence after table runs out");
    }
    {
        //looping so plays twice
        const auto correctOutput = std::vector<double>{1,2,3,4,1,2,3,4};
        const bool repeat = true; // looping on
        lst::TabPlay tabPlay(table,repeat);
        
        lst::GraphManager graphManager(tabPlay);
        graphManager.PrepareToPlay(sampleRate,framesPerBuffer);

        auto output = graphManager.out();
        const auto output2 = graphManager.out();

        output.insert(output.end(), output2.begin(), output2.end());
        
        log.Record(areEqual(output, correctOutput, threshold), "TabPlay - test looping");
    }
}

#endif
