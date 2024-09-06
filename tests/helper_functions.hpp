
#ifndef helper_functions_hpp
#define helper_functions_hpp

// #include <vector>

#include <iostream>
#include "Buffer.hpp"

bool areEqual (double a, double b, double threshold);

bool areEqual (lst::Buffer const & a, lst::Buffer const & b, double threshold);
bool areEqual (lst::Buffer const & a, lst::Buffer const & b, int elementsToCompare, double threshold);

/*
template <typename T>
void PrintVector (std::vector<T> const & v)
{
    for (auto const & element : v) std::cout << element << " ";
    std::cout << std::endl;
}
*/

void PrintBuffer (lst::Buffer const & b);

#endif
