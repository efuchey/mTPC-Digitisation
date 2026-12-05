#pragma once

#include <set>
#include <vector>

// Track IDs whose mTPC deposits count as signal ("POI") in a TDIS event.
// Always the protons (PDG 2212) of the signal event. With include_secondaries,
// also every track descended from one of them (delta rays, and their own delta
// rays), found by following the parent ID (mid) through tracks that left hits
// in the gas. A descendant whose parent left no gas hit is not found; such
// cases are rare because delta rays are produced along the proton's path.
inline std::set<int> SignalTracks(const std::vector<int>& trid, const std::vector<int>& mid,
                                  const std::vector<int>& pid, bool include_secondaries) {
  std::set<int> signal;
  for (size_t k = 0; k < trid.size(); ++k)
    if (pid[k] == 2212) signal.insert(trid[k]);
  if (!include_secondaries) return signal;
  for (bool grew = true; grew;) {
    grew = false;
    for (size_t k = 0; k < trid.size(); ++k)
      if (!signal.count(trid[k]) && signal.count(mid[k])) {
        signal.insert(trid[k]);
        grew = true;
      }
  }
  return signal;
}
