// EventDisplay.C
//
// Interactive display of digitised mTPC frames (output of DigiSimpleFarm or
// FarmDigiChargeShare) together with the Geant4 steps of the signal event.
//
//   root -l 'EventDisplay.C+("frames.txt", "tdis_h2_runlist.txt")'
//   root -l 'EventDisplay.C+("frames.txt", "tdis_h2_runlist.txt", 1234)'   // open at Event 1234
//
// The text file gives the pad pulses of each frame; the runlist gives the signal
// g4sbs files, and "Event N" is read as entry N of that chain (frames written by
// the producers since FIXES.md section 8 carry the global entry number).
//
// Left : end view (x-y) of the pad plane. Each lit pad is coloured by the signal
//        (POI) energy fraction of its pulse: signal (>= 0.99), mixed, background (0).
// Right: side view, R against z reconstructed from the pulse time
//        (z = readout plane +- drift velocity x time, signal at t = 0).
// Markers: Geant4 steps of the signal event, at their true positions:
//        proton (black), its delta rays and other descendants (magenta),
//        other particles of the signal event (green).
//
// Buttons on the canvas, or keys with the mouse over the canvas:
//   n / p  next / previous frame       b  background pads on / off
//   w      readout window on / off     l  planes in the end view: track planes, all, 0..9
//   s      side view: track sector / all azimuths
// From the ROOT prompt: ed_next(), ed_prev(), ed_go(N), ed_save("file.png").
//
// Batch (no window): writes one PNG per frame
//   root -b -q 'EventDisplay.C+("frames.txt", "tdis_h2_runlist.txt", -1, "png_dir", 10)'

#include <TROOT.h>
#include <TStyle.h>
#include <TCanvas.h>
#include <TPad.h>
#include <TH2Poly.h>
#include <TH2D.h>
#include <TGraph.h>
#include <TEllipse.h>
#include <TLine.h>
#include <TLatex.h>
#include <TPaveText.h>
#include <TLegend.h>
#include <TButton.h>
#include <TChain.h>
#include <TString.h>
#include <TSystem.h>
#include <Buttons.h>
#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>
#include <map>
#include <array>
#include <cmath>

#include "g4sbs_tree_acqu_light.C"
#include "GetPadLoadedQuick.cpp"
#include "SignalTracks.h"

using namespace std;

