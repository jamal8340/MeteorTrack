#include "meteortrack/MeteorTracker.hpp"

#include <cmath>
#include <algorithm>
#include <limits>
#include <utility>

MeteorTracker::MeteorTracker(
    double maxDistancePerFrame,
    std::size_t maxFrameGap
)
    : maxDistancePerFrame(maxDistancePerFrame),
      maxFrameGap(maxFrameGap)
{
}

void MeteorTracker::update(
    const std::vector<Candidate>& candidates,
    std::size_t frameIndex
)
{

    auto it = activeTracks.begin();

    while (it != activeTracks.end())
    {
        auto lastFrame = it->samples.back().frameIndex;

        auto frameGap = frameIndex - lastFrame;

        if (frameGap > maxFrameGap)
        {

            finishedTracks.push_back(std::move(*it));
            it = activeTracks.erase(it);
        }
        else
        {
            ++it;
        }
    }

    for (const Candidate& candidate:candidates){

        double minDistance = std::numeric_limits<double>::infinity();
        MeteorTrack* bestTrack = nullptr;
        for(auto& track : activeTracks){
            const auto& lastSample = track.samples.back();
            auto frameGap = frameIndex - lastSample.frameIndex;

            if (frameGap == 0)
            {
                continue;
            }

            double allowedDistance = maxDistancePerFrame * frameGap;
            cv::Point2d difference =
                lastSample.candidate.centroid - candidate.centroid;

            double dist = std::hypot(difference.x, difference.y);
            if (dist < minDistance && dist <= allowedDistance)
            {
                minDistance = dist;
                bestTrack = &track;
            }
        }

        if (bestTrack != nullptr)
        {
            TrackSample sample{frameIndex, candidate};
            bestTrack->samples.push_back(sample);
        }
        else if (candidate.elongation >= 2.5)
        {
            MeteorTrack newMeteorTrack{};
            newMeteorTrack.id = nextId++;
            TrackSample sample{frameIndex, candidate};
            newMeteorTrack.samples.push_back(sample);
            activeTracks.push_back(newMeteorTrack);
        }
    }
}

void MeteorTracker::finish()
{
    while (!activeTracks.empty())
    {
        finishedTracks.push_back(
            std::move(activeTracks.back())
        );

        activeTracks.pop_back();
    }
}

const std::vector<MeteorTrack>&
MeteorTracker::getFinishedTracks() const
{
    return finishedTracks;
}