#pragma once

#include <vector>
#include <cstddef>
#include "meteortrack/CandidateDetector.hpp"

struct TrackSample {
    std::size_t frameIndex{};
    Candidate candidate{};
};

struct MeteorTrack {
    std::size_t id{};
    std::vector<TrackSample> samples;
};

class MeteorTracker {
private:
    std::vector<MeteorTrack> activeTracks;
    std::vector<MeteorTrack> finishedTracks;

    std::size_t nextId = 1;

    double maxDistancePerFrame;
    std::size_t maxFrameGap;

public:
    explicit MeteorTracker(
        double maxDistancePerFrame = 60.0,
        std::size_t maxFrameGap = 4
    );

    void update(
        const std::vector<Candidate>& candidates,
        std::size_t frameIndex
    );

    void finish();

    const std::vector<MeteorTrack>& getFinishedTracks() const;
};