// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include "helper_functions.hpp"
#include <algorithm>
#include <cassert>
#include <cmath>

// test Buffers for equality by comparing difference
// to a threshold.
bool areEqual (Buffer const & a,
               Buffer const & b,
               const double threshold)
{
    assert (a.size() == b.size());

    for (int i = 0; i < a.size(); ++i)
        if (std::abs (a[i] - b[i]) > threshold)
            return false;
    return true;
}

// If elements to compare is greater than the size of one of the vectors,
// function will compare as many elements as possible.
bool areEqual (Buffer const & a,
               Buffer const & b,
               int elementsToCompare,
               const double threshold)
{
    const auto limit = std::min (elementsToCompare, std::min (a.size(), b.size()));
    for (int i = 0; i < limit; ++i)
        if (std::abs (a[i] - b[i]) > threshold)
            return false;

    return true;
}

bool areEqual (const double a,
               const double b,
               const double threshold)
{
    return std::abs (a - b) <= threshold;
}

bool areEqual (std::vector<Buffer> const & A, std::vector<Buffer> const & B, double threshold)
{
    assert (A.size() == B.size());
    for (std::size_t i = 0; i < A.size(); ++i)
        if (! areEqual (A[i], B[i], threshold))
            return false;

    return true;
}

void PrintBuffer (Buffer const & b)
{
    for (auto const & element : b) std::cout << element << " ";
    std::cout << std::endl;
}
