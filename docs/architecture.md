# Architecture

## Signal path

The plugin is planned as a low-latency, host-native audio effect with two processing paths sharing one musical decision engine.

```text
Audio input
  ├─ transient/onset analysis ──┐
  ├─ monophonic pitch tracker ──┤
  └─ polyphonic/chord analyser ─┤
                                ▼
                     Palo-aware decision engine
                       ├─ pitch target map
                       ├─ compás position map
                       └─ expressive protection
                                ▼
                 Audio transformation / resynthesis
                       ├─ pitch shifter
                       └─ time-domain correction
                                ▼
                           Audio output
```

The current implementation covers the musical decision engine only. It does not yet alter audio samples. That separation is intentional: a pitch target is not a pitch shifter, and an onset target is not a transient-safe time stretcher.

## Musical profile

Each palo profile owns:

- A family identifier and display name.
- Meter kind and cycle length.
- Weighted pitch-class candidates.
- Optional cents offsets for local intonation.
- Ornamental candidate flags.
- A cyclic set of compás positions with accent weights.
- A variant identifier and explanatory notes.

Profiles must be data-driven. Avoid hard-coding assumptions such as “all 12-beat palos share one accent map”.

## Pitch decision

The current selector chooses the nearest plausible pitch-class candidate, biases ambiguous choices by musical weight, and returns a correction decision. It does not process audio. Polyphonic frames are currently passed through unchanged until a chord-aware analyser and correction strategy exist.

Future work:
- confidence-aware YIN/MPM or equivalent monophonic tracker;
- polyphonic pitch/chroma and chord-state analysis;
- note-transition and phrase context;
- vibrato and ornamentation classification;
- transient-safe, low-latency pitch shifting;
- optional post-recording high-quality mode.

## Rhythm decision

The current selector compares an onset's cyclic phase with palo-specific compás positions. It includes a dead-band, maximum movement, confidence, event role, accent weight and “air” parameter.

Future work:
- onset classification for rasgueado, golpe, melody, arpeggio and chord attacks;
- phrase-level beat tracking and cycle phase estimation;
- preserve strumming microstructure rather than moving every pick transient;
- event-group correction for rasgueado and arpeggios;
- post-recording time-stretch with transient preservation.

## Real-time constraints

The audio callback must not allocate memory, perform file I/O, lock mutexes, or call UI code. The eventual MPC adapter will copy parameter snapshots into the DSP thread using a lock-free or host-approved mechanism. The current domain selectors are stateless and allocation-free.

## MPC host integration

Use the official Akai MPC Plugin SDK and its actual plugin entry points, parameter model and UI contract. Do not substitute a generic VST wrapper and label it MPC-native. SDK integration remains pending until the SDK is available in the development environment.
