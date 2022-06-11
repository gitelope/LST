
#include "helper_functions.hpp"

// test floating-point vectors for equality by comparing difference
// to a threshold.
bool areEqual (std::vector<double> const & a,
              std::vector<double> const & b,
              const double threshold)
{
    assert (a.size() == b.size());

    bool equality = true;
    for (std::size_t i =0; i < a.size(); ++i)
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
