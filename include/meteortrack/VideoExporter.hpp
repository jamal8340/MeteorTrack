#pragma once

#include <string>
#include <expected>
#include "meteortrack/MeteorTracker.hpp"

struct ExportOptions{
    double secondsBefore = 1.0;
    double secondsAfter = 1.0;

    bool showTrajectory = true;
    bool showBoundingBox = true;
    bool showCentroid = true;
};

class VideoExporter{
public:
    std::expected<void, std::string> exportClip(
        const std::string& inputPath,
        const std::string& outputPath,
        const MeteorTrack& track,
        const ExportOptions& options = {}
    ) const;
};