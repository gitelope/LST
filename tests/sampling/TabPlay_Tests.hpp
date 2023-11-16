
#ifndef TabPlay_Tests_hpp
#define TabPlay_Tests_hpp

#include <sampling/LookupTable.hpp>
#include <sampling/table lookup/TabPlay.hpp>
#include <GraphManager.hpp>
#include "../helper_functions.hpp"
#include <cassert>

void TestTabPlay (TestLog & log, const double threshold)
{
    using namespace lst;

    auto a = std::vector<double>{1,2,3,4};
    
    const double sampleRate = 1; // arbitrary choice
    const size_t framesPerBuffer = a.size();
    
    LookupTable table(a, InterpolationStrategy::linear);
    
    {
        //one shot (so zeros after table runs out)
        const auto correctOutput = std::vector<double>{1,2,3,4,0,0,0,0};
        const bool repeat = false; //one shot
        TabPlay tabPlay(table,repeat);

        GraphManager graphManager(tabPlay);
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
        TabPlay tabPlay(table,repeat);
        
        GraphManager graphManager(tabPlay);
        graphManager.PrepareToPlay(sampleRate,framesPerBuffer);

        auto output = graphManager.out();
        const auto output2 = graphManager.out();

        output.insert(output.end(), output2.begin(), output2.end());
        
        log.Record(areEqual(output, correctOutput, threshold), "TabPlay - test looping");
    }
    {
        // looping. plays twice.
        const std::vector<double> correctOutput1 {1,2,3};
        const std::vector<double> correctOutput2 {4,1,2,3,4};
        const auto partialBlockSize = correctOutput1.size();
        const auto blockSize = correctOutput2.size();
        assert (partialBlockSize + blockSize == 2 * a.size());

        TabPlay tabPlay {table, true /*looping on*/};
        GraphManager gm {tabPlay};

        gm.PrepareToPlay (sampleRate, blockSize);

        log.Record (areEqual (gm.out (1, partialBlockSize), // partial block
                              correctOutput1,
                              partialBlockSize, threshold)
                    &&
                    areEqual (gm.out(), // full block
                              correctOutput2,
                              threshold),

                    "TabPlay - partial block, full block");
    }
}

#endif
