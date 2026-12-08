// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/io/file/Record.hpp>
#include <algorithm>
#include <cmath>

namespace lst
{

void Record (GraphManager & graphManager,
             double gain, bool normalize,
             double duration, int channels,
             int concurrentRenderProcesses,
             FileFormat format,
             FileEncoding encoding,
             std::filesystem::path const & filepath)
{
    const auto frameRate {graphManager.frameRate()};
    const int framesPerBuffer {graphManager.framesPerBuffer()};

    const auto lengthInFrames {static_cast<int> (std::round (duration * frameRate))};

    Buffer render (lengthInFrames * channels);

    int remainingFramesToRender {lengthInFrames};

    while (remainingFramesToRender)
    {
        const int framesToRender {std::min (framesPerBuffer, remainingFramesToRender)};
        const int start {lengthInFrames - remainingFramesToRender};

        Buffer const & out = graphManager.out (concurrentRenderProcesses, framesToRender);
        for (int frame = start; frame < start + framesToRender; ++frame)
        {
            for (int channel = 0; channel < channels; ++channel)
            {
                render [frame * channels + channel] = gain * out [(frame - start) * channels + channel];
            }
        }
        remainingFramesToRender -= framesToRender;
    }
    if (normalize) Normalize (render);
    switch (format)
    {
        case FileFormat::WAV: WriteWAV (render, static_cast<std::uint16_t> (channels), static_cast<std::uint32_t> (frameRate), encoding, filepath);
            return;

        // No default case means that when a format is added to FileFormat but
        // not to this switch, it will be caught by -Wswitch.
    }
    // format is either:
    // - a defined member of the enum not covered by the above switch
    // - not a defined member of the enum (perhaps arriving from a cast)
    throw FileWriteError ("lst::Record: no case for FileFormat value "
                          + std::to_string (static_cast<int> (format)) + ".",
                          FileWriteErrorCode::InternalError);
}

} // namespace lst
