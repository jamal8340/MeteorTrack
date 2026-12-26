#pragma once

#include <vector>
#include <string>
#include <expected>
#include "meteortrack/MeteorAnalyzer.hpp"

class CsvExporter{
public:
    std::expected<void, std::string> exportSummary(
        const std::string& path,
        const std::vector<MeteorMetrics>& metrics
    ) const;

    std::expected<void, std::string> exportSamples(
        const std::string& path,
        const MeteorTrack& track,
        double fps
    ) const;
};