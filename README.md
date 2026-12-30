# Flamenco Suite

A native Akai MPC plugin project for expressive flamenco guitar pitch and rhythm adaptation.

**Target:** Akai MPC Live II / MPC OS, using the Akai MPC Plugin SDK.
**License:** GPL-3.0-or-later.
**Language:** C++20 for the DSP/domain core.

## Product direction

Flamenco Suite is conceived as a flamenco-aware performance corrector: the player selects a palo and the engine uses that palo's melodic and rhythmic grammar to guide pitch and timing while preserving articulation, vibrato, rasgueado, accents and human feel.

It is not a generic chromatic tuner or a rigid grid quantizer.

## Current development status

This repository starts with the portable musical-domain core:

- Palo/family catalogue and compás metadata.
- Pitch-target selection with per-palo note weights and cents-aware input.
- Rhythm target selection over cyclic compás positions, with accent-aware weighting and an expressive dead-band.
- Parameter model separating pitch strength, rhythm strength and flamenco air.
- Host-independent processing interfaces ready for an audio-analysis and pitch/time transformation layer.

The first milestone deliberately keeps the musical decision engine independent of the Akai host adapter. This allows the core to be developed without pretending that an unverified generic VST interface is an MPC plugin.

## Planned layers

1. **Musical domain:** families, palos, modal pitch profiles, compás cycles and variants.
2. **Analysis:** onset detection, monophonic pitch tracking, polyphonic/chord analysis and confidence.
3. **Correction:** pitch target decisions, transient-safe pitch shifting, phrase-aware time correction and formant-free instrument handling.
4. **MPC integration:** Akai MPC Plugin SDK adapter, UI and Q-Link mapping.
5. **Validation:** DSP/unit tests, offline audio regression, MPC Desktop, then MPC Live II hardware.

## Important musical design constraints

- A palo is not reduced to a major/minor scale. Profiles must support weighted note collections, modal centres, optional chromatic/ornamental tones and regional/interpretive variants.
- A 12-beat cycle is not a single universal accent template. Accent maps are explicit per palo/variant.
- Rhythm correction must not force every transient to the nearest beat. It uses event role, accent compatibility, phrase context and an expressive dead-band.
- Pitch and rhythm correction remain independently adjustable.
- Real-time and post-recording modes may use different look-ahead budgets and algorithms.

## Build

The portable core uses CMake and C++20. The Akai SDK adapter is intentionally not fabricated: it will be added against the actual SDK headers and host contract when available.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

Tests are intentionally being deferred during the current continuous implementation pass, as requested. They will be run together when the implementation pass is paused.
