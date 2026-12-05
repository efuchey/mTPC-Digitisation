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

## 4. Background configuration and launcher

- Initialize all three Poisson means to zero; assign npiminus_pertdisevent to npiminus_avg, leaving the pi+ mean intact. Honor the runlists' end_config_file marker.
- Fix the D2 pi- key spelling and move the pi- job-0 ROOT input out of the pi+ section into its proper stream. Existing numerical rate choices are preserved: H2 340/142/60 and D2 480/72/60 for p/pi+/pi-; no physics-rate retuning is inferred from the slides.
- FarmDigi now accepts an event count with two arguments, resolves the producer directory from its own location, and requires OUT_DIR_WORK explicitly instead of defaulting to another user's output directory. IN_DIR_WORK remains an optional override; default event count/first index are 1000/0.

Validation: execute the actual production parser on both runlists and an end-marker fixture; check all stream placements. A stub root executable verifies launcher argument forwarding for 1/2/3 arguments and refusal without an explicit output directory. Bash and producer syntax pass. No scheduler submission or ROOT digitisation run.

Example for a later, separately requested generation:

```sh
OUT_DIR_WORK=/w/halla-scshelf2102/tdis/shujie/merged_sample_test/regenerated ./FarmDigi tdis_h2_runlist.txt 10000 0
```

At this revision the legacy model still integrated a pad over the accidental window and has limited truth fields. Readout gating, time-resolved pulse merging, contributor sidecars, background-rate retuning and a new production sample are separate follow-up work.

## 5. Independent pi- input index (found during regeneration)

The pi- loop called T_pim->GetEntry(ipip_global), despite incrementing and checking ipim_global. This repeated one pi- entry within a merged event and advanced with the pi+ rate. Use ipim_global for the pi- read, independently of pi+ and proton indices. A regression executes the actual chain-read expressions with deliberately different counters and verifies sequential pi- reads. Producer syntax passes. The first generated trial at 0b94485 is retained as superseded and must not be used as the final corrected benchmark; regenerate with this correction.

## 6. Same-pad pulses in DigiSimpleFarm

Set `pad_gap_ns 200` before `end_config_file` in the runlist. The default is 200 ns for 80 ns shaping when the key is omitted. Use 350 ns for the studied 160 ns shaping setting, or 0 to keep each positive deposit separate.

After applying event offsets and drift, group all sources together by (plane, ring, pad). Each pulse includes arrivals in [first arrival, first arrival + gap). Later hits do not extend the window. The text format keeps its 11 columns and now contains one row per pulse. A pad may appear several times in a frame, in arrival order. Count distinct pad addresses for occupancy.

The time column is the energy-weighted arrival time in ns. Total energy is the sum in eV, and the POI fraction is the signal-proton share of this pulse. PID, position and geometric drift come from the largest POI deposit if present, otherwise from the largest deposit. This approximates pulse formation before output. The gap applies to window starts, so two energy-weighted output times can be closer than the configured gap.

## 7. Charge sharing in FarmDigiChargeShare

FarmDigiChargeShare.cpp is rewritten on top of this DigiSimpleFarm. It reads the same runlist (including `pad_gap_ns`), mixes the same backgrounds, uses the same geometry, units and pulse grouping (`CombinePadSignals`), and writes the same 11-column format to `mTPCdig_chargeshare_firstevt<N>_Nevts<M>.txt`. Only the way one hit reaches the pads differs:

- The hit is split into N = E / 37.91 eV primary electrons (He:CH4 70:30); each carries E/N, so energy is shared between pads, never copied. At most 2000 electrons per hit.
- Each electron is smeared transversely by sigma_T = sqrt(0.015^2 L + 2 x 0.0263^2 x 0.1) cm (drift length L in cm plus two GEM gaps), 0.12-0.36 mm, and in time by the longitudinal spread.
- Each electron is placed on its pad with the same analytic mapping as GetPadLoadedSuperQuick. Each touched pad gets one deposit with the energy of its electrons at their mean arrival time; PID, position and drift are those of the original hit. The deposits then go through the same same-pad pulse grouping.
- A hit more than 5 sigma from every edge of its pad goes on that pad without generating electrons (speed-up only).

Optional arguments: 5th = number of hits to print in detail, 6th = diffusion scale (0 switches sharing off), 7th = random seed (0 = new seed each run). `FarmDigi runlist [events [first [simple|share]]]` runs it compiled with ACLiC; compile once with `root -b -q -e '.L FarmDigiChargeShare.cpp+'` before submitting many jobs.

Validation (local H2 samples):
- Diffusion off, signal only, 500 events: output byte-for-byte identical to DigiSimpleFarm (3009 lines).
- Diffusion off, full background, 20 events, both programs seeded 12345: byte-for-byte identical (299154 lines).
- Diffusion on, signal only, 500 events: total energy 0.9313 of the no-sharing value, matching the 6.87% reported as diffused outside the pad plane; 46% of hits shared, 1.56 pads per hit. The loss is at the inner edge R = 50 mm (ring 0 energy x0.74).
- Diffusion on, full background, 200 events: energy 0.9852 of the no-sharing value (1.48% diffused out), 1.48 pads per hit, distinct pads per event 13460 -> 15713 (52.5% -> 61.3% of 25620), pulses x1.27. 0.55 s/event compiled.

## 8. Signal-chain end, global event labels, required rates, delta rays as signal

Applied to both DigiSimpleFarm and FarmDigiChargeShare.

- Stop at the end of the signal chain. Asking for more events than remain no longer re-reads the last entry.
- `Event N` is the global signal-chain entry `EvStart+i`, so frames from different jobs are distinct and can be matched to their g4sbs entry.
- `nprotons_pertdisevent`, `npiplus_pertdisevent` and `npiminus_pertdisevent` are required; a runlist missing any of them stops with an error instead of silently mixing no background of that kind.
- New runlist key `signal_includes_secondaries` (default 1). With 1, a signal-event deposit is POI if its track is a proton or descends from one through the parent IDs (delta rays and their own delta rays, see SignalTracks.h). With 0, only proton steps count, as before. Geant4 books energy transfers below the production cut on the proton step and above it as separate electron tracks, so with 0 the POI fraction depends on that cut. Over 3000 H2 signal events, proton steps carry 67.0% of the signal-event energy, its delta rays 21.3%, other particles (e.g. the scattered electron) 11.7%.
- PadPulses.h: the pulse representative prefers a POI proton, then any POI deposit, then the largest deposit, so a POI pad keeps PID 2212 when a delta ray outweighs the proton step.

Validation: tests/test_pad_pulses passes. With `signal_includes_secondaries 0` both programs reproduce the section-7 outputs byte for byte. With 1, signal only, 500 events: POI energy fraction 0.678 -> 0.923, rows unchanged (2255); diffusion-off FarmDigiChargeShare still equals DigiSimpleFarm, signal only and with full background (20 events, seeded, 299154 lines). Starting 3 entries before the end of the 93080-entry chain with 10 events requested writes events 93077 and 93079 (93078 has < 4 hits) and stops. EvStart=100 writes Event 100, 101, 102.
