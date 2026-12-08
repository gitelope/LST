// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_FileRead_hpp
#define LST_FileRead_hpp

#include <LST/sampling/LookupTable.hpp>
#include <cstdint>
#include <filesystem>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

// Forward-declared rather than included, so that WAV++ stays an
// implementation detail of LST. Code that uses FileReader needs only
// LST's headers and library, not WAV++'s headers, and LST could replace
// WAV++ without its users having to change anything.
namespace wav { class Reader; }

namespace lst
{

enum class FileReadErrorCode
{
    FileOpenFailure,
    IOFailure,
    InvalidFile,
    UnsupportedFormat,
    InvalidArgument,
    ExceedsSizeLimit, // more samples in file than a LookupTable can hold
    InternalError
};

class FileReadError : public std::runtime_error
{
public:
    FileReadError (std::string const & description, FileReadErrorCode code)
    :std::runtime_error (description)
    ,code_ (code)
    {}

    FileReadErrorCode code() const
    {
        return code_;
    }
private:
    FileReadErrorCode code_;
};

class FileReader
{

public:

    explicit FileReader (std::filesystem::path const & filepath);

    // wavReader is held by std::unique_ptr so that this header can
    // forward-declare wav::Reader instead of including WAV++. Code that
    // includes this header then doesn't need WAV++'s headers.
    //
    // Destructor declared here and defined in FileRead.cpp. Otherwise the
    // compiler would generate one wherever a FileReader is destroyed,
    // including places where wav::Reader is incomplete and can't be
    // deleted, and the build would fail there.
    ~FileReader();
    //
    // A declared destructor stops the compiler from generating move
    // operations, so without these FileReader couldn't be moved. They are
    // defined in FileRead.cpp alongside the destructor. The move constructor
    // only hands the pointer over and deletes nothing, so it could be
    // defaulted here, but is kept with the other two for consistency.
    FileReader (FileReader &&) noexcept;
    FileReader & operator= (FileReader &&) noexcept;

    int channels () const;
    double sampleRate () const;
    std::int64_t frames () const;
    std::int64_t samples () const;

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
    // Reads channels from the file into the supplied tables,
    // where n is the number of tables and c is the number of
    // channels in the file:
    //     n = 0: the vector is resized to c tables and all c
    //            channels are read. (An InterpolationStrategy
    //            will be chosen.)
    //     n < c: the first n channels are read.
    //     n = c: all c channels are read.
    //     n > c: throws lst::FileReadError (InvalidArgument),
    //            and the tables are left unchanged.
    // Takes care of resizing.
    // May throw lst::FileReadError.
    //
    void Read (std::vector<LookupTable> &);

private:
    // Held by pointer rather than by value. A member held by value would
    // need wav::Reader's full definition, so this header would have to
    // include WAV++, and every project using LST would then need WAV++'s
    // headers on its include path. A pointer needs only the forward
    // declaration above.
    std::unique_ptr<wav::Reader> wavReader;
};

// May throw lst::FileReadError.
LookupTable readMono (std::filesystem::path const & filepath, InterpolationStrategy);
// May throw lst::FileReadError.
std::pair <LookupTable,LookupTable> readStereo (std::filesystem::path const & filepath, InterpolationStrategy interpolation);

} // namespace lst

#endif
