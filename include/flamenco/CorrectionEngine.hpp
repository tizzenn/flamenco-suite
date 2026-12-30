#pragma once

#include "flamenco/PaloCatalog.hpp"
#include "flamenco/PitchTarget.hpp"
#include "flamenco/RhythmTarget.hpp"

namespace flamenco {

class CorrectionEngine {
public:
    [[nodiscard]] PitchDecision pitch(
        const DetectedPitch& input,
        const PaloProfile& palo,
        const CorrectionParameters& parameters) const noexcept;

    [[nodiscard]] RhythmDecision rhythm(
        const DetectedOnset& onset,
        const PaloProfile& palo,
        const CorrectionParameters& parameters) const noexcept;

private:
    PitchTargetSelector pitchSelector_;
    RhythmTargetSelector rhythmSelector_;
};

} // namespace flamenco
