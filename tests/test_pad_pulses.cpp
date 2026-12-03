#include "../PadPulses.h"
#include <cassert>
#include <cmath>

int main() {
  std::vector<PadDeposit> hits = {
    {100, 4, 11, false, 1, 0, 0, 0}, {-100, 2, 11, false, 2, 0, 0, 0},
    {0, 1, 2212, true, 3, 0, 0, 0}, {199, 2, 2212, false, 4, 0, 0, 0},
    {-200, 0, 11, false, 5, 0, 0, 0}};
  auto p = CombinePadSignals(hits, 200);
  assert(p.size() == 2); // [-100,100) and [100,300); no chaining via time zero.
  assert(p[0].energy_GeV == 3 && p[0].poi_energy_GeV == 1 && p[0].representative.x_m == 3);
  assert(std::abs(p[0].time_ns + 200./3) < 1e-12);
  assert(p[1].energy_GeV == 6 && p[1].poi_energy_GeV == 0 && p[1].representative.pid == 11);
  assert(p[1].time_ns == 133);
  assert(CombinePadSignals(hits, 350).size() == 1);
  assert(CombinePadSignals(hits, 0).size() == 4);
  hits.clear();
  assert(CombinePadSignals(hits, 200).empty());
}
