#pragma once

#include "flamenco/Types.hpp"

namespace flamenco {

class PitchTargetSelector {
public:
    [[nodiscard]] PitchDecision decide(
        const DetectedPitch& input,
        const PaloProfile& palo,
        const CorrectionParameters& parameters) const noexcept;
};

} // namespace flamenco
