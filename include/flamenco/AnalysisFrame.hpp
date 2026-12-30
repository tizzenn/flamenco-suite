#pragma once

#include "flamenco/Types.hpp"

#include <array>
#include <cstddef>
#include <cstdint>

namespace flamenco {

// Fixed-size frame suitable for passing analysis results into a real-time
// decision stage without allocating in the audio callback.
struct AnalysisFrame {
    static constexpr std::size_t MaxPitches = 8;
    std::array<DetectedPitch, MaxPitches> pitches{};
    std::uint8_t pitchCount{0};
    DetectedOnset onset{};
    bool hasOnset{false};
    double estimatedTempoBpm{0.0};
    double compasPhaseBeats{0.0};
    float phaseConfidence{0.0F};
};

} // namespace flamenco