namespace ed {

const double kDriftVel = 0.0321;              // mm/ns, as in the producers
const double kDriftLen = 50.0;                // mm per drift volume
// Readout window: full drift (50 mm / 32.1 um/ns = 1557.6 ns) plus margin for the
// Geant4 time of flight, so deposits next to a cathode stay inside.
const double kTmax = 1600.;
const double kPitch = 2.0 * M_PI / nPads;
const int kColBG = kAzure - 9, kColMix = kOrange + 1, kColSig = kRed + 1;

struct Pulse { double t, frac, E, x, y, z, zg; int pid, plane, ring, pad; };
struct Frame { long id = -1; vector<array<double, 4>> kin; vector<Pulse> pulses; };
struct Step { double x, y, z; int kind; };   // kind 0 proton, 1 descendant, 2 other

// ------------------------------------------------------------------ state
string gTxt;
ifstream gIn;
vector<pair<long, streampos>> gIndex;         // (event id, offset of its "Event" line)
TChain* gChain = nullptr;
g4sbs_tree_acqu_light* gTree = nullptr;
int gCur = 0;
bool gShowBG = true, gWindow = true, gSector = true;
int gPlaneMode = -2;                           // -2 track planes, -1 all, 0..9 one plane
TCanvas* gC = nullptr;
TPad *gPadXY = nullptr, *gPadRZ = nullptr, *gPadInfo = nullptr, *gPadLeg = nullptr;
TH2Poly* gHXY = nullptr;
TH2D* gHRZ = nullptr;
int gBin[nRings][nPads];
vector<TObject*> gTrash;                       // per-frame graphics, deleted on redraw

int Category(double frac) { return frac <= 0. ? 1 : (frac >= 0.99 ? 3 : 2); }

double ZFromTime(int plane, double t) {        // even planes drift towards lower z
  return (plane % 2 == 0) ? ReadoutZ[plane] + kDriftVel * t : ReadoutZ[plane] - kDriftVel * t;
}

// ------------------------------------------------------------------ input
bool OpenText(const char* txt) {
  gTxt = txt;
  gIn.open(txt);
  if (!gIn) { cout << "Cannot open " << txt << endl; return false; }
  string line;
  streampos pos = gIn.tellg();
  while (getline(gIn, line)) {
    if (line.compare(0, 6, "Event ") == 0) gIndex.push_back({atol(line.c_str() + 6), pos});
    pos = gIn.tellg();
  }
  gIn.clear();
  cout << gIndex.size() << " frames in " << txt << endl;
  return !gIndex.empty();
}

Frame ReadFrame(int i) {
  Frame f;
  f.id = gIndex[i].first;
  gIn.clear();
  gIn.seekg(gIndex[i].second);
  string line;
  getline(gIn, line);                          // "Event N"
  while (getline(gIn, line)) {
    if (line.compare(0, 6, "Event ") == 0) break;
    istringstream ss(line);
    vector<double> v;
    double d;
    while (ss >> d) v.push_back(d);
    if (v.size() == 4) f.kin.push_back({v[0], v[1], v[2], v[3]});
    else if (v.size() == 11)
      f.pulses.push_back({v[0], v[2], v[3], v[4], v[5], v[6], v[10],
                          int(v[1]), int(v[7]), int(v[8]), int(v[9])});
  }
  return f;
}

bool OpenSignalChain(const char* runlist) {
  ifstream in(runlist);
  if (!in) { cout << "Cannot open " << runlist << endl; return false; }
  gChain = new TChain("T");
  TString line;
  while (line.ReadLine(in) && !line.BeginsWith("end_tdis_files"))
    if (!line.BeginsWith("#") && line.Length() > 0) gChain->Add(line);
  gTree = new g4sbs_tree_acqu_light(gChain);
  cout << gChain->GetEntries() << " signal events in the chain" << endl;
  return true;
}

vector<Step> ReadSteps(long id) {
  vector<Step> s;
  if (!gTree || id < 0 || id >= gChain->GetEntries()) return s;
  gTree->GetEntry(id);
  const auto& trid = *gTree->SBS_mTPC_hit_trid;
  const auto& mid = *gTree->SBS_mTPC_hit_mid;
  const auto& pid = *gTree->SBS_mTPC_hit_pid;
  const set<int> desc = SignalTracks(trid, mid, pid, true);
  for (size_t k = 0; k < trid.size(); ++k) {
    const int kind = pid[k] == 2212 ? 0 : (desc.count(trid[k]) ? 1 : 2);
    s.push_back({(*gTree->SBS_mTPC_hit_xhitg)[k] * 1e3, (*gTree->SBS_mTPC_hit_yhitg)[k] * 1e3,
                 (*gTree->SBS_mTPC_hit_zhitg)[k] * 1e3, kind});
  }
  return s;
}

// ------------------------------------------------------------------ histograms
void BuildHistos() {
  gHXY = new TH2Poly("edXY", ";x (mm);y (mm)", -160, 160, -160, 160);
  const int na = 6;
  for (int r = 0; r < nRings; ++r) {
    const double r0 = Rin + r * Rpad, r1 = r0 + Rpad;
    for (int p = 0; p < nPads; ++p) {
      const double c = (p + 0.5 * (r % 2)) * kPitch, lo = c - 0.5 * kPitch;
      double px[2 * na + 2], py[2 * na + 2];
      for (int k = 0; k <= na; ++k) {
        const double a = lo + kPitch * k / na;
        px[k] = r0 * cos(a);                 py[k] = r0 * sin(a);
        px[2 * na + 1 - k] = r1 * cos(a);    py[2 * na + 1 - k] = r1 * sin(a);
      }
      gBin[r][p] = gHXY->AddBin(2 * na + 2, px, py);
    }
  }
  vector<double> redges(nRings + 1);
  for (int r = 0; r <= nRings; ++r) redges[r] = Rin + r * Rpad;
  gHRZ = new TH2D("edRZ", ";z from drift time (mm);R (mm)", 250, -250, 250, nRings, redges.data());
  for (TH1* h : {(TH1*)gHXY, (TH1*)gHRZ}) {
    h->SetStats(0);
    h->SetMinimum(0.5);
    h->SetMaximum(3.5);
    h->SetContour(3);
  }
  gHXY->GetYaxis()->SetTitleOffset(1.3);
}

// ------------------------------------------------------------------ drawing
template <class T> T* Keep(T* o) { gTrash.push_back(o); return o; }

void Draw() {
  for (auto* o : gTrash) delete o;
  gTrash.clear();
  const Frame f = ReadFrame(gCur);
  const vector<Step> steps = ReadSteps(f.id);

  // planes and azimuths of the signal event
  set<int> trackPlanes;
  vector<double> trackPhi;
  for (const auto& s : steps) {
    int pl, r, p;
    if (GetPadLoadedSuperQuick(s.x, s.y, s.z, pl, r, p)) trackPlanes.insert(pl);
    if (s.kind != 2) trackPhi.push_back(atan2(s.y, s.x));
  }
  auto planeShown = [&](int pl) {
    if (gPlaneMode == -1) return true;
    if (gPlaneMode >= 0) return pl == gPlaneMode;
    return trackPlanes.empty() || trackPlanes.count(pl) > 0;
  };
  auto inSector = [&](int r, int p) {
    if (!gSector || trackPhi.empty()) return true;
    const double c = (p + 0.5 * (r % 2)) * kPitch;
    for (double a : trackPhi)
      if (fabs(remainder(c - a, 2 * M_PI)) < 3 * kPitch) return true;
    return false;
  };

  gHXY->ClearBinContents();
  gHRZ->Reset();
  int n[4] = {0, 0, 0, 0};
  double eSig = 0, eTot = 0;
  for (const auto& q : f.pulses) {
    if (gWindow && (q.t < 0 || q.t > kTmax)) continue;
    const int cat = Category(q.frac);
    if (cat == 1 && !gShowBG) continue;
    n[cat]++;
    eSig += q.frac * q.E;
    eTot += q.E;
    if (planeShown(q.plane)) {
      const int b = gBin[q.ring][q.pad];
      if (gHXY->GetBinContent(b) < cat) gHXY->SetBinContent(b, cat);
    }
    if (inSector(q.ring, q.pad)) {
      const int b = gHRZ->FindBin(ZFromTime(q.plane, q.t), Rin + (q.ring + 0.5) * Rpad);
      if (gHRZ->GetBinContent(b) < cat) gHRZ->SetBinContent(b, cat);
    }
  }

  // graphs of the true steps
  TGraph* gxy[3]; TGraph* grz[3];
  const int mcol[3] = {kBlack, kMagenta + 1, kGreen + 2}, mst[3] = {20, 24, 25};
  for (int k = 0; k < 3; ++k) {
    gxy[k] = Keep(new TGraph()); grz[k] = Keep(new TGraph());
    for (auto* g : {gxy[k], grz[k]}) { g->SetMarkerColor(mcol[k]); g->SetMarkerStyle(mst[k]); g->SetMarkerSize(0.7); }
  }
  for (const auto& s : steps) {
    int pl, r, p;
    const bool inGas = GetPadLoadedSuperQuick(s.x, s.y, s.z, pl, r, p);
    if (!inGas || planeShown(pl)) gxy[s.kind]->AddPoint(s.x, s.y);
    grz[s.kind]->AddPoint(s.z, hypot(s.x, s.y));
  }

  // ---- end view
  gPadXY->cd();
  gPadXY->Clear();
  TString pl = gPlaneMode == -2 ? "planes crossed by the track" : gPlaneMode == -1 ? "all planes" : Form("plane %d", gPlaneMode);
  gHXY->SetTitle(Form("End view, %s;x (mm);y (mm)", pl.Data()));
  gHXY->Draw("col");
  for (double rad : {Rin, Rout}) {               // edges of the pad plane
    auto* e = Keep(new TEllipse(0, 0, rad));
    e->SetFillStyle(0); e->SetLineColor(kGray + 1); e->Draw();
  }
  for (int k = 0; k < 3; ++k) if (gxy[k]->GetN()) gxy[k]->Draw("P");

  // ---- side view
  gPadRZ->cd();
  gPadRZ->Clear();
  gHRZ->SetTitle(Form("Side view, %s;z from drift time (mm);R (mm)", gSector && !trackPhi.empty() ? "pads within #pm3 pads of the track azimuth" : "all azimuths"));
  gHRZ->Draw("col");
  for (int i = 0; i < nPlanes; ++i) {
    auto* l = Keep(new TLine(ReadoutZ[i], Rin, ReadoutZ[i], Rout));
    l->SetLineColor(kGray + 2); l->Draw();
    if (i % 2 == 0) {
      auto* c = Keep(new TLine(-200 + 100 * (i / 2), Rin, -200 + 100 * (i / 2), Rout));
      c->SetLineColor(kGray); c->SetLineStyle(2); c->Draw();
    }
  }
  for (int k = 0; k < 3; ++k) if (grz[k]->GetN()) grz[k]->Draw("P");
  gPadLeg->cd();
  gPadLeg->Clear();
  auto* leg = Keep(new TLegend(0.0, 0.0, 1.0, 1.0));
  leg->SetNColumns(2);
  leg->SetBorderSize(0);
  leg->SetTextSize(0.2);
  const char* catName[3] = {"background pad", "mixed pad", "signal pad (#geq 99%)"};
  const int catCol[3] = {kColBG, kColMix, kColSig};
  for (int k = 0; k < 3; ++k) {
    auto* h = Keep(new TH1D(Form("edleg%d", k), "", 1, 0, 1));
    h->SetFillColor(catCol[k]); h->SetLineColor(catCol[k]);
    leg->AddEntry(h, catName[k], "f");
  }
  leg->AddEntry(grz[0], "G4 proton step", "p");
  leg->AddEntry(grz[1], "G4 delta ray step", "p");
  leg->AddEntry(grz[2], "G4 other particle", "p");
  leg->Draw();

  // ---- info line
  gPadInfo->cd();
  gPadInfo->Clear();
  auto* t = Keep(new TLatex());
  t->SetNDC(); t->SetTextSize(0.20); t->SetTextFont(42);
  TString kin = f.kin.empty() ? TString("") :
      Form("p_{T} = %.3f GeV/c, #theta = %.1f#circ, #phi = %.1f#circ, v_{z} = %.1f mm",
           f.kin[0][0], f.kin[0][1], f.kin[0][2], 1e3 * f.kin[0][3]);
  t->DrawLatex(0.005, 0.68, Form("#bf{Event %ld}  (frame %d of %zu)   %s", f.id, gCur + 1, gIndex.size(), kin.Data()));
  t->DrawLatex(0.005, 0.38, Form("pulses: %d signal, %d mixed, %d bg;  energy: signal %.1f keV, other %.0f keV;  %zu G4 steps",
                                 n[3], n[2], n[1], 1e-3 * eSig, 1e-3 * (eTot - eSig), steps.size()));
  t->DrawLatex(0.005, 0.08, Form("readout window 0-%.0f ns: %s   background: %s   keys n/p b w l s",
                                 kTmax, gWindow ? "on" : "off (all pulses)", gShowBG ? "shown" : "hidden"));
  if (steps.empty() && f.id >= 0)
    t->DrawLatex(0.62, 0.68, "#color[2]{no G4 steps: is Event N the global chain entry?}");

  gC->cd();
  gC->Modified();
  gC->Update();
}

void Setup() {
  gStyle->SetOptStat(0);
  gStyle->SetTitleFontSize(0.04);
  Int_t cols[3] = {kColBG, kColMix, kColSig};
  gStyle->SetPalette(3, cols);
  BuildHistos();
  gC = new TCanvas("edC", "mTPC event display", 1500, 820);
  gPadInfo = new TPad("edInfo", "", 0.0, 0.90, 0.56, 1.0);
  gPadLeg = new TPad("edLeg", "", 0.56, 0.90, 0.80, 1.0);
  gPadXY = new TPad("edXY", "", 0.0, 0.0, 0.43, 0.90);
  gPadRZ = new TPad("edRZ", "", 0.43, 0.0, 1.0, 0.90);
  gPadXY->SetRightMargin(0.03); gPadXY->SetLeftMargin(0.13);
  gPadRZ->SetRightMargin(0.01); gPadRZ->SetLeftMargin(0.10);
  gHRZ->GetYaxis()->SetTitleOffset(1.15);
  for (auto* p : {gPadInfo, gPadLeg, gPadXY, gPadRZ}) { gC->cd(); p->Draw(); }
  gC->cd();
  const char* lab[6] = {"< Prev", "Next >", "BG", "Window", "Planes", "Sector"};
  const char* cmd[6] = {"ed_prev()", "ed_next()", "ed_toggle_bg()", "ed_toggle_window()", "ed_cycle_planes()", "ed_toggle_sector()"};
  for (int i = 0; i < 6; ++i) {
    const double x0 = 0.805 + (i % 3) * 0.065, y0 = i < 3 ? 0.952 : 0.904;
    auto* b = new TButton(lab[i], cmd[i], x0, y0, x0 + 0.062, y0 + 0.044);
    b->SetTextSize(0.4);
    b->Draw();
  }
  gC->Connect("ProcessedEvent(Int_t,Int_t,Int_t,TObject*)", nullptr, nullptr,
              "ed_key(Int_t,Int_t,Int_t,TObject*)");
}

} // namespace ed

