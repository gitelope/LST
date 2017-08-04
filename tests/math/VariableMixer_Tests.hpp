
#ifndef VariableMixer_Tests_h
#define VariableMixer_Tests_h

#include "VariableMixer.h"
#include "LookupTable.hpp"
#include "TabPlay.h"
#include "GraphManager.hpp"
#include <list>

void TestVariableMixer(TestLog & log)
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
    
    VariableMixer mixer;
    
    // add inputs

    // lists chosen because list::emplace_back
    // will not invalidate iterators like
    // vector::emplace_back.
    // random access not needed.
    auto gainTables = std::list<LookupTable>();
    auto gainPlayers = std::list<TabPlay>();
    auto signalTables = std::list<LookupTable>();
    auto signalPlayers = std::list<TabPlay>();
    for (size_t i = 0; i < inputs.size(); i++)
    {
        gainTables.emplace_back(gains[i]);
        gainPlayers.emplace_back(&gainTables.back(),false);
        
        signalTables.emplace_back(inputs[i]);
        signalPlayers.emplace_back(&signalTables.back(),false);

        mixer.AddSource(&signalPlayers.back(), &gainPlayers.back());
    }

    GraphManager graphManager(&mixer);
    graphManager.PrepareToPlay(sampleRate,framesPerBuffer);

    const auto output = graphManager.out();

    log.Record(areEqual(output, correctOutput, THRESHOLD),"VariableMixer");
}

#endif
