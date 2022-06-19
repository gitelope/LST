
#ifndef helper_functions_hpp
#define helper_functions_hpp

#include <vector>
#include <iostream>

bool areEqual (double a, double b, double threshold);

bool areEqual (std::vector<double> const & a, std::vector<double> const & b, double threshold);
bool areEqual (std::vector<double> const & a, std::vector<double> const & b, size_t elementsToCompare, double threshold);

template <typename T>
void PrintVector (std::vector<T> const & v)
{
    for (auto const & element : v) std::cout << element << " ";
    std::cout << std::endl;
}

#endif
