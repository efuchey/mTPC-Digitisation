// FarmDigiChargeShare.cpp
//
// mTPC digitisation WITH charge sharing.
//
// Same inputs, background mixing, geometry (21 rings x 122 pads, TDIS readout
// planes), units and output format as DigiSimpleFarm.cpp, including the
// same-pad pulse grouping of PadPulses.h. The only difference is how one
// Geant4 hit is put on the pads: its ionisation is split into primary
// electrons, each electron diffuses transversely during its drift and in the
// two GEM gaps, and it is assigned to the pad where it lands. Each pad receives
// the energy carried by its electrons (energy is shared, never copied) at the
// mean arrival time of those electrons. The resulting per-pad deposits then go
// through the same CombinePadSignals() as in DigiSimpleFarm.
//
// Usage:
//   root -b -q 'FarmDigiChargeShare.cpp+("runlist.txt", "outdir", Nevents, EvStart)'
//   optional 5th argument: number of hits to print in detail (debug / worked examples)
//   optional 6th argument: diffusion scale (1 = nominal, 0 = no diffusion -> same as DigiSimpleFarm)
//   optional 7th argument: random seed (0 = different every run)
//
// Output: <outdir>/mTPCdig_chargeshare_firstevt<EvStart>_Nevts<Nevents>.txt
//   Event N
//     P_T(GeV/c) theta(deg) phi(deg) v_z(m)
//     time(ns) PID POI_edep_fraction edep(eV) x y z(m) Plane Ring Pad Z_to_GEM(m)
//   One row per pulse; a pad may appear several times in an event (see DigiSimpleFarm).

#include <TROOT.h>
#include <iostream>
#include <fstream>
#include <TChainElement.h>
#include <TMath.h>
#include <TH2Poly.h>
#include <TRandom3.h>
#include <string>
#include <TString.h>
#include <TObjArray.h>
#include <TObjString.h>
#include <vector>
#include <algorithm>
#include <cmath>
#include <stdexcept>

#include "g4sbs_tree_acqu_light.C"
#include "GetPadLoadedQuick.cpp"
#include "PadPulses.h"
#include "SignalTracks.h"

using namespace std;

//==============================================================================
// GAS AND GEM PARAMETERS (He:CH4 70:30, same values as DigiSimpleFarm)
const Double_t W_He  = 41.3;                        // eV per ion pair, PDG
const Double_t W_CH4 = 30.0;                        // eV per ion pair, PDG
const Double_t W_mix = 0.7*W_He + 0.3*W_CH4;        // = 37.91 eV
const Double_t DT = 0.015;                          // transverse diffusion, sqrt(cm), drift (1.2 kV/cm)
const Double_t DL = 0.015;                          // longitudinal diffusion, sqrt(cm), drift
const Double_t DriftVelocity = 32.1;                // um/ns
const Double_t DT_GEM = 0.0263103;                  // sqrt(cm), GEM gaps (3.4 kV/cm)
const Double_t DL_GEM = 0.014468;                   // sqrt(cm), GEM gaps
const Double_t GEMGap = 0.1;                        // cm, per gap
const Int_t    nGEM   = 2;                          // double GEM
const Int_t    GEMGain = 1000;                      // only used for the charge in fC (info)
const Double_t eCharge_fC = 1.60217662e-4;          // electron charge in fC
// Cap on simulated electrons per hit (each carries E/n). Only deposits above
// 2000*37.91 eV = 76 keV are affected; it changes granularity, not the mean.
const Int_t    MaxElectrons = 2000;
// A hit whose cloud stays > NSigmaInside sigma away from every edge of its pad
// is put entirely on that pad without simulating electrons (pure speed-up;
// the charge outside 5 sigma is < 3e-7 of the total).
const Double_t NSigmaInside = 5.0;

// Run statistics
struct ShareStats {
  Long64_t nhits = 0, nshortcut = 0, nshared = 0, nelectrons = 0;
  Double_t Ein = 0., Elost = 0.;   // GeV
  Long64_t npads_sum = 0;
};
static ShareStats Stats;

static TRandom3 RandDiff(0);     // diffusion random numbers
static Int_t VerboseHits = 0;    // number of hits to print in detail
static Double_t DiffScale = 1.0; // multiplies all diffusion widths (0 = no sharing, for validation)

