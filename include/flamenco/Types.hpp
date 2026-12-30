#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace flamenco {

using PaloId = std::string;
using FamilyId = std::string;

enum class MeterKind : std::uint8_t {
    Binary,
    Ternary,
    TwelveBeat,
    Free
};

enum class EventRole : std::uint8_t {
    Unknown,
    MelodyNote,
    ArpeggioNote,
    ChordAttack,
    Rasgueado,
    Golpe,
    PercussiveTransient
};

struct PitchClassWeight {
    int pitchClass{};          // 0..11, equal-tempered reference
    float weight{1.0F};        // relative musical preference
    float preferredCents{};    // optional local intonation offset
    bool ornamental{false};
};

struct CompasPosition {
    double beat{};             // position in the cyclic compás
    float accent{0.0F};        // 0..1
    EventRole preferredRole{EventRole::Unknown};
};

struct PaloProfile {
    PaloId id;
    std::string name;
    FamilyId familyId;
    MeterKind meter{MeterKind::Free};
    double cycleBeats{4.0};
    std::vector<PitchClassWeight> pitchClasses;
    std::vector<CompasPosition> positions;
    std::string description;
    std::string variant;
};

struct DetectedPitch {
    double midiNote{60.0};
    float confidence{0.0F};
    float clarity{0.0F};
    bool polyphonic{false};
};

struct DetectedOnset {
    double beatPosition{0.0};
    float strength{0.0F};
    EventRole role{EventRole::Unknown};
    float confidence{0.0F};
};

struct CorrectionParameters {
    float pitchStrength{0.55F};       // 0..1
    float rhythmStrength{0.35F};      // 0..1
    float flamencoAir{0.65F};         // 0 = tight, 1 = expressive
    float pitchToleranceCents{22.0F};
    float rhythmDeadBandBeats{0.035F};
    float maxRhythmMoveBeats{0.16F};
    float preserveVibrato{0.9F};
    float preserveTransients{0.95F};
    bool allowOrnamentalTargets{true};
};

struct PitchDecision {
    double targetMidiNote{60.0};
    double correctionSemitones{0.0};
    float confidence{0.0F};
    bool changed{false};
};

struct RhythmDecision {
    double targetBeatPosition{0.0};
    double timingDeltaBeats{0.0};
    float confidence{0.0F};
    bool changed{false};
};

} // namespace flamenco
