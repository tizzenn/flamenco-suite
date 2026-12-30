#include "flamenco/CorrectionEngine.hpp"

namespace flamenco {

PitchDecision CorrectionEngine::pitch(
    const DetectedPitch& input,
    const PaloProfile& palo,
    const CorrectionParameters& parameters) const noexcept {
    return pitchSelector_.decide(input, palo, parameters);
}

RhythmDecision CorrectionEngine::rhythm(
    const DetectedOnset& onset,
    const PaloProfile& palo,
    const CorrectionParameters& parameters) const noexcept {
    return rhythmSelector_.decide(onset, palo, parameters);
}

} // namespace flamenco