Double_t ZtoGEM(Double_t zpos, Int_t planeid);

//==============================================================================
// Ring and pad of a point (mm) in the pad plane, with the same convention as
// GetPadLoadedSuperQuick: pad IDs label centres, odd rings shifted by half a pitch.
// Optionally returns the angle (rad) of the point measured from the low-phi edge
// of its pad, in [0, pitch).
inline bool RingPadXY(Double_t x, Double_t y, Int_t& ring, Int_t& pad, Double_t* into_pad = nullptr){
  const Double_t R = std::hypot(x, y);
  if(!std::isfinite(R) || R<Rin || R>=Rout) return false;
  ring = Int_t(std::floor((R-Rin)/Rpad));
  if(ring<0 || ring>=nRings) return false;
  const Double_t pitch = 2.0*std::acos(-1.0)/nPads;
  const Double_t u = std::atan2(y, x)/pitch - 0.5*(ring%2) + 0.5;  // in pitch units from low edge of pad 0
  const Double_t fl = std::floor(u);
  pad = ((Int_t(fl) % nPads) + nPads) % nPads;
  if(into_pad) *into_pad = (u - fl)*pitch;
  return true;
}

//==============================================================================
// Put one Geant4 hit on the pads with charge sharing.
//   edep [GeV], x,y,z [m], t0hit [ns] = background offset + Geant4 time
//   pid, poi: as in DigiSimpleFarm (poi = proton of the TDIS signal event)
// Appends one PadDeposit per touched pad to pad_hits. Returns false if the hit
// centre is outside the readout (hit skipped, as in DigiSimpleFarm).
bool DepositHit(vector<vector<PadDeposit>>& pad_hits,
                Double_t edep, Double_t x, Double_t y, Double_t z,
                Double_t t0hit, Int_t pid, bool poi){
  Int_t plane, ring0, pad0;
  if(!GetPadLoadedSuperQuick(x*1000.0, y*1000.0, z*1000.0, plane, ring0, pad0)) return false;

  // drift to the readout plane
  const Double_t ztogem = ZtoGEM(z*1000.0, plane)/10.0;           // cm
  const Double_t tcentre = t0hit + ztogem*1.0e4/DriftVelocity;    // ns

  // diffusion: drift gap + nGEM GEM gaps, added in quadrature (Gaussian convolution)
  const Double_t sigT = DiffScale*sqrt(DT*DT*ztogem + nGEM*DT_GEM*DT_GEM*GEMGap)*10.0;  // mm
  const Double_t sigL = DiffScale*sqrt(DL*DL*ztogem + nGEM*DL_GEM*DL_GEM*GEMGap);       // cm
  const Double_t sigt = sigL*1.0e4/DriftVelocity;                                        // ns

  // number of primary electrons
  const Double_t Ne_mean = edep*1.e9/W_mix;
  Int_t ne = TMath::Max(1, (Int_t)TMath::Nint(Ne_mean));
  if(ne>MaxElectrons) ne = MaxElectrons;
  const Double_t e_per_el = edep/ne;                               // GeV carried per electron

  Stats.nhits++; Stats.Ein += edep;

  // pads touched by this hit
  struct PadShare { Int_t ring, pad; Double_t e, tsum; Int_t n; };
  PadShare shares[64]; Int_t nshares = 0;

  // distance (mm) from the hit to the 4 edges of its pad
  const Double_t xmm = x*1000.0, ymm = y*1000.0;
  const Double_t R = std::hypot(xmm, ymm);
  const Double_t pitch = 2.0*std::acos(-1.0)/nPads;
  Double_t a = 0.; Int_t rtmp, ptmp;
  RingPadXY(xmm, ymm, rtmp, ptmp, &a);
  const Double_t dmin = TMath::Min(TMath::Min(R-(Rin+ring0*Rpad), Rin+(ring0+1)*Rpad-R),
                                   R*TMath::Min(a, pitch-a));

  if(dmin > NSigmaInside*sigT){
    // whole cloud on one pad; mean time of ne electrons has spread sigt/sqrt(ne)
    const Double_t t = sigt>0. ? tcentre + RandDiff.Gaus(0., sigt/sqrt((Double_t)ne)) : tcentre;
    shares[0] = {ring0, pad0, edep, t, 1};
    nshares = 1;
    Stats.nshortcut++;
  }else{
    Stats.nelectrons += ne;
    for(Int_t ie=0; ie<ne; ie++){
      const Double_t xe = xmm + RandDiff.Gaus(0., sigT);
      const Double_t ye = ymm + RandDiff.Gaus(0., sigT);
      const Double_t te = tcentre + RandDiff.Gaus(0., sigt);
      Int_t r, p;
      if(!RingPadXY(xe, ye, r, p)){ Stats.Elost += e_per_el; continue; } // left the readout
      Int_t k = 0;
      while(k<nshares && !(shares[k].ring==r && shares[k].pad==p)) k++;
      if(k==nshares){
        if(nshares==64) continue; // cannot happen for sigma << pad size
        shares[k] = {r, p, 0., 0., 0}; nshares++;
      }
      shares[k].e += e_per_el; shares[k].tsum += te; shares[k].n++;
    }
    if(nshares>1) Stats.nshared++;
  }
  Stats.npads_sum += nshares;

  if(VerboseHits>0){
    VerboseHits--;
    printf("HIT pid %d POI %d E=%.2f eV x=%.3f y=%.3f z=%.3f mm R=%.3f plane %d ring %d pad %d\n"
           "    drift %.4f cm  sigT %.4f mm  sigt %.2f ns  Ne=%.2f -> %d el.  dmin to pad edge %.3f mm (%.1f sigma) %s\n",
           pid, (int)poi, edep*1.e9, xmm, ymm, z*1e3, R, plane, ring0, pad0,
           ztogem, sigT, sigt, Ne_mean, ne, dmin, sigT>0 ? dmin/sigT : 0., dmin>NSigmaInside*sigT ? "-> single pad" : "-> electrons simulated");
    printf("    charge %.2f fC at gain %d\n", Ne_mean*GEMGain*eCharge_fC, GEMGain);
    for(Int_t k=0; k<nshares; k++)
      printf("    -> ring %d pad %d : %d el.  E=%.2f eV (%.4f)  t=%.2f ns\n", shares[k].ring, shares[k].pad,
             shares[k].n, shares[k].e*1.e9, shares[k].e/edep, shares[k].tsum/shares[k].n);
  }

  // one deposit per touched pad; PID/position/drift are those of the original hit
  for(Int_t k=0; k<nshares; k++){
    const Int_t channel = (plane*nRings + shares[k].ring)*nPads + shares[k].pad;
    pad_hits[channel].push_back({shares[k].tsum/shares[k].n, shares[k].e, pid, poi, x, y, z, ztogem});
  }
  return true;
}

