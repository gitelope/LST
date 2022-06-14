
#include <vector>
#include <cmath>
#include <random>
#include <chrono>
#include <iostream>
#include <sampling/LookupTable.hpp>

int main (int argc, const char * argv[])
{
    const unsigned N = 1e8;

    const size_t tableSize = 1024;

    std::random_device rd;  //Will be used to obtain a seed for the random number engine
    std::mt19937 twister(rd()); //Standard mersenne_twister_engine seeded with rd()

    {
        // sin() function call
        // generate a series of N angles to be passed as args to sin()
        // (wrapped or unwrapped? try wrapped first.)
        auto angles = std::vector<double>(N);
        std::uniform_real_distribution<> uniform_0_to_2pi(0, 2. * M_PI);
        for(size_t n = 0;  n < N; ++n)
        {
            angles[n] = uniform_0_to_2pi(twister);
        }

        auto result = std::vector<double>(N);
        // benchmark this section
        auto start = std::chrono::steady_clock::now();
        for(size_t n = 0;  n < N; ++n)
        {
            result[n] = sin(angles[n]);
        }
        auto end = std::chrono::steady_clock::now();
        auto diff = end - start;
        std::cout << "call to sine(): " << std::chrono::duration <double, std::milli> (diff).count()/1000. << " s" << std::endl;
        std::cout << result[N-1] << " (so optimizer doesn't ruin the benchmark)"  << std::endl; // so optimizer doesn't ruin the benchmark
    }

    // table lookup
    auto interpolationStrategies = std::vector<lst::InterpolationStrategy>
    {
        lst::InterpolationStrategy::linear,
        lst::InterpolationStrategy::hermite
    };
    for(auto const & strategy : interpolationStrategies)
    {
        // construct sine lookup table
        const double twoPi = 2. * M_PI;
        auto waveTable = std::vector<double>(tableSize);
        for(size_t n = 0;  n < tableSize; ++n)
        {
            waveTable[n] = sin(twoPi * n/tableSize);
        }
        auto lookupTable = lst::LookupTable(waveTable,strategy);

        auto phase = std::vector<double>(N);
        std::uniform_real_distribution<> uniform_0_to_1(0.,1.);
        for(size_t n = 0;  n < N; ++n)
        {
            phase[n] = uniform_0_to_1(twister);
        }

        auto result = std::vector<double>(N);
        // benchmark this section
        auto start = std::chrono::steady_clock::now();
        for(size_t n = 0;  n < N; ++n)
        {
            // phase should be [0, 1)
            result[n] = lookupTable.amplitudeViaPhase(phase[n]);
        }
        auto end = std::chrono::steady_clock::now();
        auto diff = end - start;
        std::cout << "table lookup (" << (strategy == lst::InterpolationStrategy::linear?"linear":"hermite") << "): " << std::chrono::duration <double, std::milli> (diff).count()/1000. << " s" << std::endl;
    }

    return 0;
}