// ------------------------------------------------------------------ commands
void ed_go_index(int i) {
  if (ed::gIndex.empty()) return;
  ed::gCur = std::max(0, std::min<int>(i, ed::gIndex.size() - 1));
  ed::Draw();
}
void ed_next() { ed_go_index(ed::gCur + 1); }
void ed_prev() { ed_go_index(ed::gCur - 1); }
void ed_go(long id) {
  for (size_t i = 0; i < ed::gIndex.size(); ++i)
    if (ed::gIndex[i].first == id) { ed_go_index(i); return; }
  cout << "Event " << id << " is not in " << ed::gTxt << endl;
}
void ed_toggle_bg() { ed::gShowBG = !ed::gShowBG; ed::Draw(); }
void ed_toggle_window() { ed::gWindow = !ed::gWindow; ed::Draw(); }
void ed_toggle_sector() { ed::gSector = !ed::gSector; ed::Draw(); }
void ed_cycle_planes() { ed::gPlaneMode = ed::gPlaneMode >= nPlanes - 1 ? -2 : ed::gPlaneMode + 1; ed::Draw(); }
void ed_save(const char* file) { ed::gC->SaveAs(file); }
void ed_key(Int_t event, Int_t px, Int_t, TObject*) {
  if (event != kKeyPress) return;
  switch (px) {
    case 'n': ed_next(); break;
    case 'p': ed_prev(); break;
    case 'b': ed_toggle_bg(); break;
    case 'w': ed_toggle_window(); break;
    case 'l': ed_cycle_planes(); break;
    case 's': ed_toggle_sector(); break;
  }
}

// ------------------------------------------------------------------ entry point
void EventDisplay(const char* txt, const char* runlist, long first_event = -1,
                  const char* png_dir = "", int n_png = 0) {
  if (!ed::OpenText(txt) || !ed::OpenSignalChain(runlist)) return;
  const bool batch = png_dir && *png_dir && n_png > 0;
  if (batch) gROOT->SetBatch(kTRUE);
  ed::Setup();
  if (first_event >= 0) ed_go(first_event); else ed_go_index(0);
  if (!batch) return;
  gSystem->mkdir(png_dir, kTRUE);
  for (int k = 0; k < n_png && ed::gCur < (int)ed::gIndex.size(); ++k) {
    ed_save(Form("%s/event_%ld.png", png_dir, ed::gIndex[ed::gCur].first));
    if (k + 1 >= n_png || ed::gCur + 1 >= (int)ed::gIndex.size()) break;
    ed_next();
  }
}
