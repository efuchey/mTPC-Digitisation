#include <cmath>
#include <vector>
#include "TH2Poly.h"

// Match tdis/source/tdis/geometry/TdisGeometryHelper.hpp; lengths are mm.
const Double_t Rin = 50.0, Rout = 150.0;
const Int_t nPlanes = 10, nRings = 21, nPads = 122;
const Double_t Rpad = (Rout - Rin) / nRings;
const Int_t nPads_mTPC = nPlanes * nRings * nPads;
const Double_t ReadoutZ[nPlanes] = {
    -249.935, -150.065, -149.935, -50.065, -49.935,
      49.935,   50.065,  149.935, 150.065, 249.935};

// Return false outside active drift volumes; never reuse a previous hit's IDs.
bool GetPadLoadedSuperQuick(Double_t x, Double_t y, Double_t z,
                            Int_t& PlaneID, Int_t& RingID, Int_t& PadID) {
    PlaneID = RingID = PadID = -999;
    const double radius = std::hypot(x, y);
    if (!std::isfinite(radius) || !std::isfinite(z) || radius < Rin || radius >= Rout)
        return false;
    int plane = -1;
    for (int i = 0; i < nPlanes; ++i) {
        if (-250.0 + i * 50.0 <= z && z <= -200.0 + i * 50.0) {
            plane = i;
            break; // Assign an exact shared cathode boundary to the lower plane.
        }
    }
    if (plane < 0) return false;
    const double drift = (plane % 2 == 0) ? z - ReadoutZ[plane] : ReadoutZ[plane] - z;
    if (drift < 0) return false; // Exclude positions beyond the TDIS readout faces.
    const int ring = int(std::floor((radius - Rin) / Rpad));
    const double pitch = 2.0 * std::acos(-1.0) / nPads;
    // Pad IDs label centres, with a half-pitch stagger on odd rings.
    int pad = int(std::floor(std::atan2(y, x) / pitch - 0.5 * (ring % 2) + 0.5));
    pad = (pad % nPads + nPads) % nPads;
    PlaneID = plane;
    RingID = ring;
    PadID = pad;
    return true;
}

// Preserve the legacy vector API and its one-based polygon-bin convention.
std::vector<Int_t> GetPadLoadedQuick(Double_t x, Double_t y, Double_t z, TH2Poly*) {
    int plane, ring, pad;
    if (!GetPadLoadedSuperQuick(x, y, z, plane, ring, pad))
        return {-999, -999, -999, -999};
    return {ring * nPads + pad + 1, ring, pad, plane};
}
