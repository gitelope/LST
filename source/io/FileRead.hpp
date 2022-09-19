

#ifndef LST_FileRead_hpp
#define LST_FileRead_hpp

#include <vector>
#include <string>

#include "../sampling/LookupTable.hpp"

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
