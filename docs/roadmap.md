# Development roadmap

## Phase 1 — Musical decision core
- [x] C++20 portable core and CMake project.
- [x] Palo families and initial profile catalogue.
- [x] Weighted pitch target decisions.
- [x] Cyclic accent-aware rhythm target decisions.
- [x] Independent pitch/rhythm strength and flamenco-air controls.
- [ ] Expand palo variants and validate every profile with specialist references.
- [ ] Add profile serialization and user preset format.

## Phase 2 — Analysis
- [ ] Streaming onset detector with confidence.
- [ ] Monophonic pitch tracker with octave-error rejection.
- [ ] Polyphonic note/chord estimator.
- [ ] Event-role classifier (melody, arpeggio, chord, rasgueado, golpe).
- [ ] Compás phase and tempo tracking.

## Phase 3 — Audio correction
- [ ] Low-latency monophonic pitch shifter.
- [ ] Polyphonic/chord-safe pitch correction.
- [ ] Transient-preserving time correction.
- [ ] Group-aware rasgueado and arpeggio handling.
- [ ] Live and post-recording quality modes.

## Phase 4 — MPC product
- [ ] Integrate with the official Akai MPC Plugin SDK.
- [ ] Build progressive UI: Palo, Pitch, Rhythm, Air.
- [ ] Map primary controls to Q-Links.
- [ ] Validate CPU, memory, latency and stability on MPC Desktop.
- [ ] Validate on MPC Live II hardware.

## Phase 5 — Verification and release
- [ ] Run unit, property, audio-regression and sanitizer tests.
- [ ] Document supported MPC OS / SDK versions.
- [ ] Add GPL-3.0 license text and third-party notices.
- [ ] Package release artifacts only after hardware validation.

Tests are being deferred during the current implementation pass by explicit project instruction; do not interpret this checklist as test results.
