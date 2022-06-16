
#ifndef BufferConcatenator_Tests_hpp
#define BufferConcatenator_Tests_hpp

#include <sampling/LookupTable.hpp>
#include <sampling/table lookup/TabPlay.hpp>
#include <multichannel/BufferConcatenator.hpp>
#include <GraphManager.hpp>
#include "../helper_functions.hpp"

void TestBufferConcatenator (TestLog & log, const double threshold)
{
    constexpr double sampleRate = 3; // arbitrary choice

    const auto A = std::vector<double> {1, 2, 3, 4, 5};
    const auto B = std::vector<double> {6, 7, 8, 9, 10};
    const auto C = std::vector<double> {11, 12, 13, 14, 15};

    auto AB = std::vector<double>{};
    auto ABC = std::vector<double>{};

    AB.reserve (A.size() + B.size());
    AB.insert (AB.end(), A.begin(), A.end());
    AB.insert (AB.end(), B.begin(), B.end());

    ABC.reserve (AB.size() + C.size());
    ABC.insert (ABC.end(), AB.begin(), AB.end());
    ABC.insert (ABC.end(), C.begin(), C.end());

    const size_t framesPerBuffer = A.size();

    lst::LookupTable tableA {A, lst::InterpolationStrategy::linear};
    lst::LookupTable tableB {B, lst::InterpolationStrategy::linear};
    lst::LookupTable tableC {C, lst::InterpolationStrategy::linear};

    lst::TabPlay tabPlayA {tableA, false};
    lst::TabPlay tabPlayB {tableB, false};
    lst::TabPlay tabPlayC {tableC, false};

    {
        lst::BufferConcatenator bufferConcatenator {{&tabPlayA}};

        lst::GraphManager graphManager {bufferConcatenator};
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
        log.Record (areEqual (graphManager.out(), A, threshold), "BufferConcatenator - one channel combined");
    }
    {
        lst::BufferConcatenator bufferConcatenator {{&tabPlayA, &tabPlayB}};

        lst::GraphManager graphManager {bufferConcatenator};
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
        log.Record (areEqual (graphManager.out(), AB, threshold), "BufferConcatenator - two channels combined");
    }
    {
        lst::BufferConcatenator bufferConcatenator {{&tabPlayA, &tabPlayB, &tabPlayC}};

        lst::GraphManager graphManager {bufferConcatenator};
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
        log.Record (areEqual (graphManager.out(), ABC, threshold), "BufferConcatenator - three channels combined");
    }
}

#endif
