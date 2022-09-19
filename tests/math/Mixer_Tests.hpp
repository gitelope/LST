
#ifndef Mixer_Tests_hpp
#define Mixer_Tests_hpp

#include <math/Mixer.hpp>
#include <sampling/LookupTable.hpp>
#include <sampling/table lookup/TabPlay.hpp>
#include <GraphManager.hpp>
#include <list>
#include "../helper_functions.hpp"

void TestMixer (TestLog & log, const double threshold)
{
    using namespace lst;
    {
        const double masterGain = 1;
        const auto gains = std::vector<double>{2,3,4};
        const auto inputs = std::vector<std::vector<double>>
        {
            {1,2,3,4},
            {5,6,7,8},
            {9,10,11,12}
        };

        const auto correctOutput = std::vector<double>{53,62,71,80};

        const double sampleRate = 1; // arbitrary choice
        const size_t framesPerBuffer = 4;

        Mixer mixer(masterGain);

        // add inputs
        std::list<LookupTable> wavetables;
        std::list<TabPlay> players;
        for (size_t i = 0; i < inputs.size(); i++)
        {
            wavetables.emplace_back(inputs[i], InterpolationStrategy::linear);
            players.emplace_back(wavetables.back(),false);
            mixer.AddSource(players.back(),gains[i]);
        }

        GraphManager graphManager(mixer);
        graphManager.PrepareToPlay(sampleRate,framesPerBuffer);

        const auto output = graphManager.out();
        log.Record(areEqual(output, correctOutput, threshold),"Mixer - full block");
    }
    {
        const double masterGain = 2;
        const auto gains = std::vector<double>{3,4};
        const LookupTable table
        {
            std::vector<double>{1,2,3,4,5,6,7,8,9,10,11},
            InterpolationStrategy::linear
        };
        const size_t blockSize = 8;
        const size_t partialBlockSize = 3;

        TabPlay player {table, false};
        Mixer mixer {masterGain};
        mixer.AddSource (player, gains[0]);
        mixer.AddSource (player, gains[1]);
        GraphManager graphManager {mixer};

        graphManager.PrepareToPlay (0, blockSize);

        // result is 2 * (3n + 4n) = 14n
        log.Record (areEqual (graphManager.out (1, partialBlockSize), // partial block
                              {14,28,42},
                              partialBlockSize,
                              threshold)
                    &&
                    areEqual (graphManager.out (), // full block
                              {56,70,84,98,112,126,140,154},
                              threshold),
                    "Mixer - partial block, full block");
    }
}

#endif
