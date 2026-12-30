#pragma once

#include "flamenco/Types.hpp"

namespace flamenco {

class RhythmTargetSelector {
public:
    [[nodiscard]] RhythmDecision decide(
        const DetectedOnset& onset,
        const PaloProfile& palo,
        const CorrectionParameters& parameters) const noexcept;
};

} // namespace flamenco
