#pragma once

#include <cstddef>
#include <expected>
#include <string>
#include <optional>
#include "meteortrack/MeteorTracker.hpp"
#include <compare>

struct EventOrder{
    std::size_t firstFrame{};
    std::size_t id{};

    auto operator<=>(const EventOrder&) const = default;
};

struct MeteorMetrics {
    std::size_t id{};
    std::size_t firstFrame{};
    std::size_t lastFrame{};
    std::size_t sampleCount{};

    double duration{};
    double pathLength{};
    double displacement{};
    double averageSpeed{};
    double maxSpeed{};
    double averageBrightness{};
    double minBrightness{};
    double peakBrightness{};
    double brightnessStdDev{};
    double peakTotalBrightness{};

    std::optional<double> direction;
};

class MeteorAnalyzer {
public:
    std::expected<MeteorMetrics, std::string> analyze(
        const MeteorTrack& track,
        double fps
    ) const;
};