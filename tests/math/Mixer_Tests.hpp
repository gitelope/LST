// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef Mixer_Tests_hpp
#define Mixer_Tests_hpp

#include "../helper_functions.hpp"
#include <LST/GraphManager.hpp>
#include <LST/math/Mixer.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/TabPlay.hpp>
#include <cassert>
#include <list>

void TestMixer (TestLog & log, const double threshold)
{
    
    {
        const double masterGain = 1;
        const Buffer gains {2,3,4};
        const auto inputs = std::vector<Buffer>
        {
            {1,2,3,4},
            {5,6,7,8},
            {9,10,11,12}
        };

        const Buffer correctOutput {53,62,71,80};

        const double sampleRate = 1; // arbitrary choice
        const int framesPerBuffer = 4;

        Mixer mixer(masterGain);

        // add inputs
        std::list<LookupTable> wavetables;
        std::list<TabPlay> players;

        assert (gains.size() == static_cast<int>(inputs.size()));
        for (int i = 0; i < gains.size(); i++)
        {
            const auto i_size = static_cast<std::size_t> (i);
            wavetables.emplace_back (inputs[i_size], InterpolationStrategy::linear);
            players.emplace_back (wavetables.back(),false);
            mixer.AddSource (players.back(), gains[i]);
        }

        GraphManager graphManager(mixer);
        graphManager.PrepareToPlay(sampleRate,framesPerBuffer);

        log.Record(areEqual(graphManager.out(), correctOutput, threshold),"Mixer - full block");
    }
    {
        const double masterGain = 2;
        const Buffer gains {3,4};
        const LookupTable table
        {
            Buffer {1,2,3,4,5,6,7,8,9,10,11},
            InterpolationStrategy::linear
        };
        const int blockSize = 8;
        const int partialBlockSize = 3;

        TabPlay player {table, false};
        Mixer mixer {masterGain};
        mixer.AddSource (player, gains[0]);
        mixer.AddSource (player, gains[1]);
        GraphManager graphManager {mixer};

        graphManager.PrepareToPlay (1, blockSize);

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
