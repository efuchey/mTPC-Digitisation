
- 2026-12-01T00:18:23.475400-08:00 — Corrected geometry/IDs and drift mapping to TDIS; inputs: geometry helper and original producer, outputs: shared mapper, resized simple producer and aligned polygon generator; validation under merged_sample_test/fixes/.
- 2026-12-01T00:21:18.705434-08:00 — Corrected beam R-at-z projections and physical-bin normalization; input: RvZ/EvR ROOT maps, output: corrected simple producer; regression artifacts under merged_sample_test/fixes/.
- 2026-12-01T00:24:07.959941-08:00 — Unified MC/beam energy accumulation in GeV and total-energy export in eV; input: GeV MC deposits and eV beam histogram, output: corrected simple producer and unit regression.
- 2026-12-01T00:25:17.272608-08:00 — Fixed pion configuration, D2 stream placement and FarmDigi argument/output routing; inputs: producer parser/runlists/launcher, outputs: corrected files and parser/stub-launcher regressions; no production launched.
