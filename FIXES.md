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

## 2. Beam-map axes and normalization

- Build each conditional R histogram with ProjectionY at its z bin; allocate one histogram per actual z bin instead of a hard-coded 500-element array.
- Include all regular physical radius bins in the z projection and all regular R bins in the energy projection. Remove the old edge-bin probability substitutions, which mixed probabilities with histogram rates. No undocumented edge suppression is applied.
- The accidental hit mean is now the full physical R-z map integral. For the inspected H2 map this is 20375.114 hits/2 us, versus 9410.626 from the old truncated projection; these are hit counts, not electron-track counts. Empty z bins have zero selection probability.

Validation: execute the actual production projection block on an asymmetric synthetic ROOT histogram and the saved H2 beam map; check axes, each conditional integral and total normalization. Full producer syntax passes. No merged sample regenerated.

## 3. Common energy units

- Keep all accumulators and largest-deposit comparisons in GeV, matching G4SBS MC hits. Convert sampled beam-histogram eV to GeV before either operation.
- Convert the total energy to eV on both output paths, matching the documented text schema. POI/total is dimensionless and uses consistent units. Signal pT remains GeV/c; no momentum rescaling was needed in the producer.

Validation: production conversion/output expressions evaluated for a 2 keV signal plus 1 keV beam deposit: total 3000 eV, POI fraction 2/3, signal remains the larger deposit. Full producer syntax passes. Original mixed-unit text cannot be repaired by one scale factor and is unchanged.
