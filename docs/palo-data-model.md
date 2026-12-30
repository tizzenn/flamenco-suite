# Palo data model and musical policy

## Why profiles are not just scales

A palo profile must represent more than a pitch-class mask. Flamenco vocabulary includes modal centres, characteristic cadences, melodic turns, ornaments, open-string relationships, regional variants and performance practice. A twelve-tone equal-tempered note set is only a first approximation.

The initial code uses weighted pitch classes as a deliberately small first layer. These weights are provisional engineering data, not an authoritative transcription of the palo.

## Why profiles are not just metronome grids

The compás is cyclic, but its accent map depends on palo, style, phrase, accompaniment and performer. A generic 12-step quantizer would flatten these differences. The current maps are scaffolding and must be replaced or expanded using reliable musical references and expert review.

## Profile dimensions planned

- **Family:** navigation and shared context, not a claim that all members are identical.
- **Palo:** primary musical selection.
- **Variant:** regional, stylistic or performer-specific profile.
- **Tonal/modal centre:** transposable reference, with guitar-friendly open-string options.
- **Pitch vocabulary:** weighted notes, ornaments, passing tones and optional microtonal offsets.
- **Compás:** cycle length, subdivisions, accents and event-role preferences.
- **Phrase grammar:** cadences, common resolutions, falseta phrase boundaries and pickup behaviour.
- **Correction policy:** permitted movement and protected gestures.

## Musical safety rails

1. Free-rhythm palos must not receive forced beat quantization.
2. A detected chord must not be sent through a monophonic pitch correction path.
3. Rasgueado is a gesture, not a collection of unrelated note onsets.
4. Vibrato and intentional pitch inflections must not be treated as errors by default.
5. The user must be able to reduce or disable either correction engine independently.
6. Profiles must expose their assumptions and variants rather than present one pattern as universal.
