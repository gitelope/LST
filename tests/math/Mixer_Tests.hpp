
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
    
    lst::Mixer mixer(masterGain);
    
    // add inputs
    std::list<lst::LookupTable> wavetables;
    std::list<lst::TabPlay> players;
    for (size_t i = 0; i < inputs.size(); i++)
    {
        wavetables.emplace_back(inputs[i], lst::InterpolationStrategy::linear);
        players.emplace_back(wavetables.back(),false);
        mixer.AddSource(players.back(),gains[i]);
    }

    lst::GraphManager graphManager(mixer);
    graphManager.PrepareToPlay(sampleRate,framesPerBuffer);

    const auto output = graphManager.out();
    log.Record(areEqual(output, correctOutput, threshold),"Mixer");
}

#endif
