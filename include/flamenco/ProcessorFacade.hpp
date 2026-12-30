#pragma once

#include "flamenco/AnalysisFrame.hpp"
#include "flamenco/CorrectionEngine.hpp"

namespace flamenco {

// This facade returns musical decisions only. A host adapter and audio
// transformation stage will consume them; no sample mutation is implied.
struct CorrectionFrame {
    PitchDecision primaryPitch{};
    RhythmDecision onsetTiming{};
    bool hasPitchDecision{false};
    bool hasRhythmDecision{false};
};

class ProcessorFacade {
public:
    [[nodiscard]] CorrectionFrame processAnalysis(
        const AnalysisFrame& frame,
        const PaloProfile& palo,
        const CorrectionParameters& parameters) const noexcept {
        CorrectionFrame output{};
        if (frame.pitchCount > 0) {
            output.primaryPitch = engine_.pitch(frame.pitches[0], palo, parameters);
            output.hasPitchDecision = true;
        }
        if (frame.hasOnset) {
            output.onsetTiming = engine_.rhythm(frame.onset, palo, parameters);
            output.hasRhythmDecision = true;
        }
        return output;
    }

private:
    CorrectionEngine engine_{};
};

} // namespace flamenco
