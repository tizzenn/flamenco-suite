#include "flamenco/RhythmTarget.hpp"

#include <algorithm>
#include <cmath>
#include <limits>

namespace flamenco {
namespace {

double positiveModulo(double value, double modulus) noexcept {
    if (modulus <= 0.0) return 0.0;
    double result = std::fmod(value, modulus);
    if (result < 0.0) result += modulus;
    return result;
}

double cyclicDistance(double a, double b, double cycle) noexcept {
    const double direct = std::abs(a - b);
    return std::min(direct, std::max(0.0, cycle - direct));
}

} // namespace

RhythmDecision RhythmTargetSelector::decide(
    const DetectedOnset& onset,
    const PaloProfile& palo,
    const CorrectionParameters& parameters) const noexcept {

    RhythmDecision result{onset.beatPosition, 0.0, 0.0F, false};
    if (palo.cycleBeats <= 0.0 || palo.positions.empty()
        || onset.confidence <= 0.0F || parameters.rhythmStrength <= 0.0F) {
        return result;
    }

    const double cycle = palo.cycleBeats;
    const double phase = positiveModulo(onset.beatPosition, cycle);
    const double strength = std::clamp(static_cast<double>(parameters.rhythmStrength), 0.0, 1.0);
    const double air = std::clamp(static_cast<double>(parameters.flamencoAir), 0.0, 1.0);
    const double deadBand = std::max(0.0,
        static_cast<double>(parameters.rhythmDeadBandBeats) * (0.65 + air * 1.8));
    const double maxMove = std::max(0.0,
        static_cast<double>(parameters.maxRhythmMoveBeats) * (1.0 + air * 0.65));

    double bestScore = std::numeric_limits<double>::max();
    double bestPosition = phase;
    float bestAccent = 0.0F;

    for (const auto& position : palo.positions) {
        const double candidate = positiveModulo(position.beat, cycle);
        const double distance = cyclicDistance(phase, candidate, cycle);
        const double accentPenalty = (1.0 - std::clamp(
            static_cast<double>(position.accent), 0.0, 1.0)) * 0.045;
        double rolePenalty = 0.0;
        if (position.preferredRole != EventRole::Unknown
            && onset.role != EventRole::Unknown
            && position.preferredRole != onset.role) {
            rolePenalty = 0.035;
        }
        const double score = distance + accentPenalty + rolePenalty;
        if (score < bestScore) {
            bestScore = score;
            bestPosition = candidate;
            bestAccent = position.accent;
        }
    }

    const double forward = positiveModulo(bestPosition - phase, cycle);
    const double backward = forward - cycle;
    const double delta = std::abs(forward) < std::abs(backward) ? forward : backward;
    const double absoluteDelta = std::abs(delta);

    if (absoluteDelta <= deadBand || absoluteDelta > maxMove) return result;

    const double confidence = std::clamp(static_cast<double>(onset.confidence), 0.0, 1.0);
    const double onsetStrength = std::clamp(static_cast<double>(onset.strength), 0.0, 1.0);
    // Strong transients and golpes should not be dragged around as easily.
    const double transientProtection =
        (onset.role == EventRole::Golpe || onset.role == EventRole::Rasgueado)
        ? 0.72 : 1.0;
    const double accentInfluence = 0.72 + 0.28 * std::clamp(
        static_cast<double>(bestAccent), 0.0, 1.0);
    const double amount = strength * confidence
                        * (0.72 + 0.28 * onsetStrength)
                        * transientProtection * accentInfluence;
    const double applied = delta * amount;

    result.targetBeatPosition = onset.beatPosition + applied;
    result.timingDeltaBeats = applied;
    result.confidence = static_cast<float>(confidence * accentInfluence);
    result.changed = std::abs(applied) > 1.0e-5;
    return result;
}

} // namespace flamenco
