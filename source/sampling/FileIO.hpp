

#ifndef LST_FileIO_hpp
#define LST_FileIO_hpp

#include <vector>
#include <string>

#include "LookupTable.hpp"

namespace lst
{

// may throw FileReadError
lst::LookupTable readFromDisk (std::string const & path, lst::InterpolationStrategy);

class FileReadError : public std::runtime_error
{
public:
    FileReadError(const std::string& description)
    : std::runtime_error(description)
    { }
};

} // namespace lst

#endif
