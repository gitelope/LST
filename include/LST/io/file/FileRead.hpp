

#ifndef LST_FileRead_hpp
#define LST_FileRead_hpp

#include <LST/sampling/LookupTable.hpp>
#include <wav-plus-plus/Reader.hpp>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace lst
{

class FileReadError : public std::runtime_error
{
public:
    FileReadError (std::string const & description)
    :std::runtime_error (description)
    {}
};

class FileReader
{

public:

    explicit FileReader (std::string const & filePath);

    int channels () const;
    int sampleRate () const;
    int64_t frames () const;
    int64_t samples () const;

    // Read into existing LookupTables:
    //
    //
    // Read all samples into one table. Takes care of resizing.
    // If the source file contains more than one channel, they will
    // be read into the table in the same interleaved sequence as
    // they exist in the file.
    // May throw lst::FileReadError.
    //
    void Read (LookupTable &);
    //
    // Read all of the first two channels into two separate tables,
    // unless there is only one channel, in which case read it into
    // both tables. Takes care of resizing.
    // May throw lst::FileReadError.
    //
    void Read (LookupTable &, LookupTable &);
    //
    // Reads in m channels where
    // m = min (n,c),
    // n is the number of tables supplied, and
    // c is the number of channels in the file.
    // (If n = 0, the vector will be resized to
    // contain c LookupTables, resulting in n = c.
    // An InterpolationStrategy will be chosen.)
    // Takes care of resizing.
    // May throw lst::FileReadError.
    //
    void Read (std::vector<LookupTable> &);

    /*
    // Return one or more new LookupTables filled with samples from the file:
    //
    //
    // If file is multichannel, getMono() will return a LookupTable containing all samples interleaved.
    LookupTable readMono (InterpolationStrategy interpolation);
    //
    // getStereo() will return a pair of LookupTables containing alternating samples from the source file.
    std::pair <LookupTable,LookupTable> getStereo (InterpolationStrategy interpolation);
    //
    std::vector<LookupTable> getAll (InterpolationStrategy interpolation);
*/

    // void Close(); <-- needs to call a currently nonexistent wav::Reader::Close()

private:
    wav::Reader wavReader;
};

// May throw lst::FileReadError.
LookupTable readMono (std::string const & filepath, InterpolationStrategy);
// May throw lst::FileReadError.
std::pair <LookupTable,LookupTable> readStereo (std::string const & filepath, InterpolationStrategy interpolation);

} // namespace lst

#endif
