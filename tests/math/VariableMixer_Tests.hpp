
#ifndef VariableMixer_Tests_h
#define VariableMixer_Tests_h

#include <math/VariableMixer.hpp>
#include <sampling/LookupTable.hpp>
#include <sampling/table lookup/TabPlay.hpp>
#include <GraphManager.hpp>
#include <list>
#include "../helper_functions.hpp"
#include <cassert>

void TestVariableMixer (TestLog & log, const double threshold)
{
    using namespace lst;
    {
        const auto gains = std::vector<std::vector<double>>
        {
            {1,2,3,4},
            {2,4,6,8},
            {1,3,5,7}
        };
        const auto inputs = std::vector<std::vector<double>>
        {
            {1,2,3,4},
            {5,6,7,8},
            {9,10,11,12}
        };
        //   1   4   9  16
        //+ 10  24  42  64
        //+  9  30  55  84
        //= 20  58 106 164
        const auto correctOutput = std::vector<double>{20,58,106,164};

        const double sampleRate = 1; // arbitrary choice
        const size_t framesPerBuffer = 4;

        Constant masterGain(1);
        VariableMixer mixer(masterGain);

        // add inputs

        // lists chosen because list::emplace_back
        // will not invalidate iterators like
        // vector::emplace_back.
        // random access not needed.
        std::list<LookupTable> gainTables;
        std::list<TabPlay> gainPlayers;
        std::list<LookupTable> signalTables;
        std::list<TabPlay> signalPlayers;

        for (size_t i = 0; i < inputs.size(); i++)
        {
            gainTables.emplace_back(gains[i], InterpolationStrategy::linear);
            gainPlayers.emplace_back(gainTables.back(),false);

            signalTables.emplace_back(inputs[i], InterpolationStrategy::linear);
            signalPlayers.emplace_back(signalTables.back(),false);

            mixer.AddSource(signalPlayers.back(), gainPlayers.back());
        }

        GraphManager graphManager(mixer);
        graphManager.PrepareToPlay(sampleRate,framesPerBuffer);

        const auto output = graphManager.out();

        log.Record(areEqual(output, correctOutput, threshold),"VariableMixer - full block");
    }
    {
        const size_t blockSize = 8;
        const size_t partialBlockSize = 3;
        LookupTable table
        {
            std::vector<double>{1,2,3,4,5,6,7,8,9,10,11},
            InterpolationStrategy::linear
        };
        assert (table.size() == blockSize + partialBlockSize);

        TabPlay tabPlayer {table, false};
        VariableMixer mixer {tabPlayer}; // master gain
        mixer.AddSource (tabPlayer, tabPlayer); // source, gain
        mixer.AddSource (tabPlayer, tabPlayer); // source, gain
        GraphManager graphManager {mixer};

        graphManager.PrepareToPlay (0, blockSize);

        // result is 2*n^3
        log.Record (areEqual (graphManager.out (1, partialBlockSize), // partial block
                              {2,16,54},
                              partialBlockSize,
                              threshold)
                    &&
                    areEqual (graphManager.out (), // full block
                              {128,250,432,686,1024,1458,2000,2662},
                              threshold),
                    "VariableMixer - partial block, full block");
    }
}

#endif
