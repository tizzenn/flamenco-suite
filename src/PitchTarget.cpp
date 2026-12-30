#include "flamenco/PitchTarget.hpp"

#include <algorithm>
#include <cmath>
#include <limits>

namespace flamenco {
namespace {

double centsDistance(double a, double b) noexcept {
    return std::abs(a - b) * 100.0;
}

} // namespace

PitchDecision PitchTargetSelector::decide(
    const DetectedPitch& input,
    const PaloProfile& palo,
    const CorrectionParameters& parameters) const noexcept {

    PitchDecision result{input.midiNote, 0.0, 0.0F, false};
    if (input.confidence <= 0.0F || palo.pitchClasses.empty()) return result;

    const double strength = std::clamp(static_cast<double>(parameters.pitchStrength), 0.0, 1.0);
    if (strength <= 0.0001) return result;

    const double nearestSemitone = std::round(input.midiNote);
    const double inputCents = (input.midiNote - nearestSemitone) * 100.0;
    double bestScore = std::numeric_limits<double>::max();
    double bestTarget = input.midiNote;
    float bestWeight = 0.0F;

    const int baseOctave = static_cast<int>(std::floor(input.midiNote / 12.0));
    for (const auto& note : palo.pitchClasses) {
        if (note.pitchClass < 0 || note.pitchClass > 11) continue;
        if (note.ornamental && !parameters.allowOrnamentalTargets) continue;

        for (int octave = baseOctave - 1; octave <= baseOctave + 1; ++octave) {
            const double target = static_cast<double>(octave * 12 + note.pitchClass)
                                + static_cast<double>(note.preferredCents) / 100.0;
            const double distance = centsDistance(input.midiNote, target);
            // Musical weight biases ambiguous choices but does not make a
            // distant note preferable to a close, plausible target.
            const double score = distance + (1.0 - std::clamp(note.weight, 0.0F, 1.0F)) * 13.0;
            if (score < bestScore) {
                bestScore = score;
                bestTarget = target;
                bestWeight = note.weight;
            }
        }
    }

    const double rawCents = centsDistance(input.midiNote, bestTarget);
    const double tolerance = std::max(0.0, static_cast<double>(parameters.pitchToleranceCents));
    if (rawCents <= tolerance || input.polyphonic) return result;

    const double confidence = std::clamp(static_cast<double>(input.confidence), 0.0, 1.0);
    const double vibratoPreservation = std::clamp(
        static_cast<double>(parameters.preserveVibrato), 0.0, 1.0);
    const double expressiveAir = std::clamp(
        static_cast<double>(parameters.flamencoAir), 0.0, 1.0);

    // Air and vibrato preservation reduce the correction applied to small,
    // expressive deviations. A later audio layer will perform the actual
    // transient-safe pitch shift.
    const double expressiveScale = 1.0 - (0.32 * expressiveAir * vibratoPreservation);
    const double applied = (bestTarget - input.midiNote) * strength
                         * confidence * expressiveScale;
    result.targetMidiNote = input.midiNote + applied;
    result.correctionSemitones = applied;
    result.confidence = static_cast<float>(confidence * std::clamp(
        static_cast<double>(bestWeight), 0.0, 1.0));
    result.changed = std::abs(applied) > 0.0005;
    return result;
}

} // namespace flamenco
