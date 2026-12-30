# Parameter specification

The interface follows a progressive-disclosure approach: a few musical controls stay visible, while technical controls remain in an advanced panel.

## Main page

### Palo
- Family selector.
- Palo selector filtered by family.
- Variant selector when a profile has more than one validated variant.
- Tonal/modal centre selector when supported by the selected profile.

### Correction
- **Pitch:** 0–100%, independent pitch correction amount.
- **Rhythm:** 0–100%, independent timing correction amount.
- **Aire:** 0–100%, controls expressive tolerance and protection against over-correction.
- **Mix:** dry/wet blend for the complete corrected signal.

## Advanced page

- Pitch tolerance (cents).
- Maximum timing movement.
- Rhythm dead-band.
- Vibrato preservation.
- Transient preservation.
- Allow/disallow ornamental pitch targets.
- Analysis mode: monophonic / polyphonic-aware / automatic.
- Correction mode: live / post-recording (only where the host supports it).

## Q-Link defaults

1. Pitch correction.
2. Rhythm correction.
3. Aire flamenco.
4. Mix.

The Q-Link assignments should remain stable across presets. Palo and family selection are better handled by the main UI unless the SDK exposes a suitable discrete parameter interaction.

## Interaction rules

- Changing palo must never silently enable pitch or rhythm correction if the user disabled them.
- Free-rhythm profiles should disable or neutralize rhythm correction and clearly indicate why.
- Unsupported polyphonic correction must be shown as unavailable rather than silently applying a monophonic algorithm to chords.
- The UI must distinguish analysis status from correction strength.
