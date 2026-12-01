# TDIS merged-sample corrections

Branch: `fix/tdis-merged-sample-20261201`, based on `c48d575`.
The original merged text is a historical sample and is not repaired by these source changes.
Full original inspection and regression outputs: `/w/halla-scshelf2102/tdis/shujie/merged_sample_test/`.

## 1. Geometry and hit IDs

- Match the TDIS geometry helper: 10 readouts, 21 rings across [50,150) mm, 122 pads/ring; even-ring pad 0 is centred at phi=0, odd rings shift half a pitch.
- Return all three IDs by reference; wrap azimuthal indices and reject nonfinite/out-of-volume positions with invalid IDs instead of reusing the preceding hit.
- Resize producer accumulators using geometry constants. Skip rejected hits before array access. Drift distances use the exact TDIS readout positions, including the 65 um offsets. Exact cathode ties go to the lower plane; positions beyond a readout face are excluded.
- The legacy vector mapper delegates to the same analytic mapping. Update the polygon generator to the same counts and alternating stagger. Existing external pad ROOT files must be regenerated before use; the charge-sharing producer is not validated end to end here.

Validation: exhaustive pad-centre/plane mapping and boundaries against the actual TDIS C++ helper; full simple-producer syntax check. Commands/results are recorded with the study regression artifacts. No sample regeneration.
