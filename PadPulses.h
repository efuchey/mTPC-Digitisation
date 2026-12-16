#pragma once

#include <algorithm>
#include <vector>

struct PadDeposit {
  double time_ns, energy_GeV;
  int pid;
  bool poi;
  double x_m, y_m, z_m, drift_cm;
};

struct PadPulse {
  double time_ns, energy_GeV, poi_energy_GeV;
  PadDeposit representative;
};

// All deposits belong to the same physical pad and use the common frame clock.
// Anchor each window at its first arrival: later hits never extend the window.
// A hit exactly gap_ns after that start belongs to the next pulse.
inline std::vector<PadPulse> CombinePadSignals(std::vector<PadDeposit>& hits, double gap_ns) {
  std::stable_sort(hits.begin(), hits.end(), [](const PadDeposit& a, const PadDeposit& b) {
    return a.time_ns < b.time_ns;
  });
  std::vector<PadPulse> pulses;
  double start_ns = 0;
  for (const auto& hit : hits) {
    if (hit.energy_GeV <= 0) continue;
    if (pulses.empty() || hit.time_ns - start_ns >= gap_ns) {
      pulses.push_back({0, 0, 0, hit});
      start_ns = hit.time_ns;
    }
    auto& pulse = pulses.back();
    pulse.energy_GeV += hit.energy_GeV;
    pulse.time_ns += hit.energy_GeV * hit.time_ns;
    if (hit.poi) pulse.poi_energy_GeV += hit.energy_GeV;

    // PID and position refer to one real deposit; prefer a POI proton when present,
    // then any POI deposit (e.g. a delta ray of the signal proton), then the largest.
    auto& rep = pulse.representative;
    auto rank = [](const PadDeposit& d) { return 2 * (d.poi && d.pid == 2212) + d.poi; };
    if (rank(hit) > rank(rep) || (rank(hit) == rank(rep) && hit.energy_GeV > rep.energy_GeV))
      rep = hit;
  }
  // Deposited energy is proportional to charge in this simple digitizer.
  for (auto& pulse : pulses) pulse.time_ns /= pulse.energy_GeV;
  return pulses;
}