// Loop over all mTPC hits of one g4sbs entry. signal_tracks: track IDs whose
// deposits count as signal (empty for background entries).
void DepositTreeHits(vector<vector<PadDeposit>>& pad_hits, g4sbs_tree_acqu_light* T,
                     Double_t acctime0, const std::set<int>& signal_tracks = {}){
  for(int i = 0; i<T->SBS_mTPC_hit_nhits; i++){
    DepositHit(pad_hits, (*T->SBS_mTPC_hit_edep)[i],
               (*T->SBS_mTPC_hit_xhitg)[i], (*T->SBS_mTPC_hit_yhitg)[i], (*T->SBS_mTPC_hit_zhitg)[i],
               acctime0 + (*T->SBS_mTPC_hit_tavg)[i], (*T->SBS_mTPC_hit_pid)[i],
               signal_tracks.count((*T->SBS_mTPC_hit_trid)[i]) > 0);
  }
}

//==============================================================================
// MAIN FUNCTION
void FarmDigiChargeShare(const char* filelist, const char* outpath, const Int_t Nevents = 10000,
                         const Int_t EvStart = 0, const Int_t nVerboseHits = 0,
                         const Double_t diffScale = 1.0, const UInt_t seed = 0){
  VerboseHits = nVerboseHits;
  DiffScale = diffScale;
  Stats = ShareStats();
  double pad_gap_ns = 200.;  // Same-pad arrival window for 80 ns SAMPA shaping.
  bool signal_secondaries = true;  // Count delta rays of the signal proton as signal.

  //---------------------------------------------------------------- read run list
  ifstream configfile(filelist);
  if(!configfile.good()){ cout << "Cannot open " << filelist << endl; return; }
  TChain *C_poi = new TChain("T");
  TChain *C_pqe = new TChain("T");
  TChain *C_pip = new TChain("T");
  TChain *C_pim = new TChain("T");
  TFile* f_beam = nullptr;
  Int_t nprotons_avg = -1, npiplus_avg = -1, npiminus_avg = -1;  // must be set in the runlist
  TH2D* h2D_mTPChits_EvR_electrons = nullptr;
  TH2D* h2D_mTPChits_RvZ_electrons = nullptr;
  TH1D* h1_mTPChits_E_electrons = nullptr;
  TH1D* h1_mTPChits_Z_electrons = nullptr;
  vector<TH1D*> h1_mTPChits_R_electrons;

  TString currentline;
  while( currentline.ReadLine( configfile ) && !currentline.BeginsWith("end_tdis_files") )
    if( !currentline.BeginsWith("#") ) C_poi->Add(currentline);
  while( currentline.ReadLine( configfile ) && !currentline.BeginsWith("end_elastic_files") )
    if( !currentline.BeginsWith("#") ) C_pqe->Add(currentline);
  while( currentline.ReadLine( configfile ) && !currentline.BeginsWith("end_piplus_files") )
    if( !currentline.BeginsWith("#") ) C_pip->Add(currentline);
  while( currentline.ReadLine( configfile ) && !currentline.BeginsWith("end_piminus_files") )
    if( !currentline.BeginsWith("#") ) C_pim->Add(currentline);
  while( currentline.ReadLine( configfile ) && !currentline.BeginsWith("end_beambkgd_files") ){
    if( currentline.BeginsWith("#") ) continue;
    f_beam = TFile::Open(currentline.Data());
    h2D_mTPChits_EvR_electrons = (TH2D*)f_beam->Get("h2D_mTPChits_EvR_electrons");
    h2D_mTPChits_RvZ_electrons = (TH2D*)f_beam->Get("h2D_mTPChits_RvZ_electrons");
    // Same projections as DigiSimpleFarm: x=R for EvR, x=z/y=R for RvZ.
    h1_mTPChits_E_electrons = h2D_mTPChits_EvR_electrons->ProjectionY(
        "h1_mTPChits_E_electrons", 1, h2D_mTPChits_EvR_electrons->GetNbinsX());
    h1_mTPChits_Z_electrons = h2D_mTPChits_RvZ_electrons->ProjectionX(
        "h1_mTPChits_Z_electrons", 1, h2D_mTPChits_RvZ_electrons->GetNbinsY());
    h1_mTPChits_R_electrons.resize(h2D_mTPChits_RvZ_electrons->GetNbinsX());
    for (int bin = 1; bin <= h2D_mTPChits_RvZ_electrons->GetNbinsX(); ++bin)
      h1_mTPChits_R_electrons[bin - 1] = h2D_mTPChits_RvZ_electrons->ProjectionY(
          Form("h1_mTPChits_R_electrons_%d", bin), bin, bin);
  }
  while( currentline.ReadLine( configfile ) && !currentline.BeginsWith("end_config_file") ){
    if( currentline.BeginsWith("#") ) continue;
    TObjArray *tokens = currentline.Tokenize(" ");
    if( tokens->GetEntries() >= 2 ){
      TString skey  = ( (TObjString*) (*tokens)[0] )->GetString();
      TString value = ( (TObjString*) (*tokens)[1] )->GetString();
      if (skey == "pad_gap_ns") {
        if (!value.IsFloat() || !std::isfinite(value.Atof()) || value.Atof() < 0)
          throw std::invalid_argument("pad_gap_ns must be a finite, nonnegative number");
        pad_gap_ns = value.Atof();
      }
      if (skey == "signal_includes_secondaries") {
        if (value != "0" && value != "1")
          throw std::invalid_argument("signal_includes_secondaries must be 0 or 1");
        signal_secondaries = (value == "1");
      }
      if( skey == "nprotons_pertdisevent" ) nprotons_avg = value.Atoi();
      if( skey == "npiplus_pertdisevent"  ) npiplus_avg  = value.Atoi();
      if( skey == "npiminus_pertdisevent" ) npiminus_avg = value.Atoi();
    }
    delete tokens;
  }
  if (nprotons_avg < 0 || npiplus_avg < 0 || npiminus_avg < 0)
    throw std::invalid_argument(Form("%s must set nprotons_pertdisevent, npiplus_pertdisevent "
                                     "and npiminus_pertdisevent", filelist));
  if( !h1_mTPChits_Z_electrons ){
    cout << "No beam background file in " << filelist << ", exiting." << endl;
    return;
  }

  // seed != 0 makes the run reproducible (mixing, beam sampling and diffusion)
  TRandom3 RandomVar(seed);
  if(seed!=0){ gRandom->SetSeed(seed); RandDiff.SetSeed(seed+1); }

  g4sbs_tree_acqu_light *T_poi = new g4sbs_tree_acqu_light(C_poi);
  g4sbs_tree_acqu_light *T_pqe = new g4sbs_tree_acqu_light(C_pqe);
  g4sbs_tree_acqu_light *T_pip = new g4sbs_tree_acqu_light(C_pip);
  g4sbs_tree_acqu_light *T_pim = new g4sbs_tree_acqu_light(C_pim);

  Long64_t NEventsChain = C_poi->GetEntries();
  Long64_t Npqe_total = C_pqe->GetEntries();
  Long64_t Npip_total = C_pip->GetEntries();
  Long64_t Npim_total = C_pim->GetEntries();
  cout << "Signal events in chain: " << NEventsChain << "; elastic " << Npqe_total
       << ", pi+ " << Npip_total << ", pi- " << Npim_total << endl;
  cout << "Charge sharing: W = " << W_mix << " eV, DT = " << DT << " sqrt(cm), DT_GEM = " << DT_GEM
       << " sqrt(cm) x " << nGEM << " gaps of " << GEMGap << " cm, diffusion scale " << DiffScale
       << ", pad_gap_ns " << pad_gap_ns << ", delta rays as signal " << signal_secondaries << endl;

  TString txtfile = Form("%s/mTPCdig_chargeshare_firstevt%d_Nevts%d.txt", outpath, EvStart, Nevents);
  ofstream TxtFileOut(txtfile.Data());

  Long64_t ipqe_global = 0, ipip_global = 0, ipim_global = 0;

  //---------------------------------------------------------------- event loop
  // Stop at the end of the signal chain instead of re-reading its last entry.
  for(Int_t ev_poi=0; ev_poi<Nevents && EvStart+ev_poi<NEventsChain; ev_poi++){
    T_poi->GetEntry(EvStart+ev_poi);
    if (ev_poi % 100 == 0) cout << ev_poi << "/" << NEventsChain << endl;
    if(T_poi->SBS_mTPC_hit_nhits<4) continue; // very minimum number of hits

    // Global signal-chain entry, so frames from different jobs stay distinct and traceable.
    TxtFileOut << "Event " << right << EvStart+ev_poi << "\n";
    TxtFileOut << "\t" << right << T_poi->ev_tdis_p2p*sin(T_poi->ev_tdis_p2th*TMath::DegToRad())
               << "\t" << right << T_poi->ev_tdis_p2th
               << "\t" << right << T_poi->ev_tdis_p2ph
               << "\t" << right << T_poi->ev_vz << "\n";
    if( strstr(filelist, "d2")!=nullptr ){
      TxtFileOut << "\t" << right << T_poi->ev_tdis_p1p*sin(T_poi->ev_tdis_p1th*TMath::DegToRad())
                 << "\t" << right << T_poi->ev_tdis_p1th
                 << "\t" << right << T_poi->ev_tdis_p1ph
                 << "\t" << right << T_poi->ev_vz << "\n";
    }

    // Collect arrivals on the common clock before forming pulses across all sources.
    vector<vector<PadDeposit>> pad_hits(nPlanes * nRings * nPads);

    // signal event: no time offset
    DepositTreeHits(pad_hits, T_poi, 0.0,
                    SignalTracks(*T_poi->SBS_mTPC_hit_trid, *T_poi->SBS_mTPC_hit_mid,
                                 *T_poi->SBS_mTPC_hit_pid, signal_secondaries));

    // elastic protons
    Int_t nprotons_gen = RandomVar.Poisson(nprotons_avg);
    for(Int_t i=0; i<nprotons_gen; i++){
      if(ipqe_global>=Npqe_total){
        cout << " POI Evt: " << ev_poi << " elastic proton index beyond available: rolling back to 0" << endl;
        ipqe_global = 0;
      }
      T_pqe->GetEntry(ipqe_global++);
      DepositTreeHits(pad_hits, T_pqe, RandomVar.Uniform(-1000., 1000.));
    }
    // pi+
    Int_t npiplus_gen = RandomVar.Poisson(npiplus_avg);
    for(Int_t i=0; i<npiplus_gen; i++){
      if(ipip_global>=Npip_total){
        cout << " POI Evt: " << ev_poi << " pi+ index beyond available: rolling back to 0" << endl;
        ipip_global = 0;
      }
      T_pip->GetEntry(ipip_global++);
      DepositTreeHits(pad_hits, T_pip, RandomVar.Uniform(-1000., 1000.));
    }
    // pi-
    Int_t npiminus_gen = RandomVar.Poisson(npiminus_avg);
    for(Int_t i=0; i<npiminus_gen; i++){
      if(ipim_global>=Npim_total){
        cout << " POI Evt: " << ev_poi << " pi- index beyond available: rolling back to 0" << endl;
        ipim_global = 0;
      }
      T_pim->GetEntry(ipim_global++);
      DepositTreeHits(pad_hits, T_pim, RandomVar.Uniform(-1000., 1000.));
    }
    // beam electrons, sampled from the histograms (same call order as DigiSimpleFarm)
    Int_t nbeam = RandomVar.Poisson(h1_mTPChits_Z_electrons->Integral());
    for(Int_t i=0; i<nbeam; i++){
      Double_t acctime0 = RandomVar.Uniform(-1000.0, 1000.0);
      Double_t edep = h1_mTPChits_E_electrons->GetRandom()*1.e-9; // eV histogram -> GeV
      Double_t hitz = h1_mTPChits_Z_electrons->GetRandom();
      Int_t binz = h2D_mTPChits_RvZ_electrons->GetXaxis()->FindBin(hitz);
      Double_t hitr = h1_mTPChits_R_electrons[binz-1]->GetRandom();
      Double_t hitphi = RandomVar.Uniform(0.0, 6.283185307);
      DepositHit(pad_hits, edep, hitr*cos(hitphi), hitr*sin(hitphi), hitz, acctime0, 11, false);
    }

    // one row per pulse, same format as DigiSimpleFarm
    for (int plane = 0; plane < nPlanes; ++plane) {
      for (int ring = 0; ring < nRings; ++ring) {
        for (int pad = 0; pad < nPads; ++pad) {
          auto& hits = pad_hits[(plane * nRings + ring) * nPads + pad];
          for (const auto& pulse : CombinePadSignals(hits, pad_gap_ns)) {
            const auto& rep = pulse.representative;
            TxtFileOut << "\t" << pulse.time_ns << "\t" << rep.pid
                       << "\t" << pulse.poi_energy_GeV / pulse.energy_GeV
                       << "\t" << pulse.energy_GeV * 1.e9  // output in eV
                       << "\t" << rep.x_m << "\t" << rep.y_m << "\t" << rep.z_m
                       << "\t" << plane << "\t" << ring << "\t" << pad
                       << "\t" << rep.drift_cm / 100. << "\n";
          }
        }
      }
    }
  } //---------------------------------------------------------------- end event loop

  TxtFileOut.close();

  cout << endl << "Charge sharing summary:" << endl
       << "  hits on the readout           " << Stats.nhits << endl
       << "  hits put on one pad directly  " << Stats.nshortcut
       << " (" << 100.0*Stats.nshortcut/TMath::Max(1LL, Stats.nhits) << "%)" << endl
       << "  hits shared over >1 pad       " << Stats.nshared
       << " (" << 100.0*Stats.nshared/TMath::Max(1LL, Stats.nhits) << "%)" << endl
       << "  mean pads per hit             " << (Double_t)Stats.npads_sum/TMath::Max(1LL, Stats.nhits) << endl
       << "  electrons simulated           " << Stats.nelectrons << endl
       << "  energy diffused out of readout " << 100.0*Stats.Elost/TMath::Max(1e-30, Stats.Ein) << "%" << endl
       << "Output: " << txtfile << endl;
}

//==============================================================================
// Drift distance (mm) from z (mm) to the TDIS readout plane of its drift volume.
Double_t ZtoGEM(Double_t zpos, Int_t planeid){
  return std::abs(zpos - ReadoutZ[planeid]);
}
