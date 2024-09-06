
#include <cassert>

#include "helper_functions.hpp"

// test Buffers for equality by comparing difference
// to a threshold.
bool areEqual (Buffer const & a,
               Buffer const & b,
               const double threshold)
{
    assert (a.size() == b.size());

    bool equality = true;
    for (int i = 0; i < a.size(); ++i)
    {
        if (std::abs (a[i] - b[i]) > threshold) equality = false;
    }
    return equality;
}

// If elements to compare is greater than the size of one of the vectors,
// function will compare as many elements as possible.
bool areEqual (Buffer const & a,
               Buffer const & b,
               int elementsToCompare,
               const double threshold)
{

    const auto limit = std::min (elementsToCompare, std::min (a.size(), b.size()));
    bool equality = true;
    for (int i = 0; i < limit; ++i)
    {
        if (std::abs (a[i] - b[i]) > threshold) equality = false;
    }
    return equality;
}

bool areEqual (const double a,
               const double b,
               const double threshold)
{

    if (std::abs (a - b) > threshold) return false;
    else return true;
}

void PrintBuffer (Buffer const & b)
{
    for (auto const & element : b) std::cout << element << " ";
    std::cout << std::endl;
}
