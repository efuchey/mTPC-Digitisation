//////////////////////////////////////////////////////////
// This class has been automatically generated on
// Mon Oct 12 11:53:53 2026 by ROOT version 6.30/04
// from TTree T/Geant4 SBS Simulation
// found on file: /volatile/halla/sbs/efuchey/tdis_h2_beambkgd_4.7T_20260922/tdis_h2_beambkgd_4.7T_job_0.root
//////////////////////////////////////////////////////////

#ifndef mtpc_tree_h
#define mtpc_tree_h

#include <TROOT.h>
#include <TChain.h>
#include <TFile.h>

// Header file for the classes stored in the TTree if any.
#include "vector"
#include "vector"

class mtpc_tree {
public :
   TTree          *fChain;   //!pointer to the analyzed TTree or TChain
   Int_t           fCurrent; //!current Tree number in a TChain

// Fixed size dimensions of array or collections stored in the TTree if any.

   // Declaration of leaf types
   Double_t        ev_count;
   Double_t        ev_rate;
   Double_t        ev_solang;
   Double_t        ev_sigma;
   Double_t        ev_W2;
   Double_t        ev_xbj;
   Double_t        ev_Q2;
   Double_t        ev_th;
   Double_t        ev_ph;
   Double_t        ev_Aperp;
   Double_t        ev_Apar;
   Double_t        ev_Pt;
   Double_t        ev_Pl;
   Double_t        ev_vx;
   Double_t        ev_vy;
   Double_t        ev_vz;
   Double_t        ev_ep;
   Double_t        ev_np;
   Double_t        ev_epx;
   Double_t        ev_epy;
   Double_t        ev_epz;
   Double_t        ev_npx;
   Double_t        ev_npy;
   Double_t        ev_npz;
   Double_t        ev_nth;
   Double_t        ev_nph;
   Double_t        ev_pmperp;
   Double_t        ev_pmpar;
   Double_t        ev_pmparsm;
   Double_t        ev_z;
   Double_t        ev_phperp;
   Double_t        ev_phih;
   Double_t        ev_phiS;
   Double_t        ev_thetaS;
   Double_t        ev_MX2;
   Double_t        ev_Sx;
   Double_t        ev_Sy;
   Double_t        ev_Sz;
   Double_t        ev_s;
   Double_t        ev_t;
   Double_t        ev_u;
   Double_t        ev_costhetaCM;
   Double_t        ev_Egamma;
   Int_t           ev_nucl;
   Int_t           ev_fnucl;
   Int_t           ev_hadr;
   Int_t           ev_earmaccept;
   Int_t           ev_harmaccept;
   Double_t        ev_tdis_KE;
   Double_t        ev_tdis_sigmaELA;
   Double_t        ev_tdis_sigmaQE;
   Double_t        ev_tdis_sigmaSIDIS;
   Double_t        ev_tdis_sigmaDIS;
   Double_t        ev_tdis_sigmaTDIS;
   Double_t        ev_tdis_p1p;
   Double_t        ev_tdis_p2p;
   Double_t        ev_tdis_pip;
   Double_t        ev_tdis_p1px;
   Double_t        ev_tdis_p1py;
   Double_t        ev_tdis_p1pz;
   Double_t        ev_tdis_p2px;
   Double_t        ev_tdis_p2py;
   Double_t        ev_tdis_p2pz;
   Double_t        ev_tdis_pipx;
   Double_t        ev_tdis_pipy;
   Double_t        ev_tdis_pipz;
   Double_t        ev_tdis_p1th;
   Double_t        ev_tdis_p1ph;
   Double_t        ev_tdis_p2th;
   Double_t        ev_tdis_p2ph;
   Double_t        ev_tdis_pith;
   Double_t        ev_tdis_piph;
   Double_t        ev_tdis_ya;
   Double_t        ev_tdis_y;
   Double_t        ev_tdis_f2p;
   Double_t        ev_tdis_f2pi;
   Double_t        ev_tdis_ypi;
   Double_t        TargPol;
   Double_t        TargThetaSpin;
   Double_t        TargPhiSpin;
   Double_t        BeamPol;
   Double_t        BeamThetaSpin;
   Double_t        BeamPhiSpin;
   Double_t        Harm_HCALPSTF1_det_esum;
   Int_t           Harm_HCALPSTF1_hit_nhits;
   vector<int>     *Harm_HCALPSTF1_hit_row;
   vector<int>     *Harm_HCALPSTF1_hit_col;
   vector<int>     *Harm_HCALPSTF1_hit_cell;
   vector<int>     *Harm_HCALPSTF1_hit_plane;
   vector<int>     *Harm_HCALPSTF1_hit_wire;
   vector<double>  *Harm_HCALPSTF1_hit_xcell;
   vector<double>  *Harm_HCALPSTF1_hit_ycell;
   vector<double>  *Harm_HCALPSTF1_hit_zcell;
   vector<double>  *Harm_HCALPSTF1_hit_xcellg;
   vector<double>  *Harm_HCALPSTF1_hit_ycellg;
   vector<double>  *Harm_HCALPSTF1_hit_zcellg;
   vector<double>  *Harm_HCALPSTF1_hit_xhit;
   vector<double>  *Harm_HCALPSTF1_hit_yhit;
   vector<double>  *Harm_HCALPSTF1_hit_zhit;
   vector<double>  *Harm_HCALPSTF1_hit_xhitg;
   vector<double>  *Harm_HCALPSTF1_hit_yhitg;
   vector<double>  *Harm_HCALPSTF1_hit_zhitg;
   vector<double>  *Harm_HCALPSTF1_hit_sumedep;
   vector<double>  *Harm_HCALPSTF1_hit_tavg;
   vector<double>  *Harm_HCALPSTF1_hit_trms;
   vector<double>  *Harm_HCALPSTF1_hit_tmin;
   vector<double>  *Harm_HCALPSTF1_hit_tmax;
   vector<int>     *Harm_HCALPSTF1_hit_otridx;
   vector<int>     *Harm_HCALPSTF1_hit_ptridx;
   vector<int>     *Harm_HCALPSTF1_hit_sdtridx;
   Double_t        Harm_HCalScint_det_esum;
   Int_t           Harm_HCalScint_hit_nhits;
   vector<int>     *Harm_HCalScint_hit_row;
   vector<int>     *Harm_HCalScint_hit_col;
   vector<int>     *Harm_HCalScint_hit_cell;
   vector<int>     *Harm_HCalScint_hit_plane;
   vector<int>     *Harm_HCalScint_hit_wire;
   vector<double>  *Harm_HCalScint_hit_xcell;
   vector<double>  *Harm_HCalScint_hit_ycell;
   vector<double>  *Harm_HCalScint_hit_zcell;
   vector<double>  *Harm_HCalScint_hit_xcellg;
   vector<double>  *Harm_HCalScint_hit_ycellg;
   vector<double>  *Harm_HCalScint_hit_zcellg;
   vector<double>  *Harm_HCalScint_hit_xhit;
   vector<double>  *Harm_HCalScint_hit_yhit;
   vector<double>  *Harm_HCalScint_hit_zhit;
   vector<double>  *Harm_HCalScint_hit_xhitg;
   vector<double>  *Harm_HCalScint_hit_yhitg;
   vector<double>  *Harm_HCalScint_hit_zhitg;
   vector<double>  *Harm_HCalScint_hit_sumedep;
   vector<double>  *Harm_HCalScint_hit_tavg;
   vector<double>  *Harm_HCalScint_hit_trms;
   vector<double>  *Harm_HCalScint_hit_tmin;
   vector<double>  *Harm_HCalScint_hit_tmax;
   vector<int>     *Harm_HCalScint_hit_otridx;
   vector<int>     *Harm_HCalScint_hit_ptridx;
   vector<int>     *Harm_HCalScint_hit_sdtridx;
   Int_t           Harm_SBSGEM_hit_nhits;
   vector<int>     *Harm_SBSGEM_hit_plane;
   vector<int>     *Harm_SBSGEM_hit_strip;
   vector<double>  *Harm_SBSGEM_hit_x;
   vector<double>  *Harm_SBSGEM_hit_y;
   vector<double>  *Harm_SBSGEM_hit_z;
   vector<double>  *Harm_SBSGEM_hit_polx;
   vector<double>  *Harm_SBSGEM_hit_poly;
   vector<double>  *Harm_SBSGEM_hit_polz;
   vector<double>  *Harm_SBSGEM_hit_t;
   vector<double>  *Harm_SBSGEM_hit_trms;
   vector<double>  *Harm_SBSGEM_hit_tmin;
   vector<double>  *Harm_SBSGEM_hit_tmax;
   vector<double>  *Harm_SBSGEM_hit_tx;
   vector<double>  *Harm_SBSGEM_hit_ty;
   vector<double>  *Harm_SBSGEM_hit_xin;
   vector<double>  *Harm_SBSGEM_hit_yin;
   vector<double>  *Harm_SBSGEM_hit_zin;
   vector<double>  *Harm_SBSGEM_hit_xout;
   vector<double>  *Harm_SBSGEM_hit_yout;
   vector<double>  *Harm_SBSGEM_hit_zout;
   vector<double>  *Harm_SBSGEM_hit_txp;
   vector<double>  *Harm_SBSGEM_hit_typ;
   vector<double>  *Harm_SBSGEM_hit_xg;
   vector<double>  *Harm_SBSGEM_hit_yg;
   vector<double>  *Harm_SBSGEM_hit_zg;
   vector<int>     *Harm_SBSGEM_hit_trid;
   vector<int>     *Harm_SBSGEM_hit_mid;
   vector<int>     *Harm_SBSGEM_hit_pid;
   vector<double>  *Harm_SBSGEM_hit_vx;
   vector<double>  *Harm_SBSGEM_hit_vy;
   vector<double>  *Harm_SBSGEM_hit_vz;
   vector<double>  *Harm_SBSGEM_hit_p;
   vector<double>  *Harm_SBSGEM_hit_edep;
   vector<double>  *Harm_SBSGEM_hit_beta;
   vector<int>     *Harm_SBSGEM_hit_otridx;
   vector<int>     *Harm_SBSGEM_hit_ptridx;
   vector<int>     *Harm_SBSGEM_hit_sdtridx;
   Int_t           Harm_SBSGEM_Track_ntracks;
   vector<int>     *Harm_SBSGEM_Track_TID;
   vector<int>     *Harm_SBSGEM_Track_PID;
   vector<int>     *Harm_SBSGEM_Track_MID;
   vector<int>     *Harm_SBSGEM_Track_NumHits;
   vector<int>     *Harm_SBSGEM_Track_NumPlanes;
   vector<int>     *Harm_SBSGEM_Track_NDF;
   vector<double>  *Harm_SBSGEM_Track_Chi2fit;
   vector<double>  *Harm_SBSGEM_Track_Chi2true;
   vector<double>  *Harm_SBSGEM_Track_X;
   vector<double>  *Harm_SBSGEM_Track_Y;
   vector<double>  *Harm_SBSGEM_Track_Xp;
   vector<double>  *Harm_SBSGEM_Track_Yp;
   vector<double>  *Harm_SBSGEM_Track_T;
   vector<double>  *Harm_SBSGEM_Track_P;
   vector<double>  *Harm_SBSGEM_Track_Sx;
   vector<double>  *Harm_SBSGEM_Track_Sy;
   vector<double>  *Harm_SBSGEM_Track_Sz;
   vector<double>  *Harm_SBSGEM_Track_Xfit;
   vector<double>  *Harm_SBSGEM_Track_Yfit;
   vector<double>  *Harm_SBSGEM_Track_Xpfit;
   vector<double>  *Harm_SBSGEM_Track_Ypfit;
   vector<int>     *Harm_SBSGEM_Track_otridx;
   vector<int>     *Harm_SBSGEM_Track_ptridx;
   vector<int>     *Harm_SBSGEM_Track_sdtridx;
   Double_t        SBS_mTPC_det_esum;
   Int_t           SBS_mTPC_hit_nhits;
   vector<int>     *SBS_mTPC_hit_cell;
   vector<double>  *SBS_mTPC_hit_xcell;
   vector<double>  *SBS_mTPC_hit_ycell;
   vector<double>  *SBS_mTPC_hit_zcell;
   vector<double>  *SBS_mTPC_hit_xcellg;
   vector<double>  *SBS_mTPC_hit_ycellg;
   vector<double>  *SBS_mTPC_hit_zcellg;
   vector<double>  *SBS_mTPC_hit_xhit;
   vector<double>  *SBS_mTPC_hit_yhit;
   vector<double>  *SBS_mTPC_hit_zhit;
   vector<double>  *SBS_mTPC_hit_xhitg;
   vector<double>  *SBS_mTPC_hit_yhitg;
   vector<double>  *SBS_mTPC_hit_zhitg;
   vector<double>  *SBS_mTPC_hit_edep;
   vector<double>  *SBS_mTPC_hit_tavg;
   vector<double>  *SBS_mTPC_hit_trms;
   vector<double>  *SBS_mTPC_hit_tmin;
   vector<double>  *SBS_mTPC_hit_tmax;
   vector<double>  *SBS_mTPC_hit_hitL;
   vector<double>  *SBS_mTPC_hit_px;
   vector<double>  *SBS_mTPC_hit_py;
   vector<double>  *SBS_mTPC_hit_pz;
   vector<double>  *SBS_mTPC_hit_px_v;
   vector<double>  *SBS_mTPC_hit_py_v;
   vector<double>  *SBS_mTPC_hit_pz_v;
   vector<int>     *SBS_mTPC_hit_trid;
   vector<int>     *SBS_mTPC_hit_mid;
   vector<int>     *SBS_mTPC_hit_pid;
   vector<int>     *SBS_mTPC_hit_otridx;
   vector<int>     *SBS_mTPC_hit_ptridx;
   vector<int>     *SBS_mTPC_hit_sdtridx;
   Double_t        SBS_mTPCHV_det_esum;
   Int_t           SBS_mTPCHV_hit_nhits;
   vector<int>     *SBS_mTPCHV_hit_row;
   vector<int>     *SBS_mTPCHV_hit_col;
   vector<int>     *SBS_mTPCHV_hit_cell;
   vector<int>     *SBS_mTPCHV_hit_plane;
   vector<int>     *SBS_mTPCHV_hit_wire;
   vector<double>  *SBS_mTPCHV_hit_xcell;
   vector<double>  *SBS_mTPCHV_hit_ycell;
   vector<double>  *SBS_mTPCHV_hit_zcell;
   vector<double>  *SBS_mTPCHV_hit_xcellg;
   vector<double>  *SBS_mTPCHV_hit_ycellg;
   vector<double>  *SBS_mTPCHV_hit_zcellg;
   vector<double>  *SBS_mTPCHV_hit_xhit;
   vector<double>  *SBS_mTPCHV_hit_yhit;
   vector<double>  *SBS_mTPCHV_hit_zhit;
   vector<double>  *SBS_mTPCHV_hit_xhitg;
   vector<double>  *SBS_mTPCHV_hit_yhitg;
   vector<double>  *SBS_mTPCHV_hit_zhitg;
   vector<double>  *SBS_mTPCHV_hit_sumedep;
   vector<double>  *SBS_mTPCHV_hit_tavg;
   vector<double>  *SBS_mTPCHV_hit_trms;
   vector<double>  *SBS_mTPCHV_hit_tmin;
   vector<double>  *SBS_mTPCHV_hit_tmax;
   vector<int>     *SBS_mTPCHV_hit_otridx;
   vector<int>     *SBS_mTPCHV_hit_ptridx;
   vector<int>     *SBS_mTPCHV_hit_sdtridx;
   Int_t           OTrack_ntracks;
   vector<int>     *OTrack_TID;
   vector<int>     *OTrack_MID;
   vector<int>     *OTrack_PID;
   vector<int>     *OTrack_MPID;
   vector<double>  *OTrack_posx;
   vector<double>  *OTrack_posy;
   vector<double>  *OTrack_posz;
   vector<double>  *OTrack_momx;
   vector<double>  *OTrack_momy;
   vector<double>  *OTrack_momz;
   vector<double>  *OTrack_polx;
   vector<double>  *OTrack_poly;
   vector<double>  *OTrack_polz;
   vector<double>  *OTrack_Etot;
   vector<double>  *OTrack_T;
   Int_t           PTrack_ntracks;
   vector<int>     *PTrack_TID;
   vector<int>     *PTrack_PID;
   vector<double>  *PTrack_posx;
   vector<double>  *PTrack_posy;
   vector<double>  *PTrack_posz;
   vector<double>  *PTrack_momx;
   vector<double>  *PTrack_momy;
   vector<double>  *PTrack_momz;
   vector<double>  *PTrack_polx;
   vector<double>  *PTrack_poly;
   vector<double>  *PTrack_polz;
   vector<double>  *PTrack_Etot;
   vector<double>  *PTrack_T;
   Int_t           SDTrack_ntracks;
   vector<int>     *SDTrack_TID;
   vector<int>     *SDTrack_MID;
   vector<int>     *SDTrack_PID;
   vector<int>     *SDTrack_MPID;
   vector<double>  *SDTrack_posx;
   vector<double>  *SDTrack_posy;
   vector<double>  *SDTrack_posz;
   vector<double>  *SDTrack_momx;
   vector<double>  *SDTrack_momy;
   vector<double>  *SDTrack_momz;
   vector<double>  *SDTrack_polx;
   vector<double>  *SDTrack_poly;
   vector<double>  *SDTrack_polz;
   vector<double>  *SDTrack_Etot;
   vector<double>  *SDTrack_T;
   vector<double>  *SDTrack_vx;
   vector<double>  *SDTrack_vy;
   vector<double>  *SDTrack_vz;
   vector<double>  *SDTrack_vnx;
   vector<double>  *SDTrack_vny;
   vector<double>  *SDTrack_vnz;
   vector<double>  *SDTrack_vEkin;

   // List of branches
   TBranch        *b_ev;   //!
   TBranch        *b_ev_tdis;   //!
   TBranch        *b_TargPol;   //!
   TBranch        *b_TargThetaSpin;   //!
   TBranch        *b_TargPhiSpin;   //!
   TBranch        *b_BeamPol;   //!
   TBranch        *b_BeamThetaSpin;   //!
   TBranch        *b_BeamPhiSpin;   //!
   TBranch        *b_Harm_HCALPSTF1_det_esum;   //!
   TBranch        *b_Harm_HCALPSTF1_hit_nhits;   //!
   TBranch        *b_Harm_HCALPSTF1_hit_row;   //!
   TBranch        *b_Harm_HCALPSTF1_hit_col;   //!
   TBranch        *b_Harm_HCALPSTF1_hit_cell;   //!
   TBranch        *b_Harm_HCALPSTF1_hit_plane;   //!
   TBranch        *b_Harm_HCALPSTF1_hit_wire;   //!
   TBranch        *b_Harm_HCALPSTF1_hit_xcell;   //!
   TBranch        *b_Harm_HCALPSTF1_hit_ycell;   //!
   TBranch        *b_Harm_HCALPSTF1_hit_zcell;   //!
   TBranch        *b_Harm_HCALPSTF1_hit_xcellg;   //!
   TBranch        *b_Harm_HCALPSTF1_hit_ycellg;   //!
   TBranch        *b_Harm_HCALPSTF1_hit_zcellg;   //!
   TBranch        *b_Harm_HCALPSTF1_hit_xhit;   //!
   TBranch        *b_Harm_HCALPSTF1_hit_yhit;   //!
   TBranch        *b_Harm_HCALPSTF1_hit_zhit;   //!
   TBranch        *b_Harm_HCALPSTF1_hit_xhitg;   //!
   TBranch        *b_Harm_HCALPSTF1_hit_yhitg;   //!
   TBranch        *b_Harm_HCALPSTF1_hit_zhitg;   //!
   TBranch        *b_Harm_HCALPSTF1_hit_sumedep;   //!
   TBranch        *b_Harm_HCALPSTF1_hit_tavg;   //!
   TBranch        *b_Harm_HCALPSTF1_hit_trms;   //!
   TBranch        *b_Harm_HCALPSTF1_hit_tmin;   //!
   TBranch        *b_Harm_HCALPSTF1_hit_tmax;   //!
   TBranch        *b_Harm_HCALPSTF1_hit_otridx;   //!
   TBranch        *b_Harm_HCALPSTF1_hit_ptridx;   //!
   TBranch        *b_Harm_HCALPSTF1_hit_sdtridx;   //!
   TBranch        *b_Harm_HCalScint_det_esum;   //!
   TBranch        *b_Harm_HCalScint_hit_nhits;   //!
   TBranch        *b_Harm_HCalScint_hit_row;   //!
   TBranch        *b_Harm_HCalScint_hit_col;   //!
   TBranch        *b_Harm_HCalScint_hit_cell;   //!
   TBranch        *b_Harm_HCalScint_hit_plane;   //!
   TBranch        *b_Harm_HCalScint_hit_wire;   //!
   TBranch        *b_Harm_HCalScint_hit_xcell;   //!
   TBranch        *b_Harm_HCalScint_hit_ycell;   //!
   TBranch        *b_Harm_HCalScint_hit_zcell;   //!
   TBranch        *b_Harm_HCalScint_hit_xcellg;   //!
   TBranch        *b_Harm_HCalScint_hit_ycellg;   //!
   TBranch        *b_Harm_HCalScint_hit_zcellg;   //!
   TBranch        *b_Harm_HCalScint_hit_xhit;   //!
   TBranch        *b_Harm_HCalScint_hit_yhit;   //!
   TBranch        *b_Harm_HCalScint_hit_zhit;   //!
   TBranch        *b_Harm_HCalScint_hit_xhitg;   //!
   TBranch        *b_Harm_HCalScint_hit_yhitg;   //!
   TBranch        *b_Harm_HCalScint_hit_zhitg;   //!
   TBranch        *b_Harm_HCalScint_hit_sumedep;   //!
   TBranch        *b_Harm_HCalScint_hit_tavg;   //!
   TBranch        *b_Harm_HCalScint_hit_trms;   //!
   TBranch        *b_Harm_HCalScint_hit_tmin;   //!
   TBranch        *b_Harm_HCalScint_hit_tmax;   //!
   TBranch        *b_Harm_HCalScint_hit_otridx;   //!
   TBranch        *b_Harm_HCalScint_hit_ptridx;   //!
   TBranch        *b_Harm_HCalScint_hit_sdtridx;   //!
   TBranch        *b_Harm_SBSGEM_hit_nhits;   //!
   TBranch        *b_Harm_SBSGEM_hit_plane;   //!
   TBranch        *b_Harm_SBSGEM_hit_strip;   //!
   TBranch        *b_Harm_SBSGEM_hit_x;   //!
   TBranch        *b_Harm_SBSGEM_hit_y;   //!
   TBranch        *b_Harm_SBSGEM_hit_z;   //!
   TBranch        *b_Harm_SBSGEM_hit_polx;   //!
   TBranch        *b_Harm_SBSGEM_hit_poly;   //!
   TBranch        *b_Harm_SBSGEM_hit_polz;   //!
   TBranch        *b_Harm_SBSGEM_hit_t;   //!
   TBranch        *b_Harm_SBSGEM_hit_trms;   //!
   TBranch        *b_Harm_SBSGEM_hit_tmin;   //!
   TBranch        *b_Harm_SBSGEM_hit_tmax;   //!
   TBranch        *b_Harm_SBSGEM_hit_tx;   //!
   TBranch        *b_Harm_SBSGEM_hit_ty;   //!
   TBranch        *b_Harm_SBSGEM_hit_xin;   //!
   TBranch        *b_Harm_SBSGEM_hit_yin;   //!
   TBranch        *b_Harm_SBSGEM_hit_zin;   //!
   TBranch        *b_Harm_SBSGEM_hit_xout;   //!
   TBranch        *b_Harm_SBSGEM_hit_yout;   //!
   TBranch        *b_Harm_SBSGEM_hit_zout;   //!
   TBranch        *b_Harm_SBSGEM_hit_txp;   //!
   TBranch        *b_Harm_SBSGEM_hit_typ;   //!
   TBranch        *b_Harm_SBSGEM_hit_xg;   //!
   TBranch        *b_Harm_SBSGEM_hit_yg;   //!
   TBranch        *b_Harm_SBSGEM_hit_zg;   //!
   TBranch        *b_Harm_SBSGEM_hit_trid;   //!
   TBranch        *b_Harm_SBSGEM_hit_mid;   //!
   TBranch        *b_Harm_SBSGEM_hit_pid;   //!
   TBranch        *b_Harm_SBSGEM_hit_vx;   //!
   TBranch        *b_Harm_SBSGEM_hit_vy;   //!
   TBranch        *b_Harm_SBSGEM_hit_vz;   //!
   TBranch        *b_Harm_SBSGEM_hit_p;   //!
   TBranch        *b_Harm_SBSGEM_hit_edep;   //!
   TBranch        *b_Harm_SBSGEM_hit_beta;   //!
   TBranch        *b_Harm_SBSGEM_hit_otridx;   //!
   TBranch        *b_Harm_SBSGEM_hit_ptridx;   //!
   TBranch        *b_Harm_SBSGEM_hit_sdtridx;   //!
   TBranch        *b_Harm_SBSGEM_Track_ntracks;   //!
   TBranch        *b_Harm_SBSGEM_Track_TID;   //!
   TBranch        *b_Harm_SBSGEM_Track_PID;   //!
   TBranch        *b_Harm_SBSGEM_Track_MID;   //!
   TBranch        *b_Harm_SBSGEM_Track_NumHits;   //!
   TBranch        *b_Harm_SBSGEM_Track_NumPlanes;   //!
   TBranch        *b_Harm_SBSGEM_Track_NDF;   //!
   TBranch        *b_Harm_SBSGEM_Track_Chi2fit;   //!
   TBranch        *b_Harm_SBSGEM_Track_Chi2true;   //!
   TBranch        *b_Harm_SBSGEM_Track_X;   //!
   TBranch        *b_Harm_SBSGEM_Track_Y;   //!
   TBranch        *b_Harm_SBSGEM_Track_Xp;   //!
   TBranch        *b_Harm_SBSGEM_Track_Yp;   //!
   TBranch        *b_Harm_SBSGEM_Track_T;   //!
   TBranch        *b_Harm_SBSGEM_Track_P;   //!
   TBranch        *b_Harm_SBSGEM_Track_Sx;   //!
   TBranch        *b_Harm_SBSGEM_Track_Sy;   //!
   TBranch        *b_Harm_SBSGEM_Track_Sz;   //!
   TBranch        *b_Harm_SBSGEM_Track_Xfit;   //!
   TBranch        *b_Harm_SBSGEM_Track_Yfit;   //!
   TBranch        *b_Harm_SBSGEM_Track_Xpfit;   //!
   TBranch        *b_Harm_SBSGEM_Track_Ypfit;   //!
   TBranch        *b_Harm_SBSGEM_Track_otridx;   //!
   TBranch        *b_Harm_SBSGEM_Track_ptridx;   //!
   TBranch        *b_Harm_SBSGEM_Track_sdtridx;   //!
   TBranch        *b_SBS_mTPC_det_esum;   //!
   TBranch        *b_SBS_mTPC_hit_nhits;   //!
   TBranch        *b_SBS_mTPC_hit_cell;   //!
   TBranch        *b_SBS_mTPC_hit_xcell;   //!
   TBranch        *b_SBS_mTPC_hit_ycell;   //!
   TBranch        *b_SBS_mTPC_hit_zcell;   //!
   TBranch        *b_SBS_mTPC_hit_xcellg;   //!
   TBranch        *b_SBS_mTPC_hit_ycellg;   //!
   TBranch        *b_SBS_mTPC_hit_zcellg;   //!
   TBranch        *b_SBS_mTPC_hit_xhit;   //!
   TBranch        *b_SBS_mTPC_hit_yhit;   //!
   TBranch        *b_SBS_mTPC_hit_zhit;   //!
   TBranch        *b_SBS_mTPC_hit_xhitg;   //!
   TBranch        *b_SBS_mTPC_hit_yhitg;   //!
   TBranch        *b_SBS_mTPC_hit_zhitg;   //!
   TBranch        *b_SBS_mTPC_hit_edep;   //!
   TBranch        *b_SBS_mTPC_hit_tavg;   //!
   TBranch        *b_SBS_mTPC_hit_trms;   //!
   TBranch        *b_SBS_mTPC_hit_tmin;   //!
   TBranch        *b_SBS_mTPC_hit_tmax;   //!
   TBranch        *b_SBS_mTPC_hit_hitL;   //!
   TBranch        *b_SBS_mTPC_hit_px;   //!
   TBranch        *b_SBS_mTPC_hit_py;   //!
   TBranch        *b_SBS_mTPC_hit_pz;   //!
   TBranch        *b_SBS_mTPC_hit_px_v;   //!
   TBranch        *b_SBS_mTPC_hit_py_v;   //!
   TBranch        *b_SBS_mTPC_hit_pz_v;   //!
   TBranch        *b_SBS_mTPC_hit_trid;   //!
   TBranch        *b_SBS_mTPC_hit_mid;   //!
   TBranch        *b_SBS_mTPC_hit_pid;   //!
   TBranch        *b_SBS_mTPC_hit_otridx;   //!
   TBranch        *b_SBS_mTPC_hit_ptridx;   //!
   TBranch        *b_SBS_mTPC_hit_sdtridx;   //!
   TBranch        *b_SBS_mTPCHV_det_esum;   //!
   TBranch        *b_SBS_mTPCHV_hit_nhits;   //!
   TBranch        *b_SBS_mTPCHV_hit_row;   //!
   TBranch        *b_SBS_mTPCHV_hit_col;   //!
   TBranch        *b_SBS_mTPCHV_hit_cell;   //!
   TBranch        *b_SBS_mTPCHV_hit_plane;   //!
   TBranch        *b_SBS_mTPCHV_hit_wire;   //!
   TBranch        *b_SBS_mTPCHV_hit_xcell;   //!
   TBranch        *b_SBS_mTPCHV_hit_ycell;   //!
   TBranch        *b_SBS_mTPCHV_hit_zcell;   //!
   TBranch        *b_SBS_mTPCHV_hit_xcellg;   //!
   TBranch        *b_SBS_mTPCHV_hit_ycellg;   //!
   TBranch        *b_SBS_mTPCHV_hit_zcellg;   //!
   TBranch        *b_SBS_mTPCHV_hit_xhit;   //!
   TBranch        *b_SBS_mTPCHV_hit_yhit;   //!
   TBranch        *b_SBS_mTPCHV_hit_zhit;   //!
   TBranch        *b_SBS_mTPCHV_hit_xhitg;   //!
   TBranch        *b_SBS_mTPCHV_hit_yhitg;   //!
   TBranch        *b_SBS_mTPCHV_hit_zhitg;   //!
   TBranch        *b_SBS_mTPCHV_hit_sumedep;   //!
   TBranch        *b_SBS_mTPCHV_hit_tavg;   //!
   TBranch        *b_SBS_mTPCHV_hit_trms;   //!
   TBranch        *b_SBS_mTPCHV_hit_tmin;   //!
   TBranch        *b_SBS_mTPCHV_hit_tmax;   //!
   TBranch        *b_SBS_mTPCHV_hit_otridx;   //!
   TBranch        *b_SBS_mTPCHV_hit_ptridx;   //!
   TBranch        *b_SBS_mTPCHV_hit_sdtridx;   //!
   TBranch        *b_OTrack_ntracks;   //!
   TBranch        *b_OTrack_TID;   //!
   TBranch        *b_OTrack_MID;   //!
   TBranch        *b_OTrack_PID;   //!
   TBranch        *b_OTrack_MPID;   //!
   TBranch        *b_OTrack_posx;   //!
   TBranch        *b_OTrack_posy;   //!
   TBranch        *b_OTrack_posz;   //!
   TBranch        *b_OTrack_momx;   //!
   TBranch        *b_OTrack_momy;   //!
   TBranch        *b_OTrack_momz;   //!
   TBranch        *b_OTrack_polx;   //!
   TBranch        *b_OTrack_poly;   //!
   TBranch        *b_OTrack_polz;   //!
   TBranch        *b_OTrack_Etot;   //!
   TBranch        *b_OTrack_T;   //!
   TBranch        *b_PTrack_ntracks;   //!
   TBranch        *b_PTrack_TID;   //!
   TBranch        *b_PTrack_PID;   //!
   TBranch        *b_PTrack_posx;   //!
   TBranch        *b_PTrack_posy;   //!
   TBranch        *b_PTrack_posz;   //!
   TBranch        *b_PTrack_momx;   //!
   TBranch        *b_PTrack_momy;   //!
   TBranch        *b_PTrack_momz;   //!
   TBranch        *b_PTrack_polx;   //!
   TBranch        *b_PTrack_poly;   //!
   TBranch        *b_PTrack_polz;   //!
   TBranch        *b_PTrack_Etot;   //!
   TBranch        *b_PTrack_T;   //!
   TBranch        *b_SDTrack_ntracks;   //!
   TBranch        *b_SDTrack_TID;   //!
   TBranch        *b_SDTrack_MID;   //!
   TBranch        *b_SDTrack_PID;   //!
   TBranch        *b_SDTrack_MPID;   //!
   TBranch        *b_SDTrack_posx;   //!
   TBranch        *b_SDTrack_posy;   //!
   TBranch        *b_SDTrack_posz;   //!
   TBranch        *b_SDTrack_momx;   //!
   TBranch        *b_SDTrack_momy;   //!
   TBranch        *b_SDTrack_momz;   //!
   TBranch        *b_SDTrack_polx;   //!
   TBranch        *b_SDTrack_poly;   //!
   TBranch        *b_SDTrack_polz;   //!
   TBranch        *b_SDTrack_Etot;   //!
   TBranch        *b_SDTrack_T;   //!
   TBranch        *b_SDTrack_vx;   //!
   TBranch        *b_SDTrack_vy;   //!
   TBranch        *b_SDTrack_vz;   //!
   TBranch        *b_SDTrack_vnx;   //!
   TBranch        *b_SDTrack_vny;   //!
   TBranch        *b_SDTrack_vnz;   //!
   TBranch        *b_SDTrack_vEkin;   //!

   mtpc_tree(TTree *tree=0);
   virtual ~mtpc_tree();
   virtual Int_t    Cut(Long64_t entry);
   virtual Int_t    GetEntry(Long64_t entry);
   virtual Long64_t LoadTree(Long64_t entry);
   virtual void     Init(TTree *tree);
   virtual void     Loop();
   virtual Bool_t   Notify();
   virtual void     Show(Long64_t entry = -1);
};

#endif

#ifdef mtpc_tree_cxx
mtpc_tree::mtpc_tree(TTree *tree) : fChain(0) 
{
// if parameter tree is not specified (or zero), connect the file
// used to generate this class and read the Tree.
   if (tree == 0) {
      TFile *f = (TFile*)gROOT->GetListOfFiles()->FindObject("/volatile/halla/sbs/efuchey/tdis_h2_beambkgd_4.7T_20260922/tdis_h2_beambkgd_4.7T_job_0.root");
      if (!f || !f->IsOpen()) {
         f = new TFile("/volatile/halla/sbs/efuchey/tdis_h2_beambkgd_4.7T_20260922/tdis_h2_beambkgd_4.7T_job_0.root");
      }
      f->GetObject("T",tree);

   }
   Init(tree);
}

mtpc_tree::~mtpc_tree()
{
   if (!fChain) return;
   delete fChain->GetCurrentFile();
}

Int_t mtpc_tree::GetEntry(Long64_t entry)
{
// Read contents of entry.
   if (!fChain) return 0;
   return fChain->GetEntry(entry);
}
Long64_t mtpc_tree::LoadTree(Long64_t entry)
{
// Set the environment to read one entry
   if (!fChain) return -5;
   Long64_t centry = fChain->LoadTree(entry);
   if (centry < 0) return centry;
   if (fChain->GetTreeNumber() != fCurrent) {
      fCurrent = fChain->GetTreeNumber();
      Notify();
   }
   return centry;
}

void mtpc_tree::Init(TTree *tree)
{
   // The Init() function is called when the selector needs to initialize
   // a new tree or chain. Typically here the branch addresses and branch
   // pointers of the tree will be set.
   // It is normally not necessary to make changes to the generated
   // code, but the routine can be extended by the user if needed.
   // Init() will be called many times when running on PROOF
   // (once per file to be processed).

   // Set object pointer
   Harm_HCALPSTF1_hit_row = 0;
   Harm_HCALPSTF1_hit_col = 0;
   Harm_HCALPSTF1_hit_cell = 0;
   Harm_HCALPSTF1_hit_plane = 0;
   Harm_HCALPSTF1_hit_wire = 0;
   Harm_HCALPSTF1_hit_xcell = 0;
   Harm_HCALPSTF1_hit_ycell = 0;
   Harm_HCALPSTF1_hit_zcell = 0;
   Harm_HCALPSTF1_hit_xcellg = 0;
   Harm_HCALPSTF1_hit_ycellg = 0;
   Harm_HCALPSTF1_hit_zcellg = 0;
   Harm_HCALPSTF1_hit_xhit = 0;
   Harm_HCALPSTF1_hit_yhit = 0;
   Harm_HCALPSTF1_hit_zhit = 0;
   Harm_HCALPSTF1_hit_xhitg = 0;
   Harm_HCALPSTF1_hit_yhitg = 0;
   Harm_HCALPSTF1_hit_zhitg = 0;
   Harm_HCALPSTF1_hit_sumedep = 0;
   Harm_HCALPSTF1_hit_tavg = 0;
   Harm_HCALPSTF1_hit_trms = 0;
   Harm_HCALPSTF1_hit_tmin = 0;
   Harm_HCALPSTF1_hit_tmax = 0;
   Harm_HCALPSTF1_hit_otridx = 0;
   Harm_HCALPSTF1_hit_ptridx = 0;
   Harm_HCALPSTF1_hit_sdtridx = 0;
   Harm_HCalScint_hit_row = 0;
   Harm_HCalScint_hit_col = 0;
   Harm_HCalScint_hit_cell = 0;
   Harm_HCalScint_hit_plane = 0;
   Harm_HCalScint_hit_wire = 0;
   Harm_HCalScint_hit_xcell = 0;
   Harm_HCalScint_hit_ycell = 0;
   Harm_HCalScint_hit_zcell = 0;
   Harm_HCalScint_hit_xcellg = 0;
   Harm_HCalScint_hit_ycellg = 0;
   Harm_HCalScint_hit_zcellg = 0;
   Harm_HCalScint_hit_xhit = 0;
   Harm_HCalScint_hit_yhit = 0;
   Harm_HCalScint_hit_zhit = 0;
   Harm_HCalScint_hit_xhitg = 0;
   Harm_HCalScint_hit_yhitg = 0;
   Harm_HCalScint_hit_zhitg = 0;
   Harm_HCalScint_hit_sumedep = 0;
   Harm_HCalScint_hit_tavg = 0;
   Harm_HCalScint_hit_trms = 0;
   Harm_HCalScint_hit_tmin = 0;
   Harm_HCalScint_hit_tmax = 0;
   Harm_HCalScint_hit_otridx = 0;
   Harm_HCalScint_hit_ptridx = 0;
   Harm_HCalScint_hit_sdtridx = 0;
   Harm_SBSGEM_hit_plane = 0;
   Harm_SBSGEM_hit_strip = 0;
   Harm_SBSGEM_hit_x = 0;
   Harm_SBSGEM_hit_y = 0;
   Harm_SBSGEM_hit_z = 0;
   Harm_SBSGEM_hit_polx = 0;
   Harm_SBSGEM_hit_poly = 0;
   Harm_SBSGEM_hit_polz = 0;
   Harm_SBSGEM_hit_t = 0;
   Harm_SBSGEM_hit_trms = 0;
   Harm_SBSGEM_hit_tmin = 0;
   Harm_SBSGEM_hit_tmax = 0;
   Harm_SBSGEM_hit_tx = 0;
   Harm_SBSGEM_hit_ty = 0;
   Harm_SBSGEM_hit_xin = 0;
   Harm_SBSGEM_hit_yin = 0;
   Harm_SBSGEM_hit_zin = 0;
   Harm_SBSGEM_hit_xout = 0;
   Harm_SBSGEM_hit_yout = 0;
   Harm_SBSGEM_hit_zout = 0;
   Harm_SBSGEM_hit_txp = 0;
   Harm_SBSGEM_hit_typ = 0;
   Harm_SBSGEM_hit_xg = 0;
   Harm_SBSGEM_hit_yg = 0;
   Harm_SBSGEM_hit_zg = 0;
   Harm_SBSGEM_hit_trid = 0;
   Harm_SBSGEM_hit_mid = 0;
   Harm_SBSGEM_hit_pid = 0;
   Harm_SBSGEM_hit_vx = 0;
   Harm_SBSGEM_hit_vy = 0;
   Harm_SBSGEM_hit_vz = 0;
   Harm_SBSGEM_hit_p = 0;
   Harm_SBSGEM_hit_edep = 0;
   Harm_SBSGEM_hit_beta = 0;
   Harm_SBSGEM_hit_otridx = 0;
   Harm_SBSGEM_hit_ptridx = 0;
   Harm_SBSGEM_hit_sdtridx = 0;
   Harm_SBSGEM_Track_TID = 0;
   Harm_SBSGEM_Track_PID = 0;
   Harm_SBSGEM_Track_MID = 0;
   Harm_SBSGEM_Track_NumHits = 0;
   Harm_SBSGEM_Track_NumPlanes = 0;
   Harm_SBSGEM_Track_NDF = 0;
   Harm_SBSGEM_Track_Chi2fit = 0;
   Harm_SBSGEM_Track_Chi2true = 0;
   Harm_SBSGEM_Track_X = 0;
   Harm_SBSGEM_Track_Y = 0;
   Harm_SBSGEM_Track_Xp = 0;
   Harm_SBSGEM_Track_Yp = 0;
   Harm_SBSGEM_Track_T = 0;
   Harm_SBSGEM_Track_P = 0;
   Harm_SBSGEM_Track_Sx = 0;
   Harm_SBSGEM_Track_Sy = 0;
   Harm_SBSGEM_Track_Sz = 0;
   Harm_SBSGEM_Track_Xfit = 0;
   Harm_SBSGEM_Track_Yfit = 0;
   Harm_SBSGEM_Track_Xpfit = 0;
   Harm_SBSGEM_Track_Ypfit = 0;
   Harm_SBSGEM_Track_otridx = 0;
   Harm_SBSGEM_Track_ptridx = 0;
   Harm_SBSGEM_Track_sdtridx = 0;
   SBS_mTPC_hit_cell = 0;
   SBS_mTPC_hit_xcell = 0;
   SBS_mTPC_hit_ycell = 0;
   SBS_mTPC_hit_zcell = 0;
   SBS_mTPC_hit_xcellg = 0;
   SBS_mTPC_hit_ycellg = 0;
   SBS_mTPC_hit_zcellg = 0;
   SBS_mTPC_hit_xhit = 0;
   SBS_mTPC_hit_yhit = 0;
   SBS_mTPC_hit_zhit = 0;
   SBS_mTPC_hit_xhitg = 0;
   SBS_mTPC_hit_yhitg = 0;
   SBS_mTPC_hit_zhitg = 0;
   SBS_mTPC_hit_edep = 0;
   SBS_mTPC_hit_tavg = 0;
   SBS_mTPC_hit_trms = 0;
   SBS_mTPC_hit_tmin = 0;
   SBS_mTPC_hit_tmax = 0;
   SBS_mTPC_hit_hitL = 0;
   SBS_mTPC_hit_px = 0;
   SBS_mTPC_hit_py = 0;
   SBS_mTPC_hit_pz = 0;
   SBS_mTPC_hit_px_v = 0;
   SBS_mTPC_hit_py_v = 0;
   SBS_mTPC_hit_pz_v = 0;
   SBS_mTPC_hit_trid = 0;
   SBS_mTPC_hit_mid = 0;
   SBS_mTPC_hit_pid = 0;
   SBS_mTPC_hit_otridx = 0;
   SBS_mTPC_hit_ptridx = 0;
   SBS_mTPC_hit_sdtridx = 0;
   SBS_mTPCHV_hit_row = 0;
   SBS_mTPCHV_hit_col = 0;
   SBS_mTPCHV_hit_cell = 0;
   SBS_mTPCHV_hit_plane = 0;
   SBS_mTPCHV_hit_wire = 0;
   SBS_mTPCHV_hit_xcell = 0;
   SBS_mTPCHV_hit_ycell = 0;
   SBS_mTPCHV_hit_zcell = 0;
   SBS_mTPCHV_hit_xcellg = 0;
   SBS_mTPCHV_hit_ycellg = 0;
   SBS_mTPCHV_hit_zcellg = 0;
   SBS_mTPCHV_hit_xhit = 0;
   SBS_mTPCHV_hit_yhit = 0;
   SBS_mTPCHV_hit_zhit = 0;
   SBS_mTPCHV_hit_xhitg = 0;
   SBS_mTPCHV_hit_yhitg = 0;
   SBS_mTPCHV_hit_zhitg = 0;
   SBS_mTPCHV_hit_sumedep = 0;
   SBS_mTPCHV_hit_tavg = 0;
   SBS_mTPCHV_hit_trms = 0;
   SBS_mTPCHV_hit_tmin = 0;
   SBS_mTPCHV_hit_tmax = 0;
   SBS_mTPCHV_hit_otridx = 0;
   SBS_mTPCHV_hit_ptridx = 0;
   SBS_mTPCHV_hit_sdtridx = 0;
   OTrack_TID = 0;
   OTrack_MID = 0;
   OTrack_PID = 0;
   OTrack_MPID = 0;
   OTrack_posx = 0;
   OTrack_posy = 0;
   OTrack_posz = 0;
   OTrack_momx = 0;
   OTrack_momy = 0;
   OTrack_momz = 0;
   OTrack_polx = 0;
   OTrack_poly = 0;
   OTrack_polz = 0;
   OTrack_Etot = 0;
   OTrack_T = 0;
   PTrack_TID = 0;
   PTrack_PID = 0;
   PTrack_posx = 0;
   PTrack_posy = 0;
   PTrack_posz = 0;
   PTrack_momx = 0;
   PTrack_momy = 0;
   PTrack_momz = 0;
   PTrack_polx = 0;
   PTrack_poly = 0;
   PTrack_polz = 0;
   PTrack_Etot = 0;
   PTrack_T = 0;
   SDTrack_TID = 0;
   SDTrack_MID = 0;
   SDTrack_PID = 0;
   SDTrack_MPID = 0;
   SDTrack_posx = 0;
   SDTrack_posy = 0;
   SDTrack_posz = 0;
   SDTrack_momx = 0;
   SDTrack_momy = 0;
   SDTrack_momz = 0;
   SDTrack_polx = 0;
   SDTrack_poly = 0;
   SDTrack_polz = 0;
   SDTrack_Etot = 0;
   SDTrack_T = 0;
   SDTrack_vx = 0;
   SDTrack_vy = 0;
   SDTrack_vz = 0;
   SDTrack_vnx = 0;
   SDTrack_vny = 0;
   SDTrack_vnz = 0;
   SDTrack_vEkin = 0;
   // Set branch addresses and branch pointers
   if (!tree) return;
   fChain = tree;
   fCurrent = -1;
   fChain->SetMakeClass(1);

   // fChain->SetBranchAddress("ev", &ev_count, &b_ev);
   // fChain->SetBranchAddress("ev_tdis", &ev_tdis_KE, &b_ev_tdis);
   // fChain->SetBranchAddress("TargPol", &TargPol, &b_TargPol);
   // fChain->SetBranchAddress("TargThetaSpin", &TargThetaSpin, &b_TargThetaSpin);
   // fChain->SetBranchAddress("TargPhiSpin", &TargPhiSpin, &b_TargPhiSpin);
   // fChain->SetBranchAddress("BeamPol", &BeamPol, &b_BeamPol);
   // fChain->SetBranchAddress("BeamThetaSpin", &BeamThetaSpin, &b_BeamThetaSpin);
   // fChain->SetBranchAddress("BeamPhiSpin", &BeamPhiSpin, &b_BeamPhiSpin);
   // fChain->SetBranchAddress("Harm.HCALPSTF1.det.esum", &Harm_HCALPSTF1_det_esum, &b_Harm_HCALPSTF1_det_esum);
   // fChain->SetBranchAddress("Harm.HCALPSTF1.hit.nhits", &Harm_HCALPSTF1_hit_nhits, &b_Harm_HCALPSTF1_hit_nhits);
   // fChain->SetBranchAddress("Harm.HCALPSTF1.hit.row", &Harm_HCALPSTF1_hit_row, &b_Harm_HCALPSTF1_hit_row);
   // fChain->SetBranchAddress("Harm.HCALPSTF1.hit.col", &Harm_HCALPSTF1_hit_col, &b_Harm_HCALPSTF1_hit_col);
   // fChain->SetBranchAddress("Harm.HCALPSTF1.hit.cell", &Harm_HCALPSTF1_hit_cell, &b_Harm_HCALPSTF1_hit_cell);
   // fChain->SetBranchAddress("Harm.HCALPSTF1.hit.plane", &Harm_HCALPSTF1_hit_plane, &b_Harm_HCALPSTF1_hit_plane);
   // fChain->SetBranchAddress("Harm.HCALPSTF1.hit.wire", &Harm_HCALPSTF1_hit_wire, &b_Harm_HCALPSTF1_hit_wire);
   // fChain->SetBranchAddress("Harm.HCALPSTF1.hit.xcell", &Harm_HCALPSTF1_hit_xcell, &b_Harm_HCALPSTF1_hit_xcell);
   // fChain->SetBranchAddress("Harm.HCALPSTF1.hit.ycell", &Harm_HCALPSTF1_hit_ycell, &b_Harm_HCALPSTF1_hit_ycell);
   // fChain->SetBranchAddress("Harm.HCALPSTF1.hit.zcell", &Harm_HCALPSTF1_hit_zcell, &b_Harm_HCALPSTF1_hit_zcell);
   // fChain->SetBranchAddress("Harm.HCALPSTF1.hit.xcellg", &Harm_HCALPSTF1_hit_xcellg, &b_Harm_HCALPSTF1_hit_xcellg);
   // fChain->SetBranchAddress("Harm.HCALPSTF1.hit.ycellg", &Harm_HCALPSTF1_hit_ycellg, &b_Harm_HCALPSTF1_hit_ycellg);
   // fChain->SetBranchAddress("Harm.HCALPSTF1.hit.zcellg", &Harm_HCALPSTF1_hit_zcellg, &b_Harm_HCALPSTF1_hit_zcellg);
   // fChain->SetBranchAddress("Harm.HCALPSTF1.hit.xhit", &Harm_HCALPSTF1_hit_xhit, &b_Harm_HCALPSTF1_hit_xhit);
   // fChain->SetBranchAddress("Harm.HCALPSTF1.hit.yhit", &Harm_HCALPSTF1_hit_yhit, &b_Harm_HCALPSTF1_hit_yhit);
   // fChain->SetBranchAddress("Harm.HCALPSTF1.hit.zhit", &Harm_HCALPSTF1_hit_zhit, &b_Harm_HCALPSTF1_hit_zhit);
   // fChain->SetBranchAddress("Harm.HCALPSTF1.hit.xhitg", &Harm_HCALPSTF1_hit_xhitg, &b_Harm_HCALPSTF1_hit_xhitg);
   // fChain->SetBranchAddress("Harm.HCALPSTF1.hit.yhitg", &Harm_HCALPSTF1_hit_yhitg, &b_Harm_HCALPSTF1_hit_yhitg);
   // fChain->SetBranchAddress("Harm.HCALPSTF1.hit.zhitg", &Harm_HCALPSTF1_hit_zhitg, &b_Harm_HCALPSTF1_hit_zhitg);
   // fChain->SetBranchAddress("Harm.HCALPSTF1.hit.sumedep", &Harm_HCALPSTF1_hit_sumedep, &b_Harm_HCALPSTF1_hit_sumedep);
   // fChain->SetBranchAddress("Harm.HCALPSTF1.hit.tavg", &Harm_HCALPSTF1_hit_tavg, &b_Harm_HCALPSTF1_hit_tavg);
   // fChain->SetBranchAddress("Harm.HCALPSTF1.hit.trms", &Harm_HCALPSTF1_hit_trms, &b_Harm_HCALPSTF1_hit_trms);
   // fChain->SetBranchAddress("Harm.HCALPSTF1.hit.tmin", &Harm_HCALPSTF1_hit_tmin, &b_Harm_HCALPSTF1_hit_tmin);
   // fChain->SetBranchAddress("Harm.HCALPSTF1.hit.tmax", &Harm_HCALPSTF1_hit_tmax, &b_Harm_HCALPSTF1_hit_tmax);
   // fChain->SetBranchAddress("Harm.HCALPSTF1.hit.otridx", &Harm_HCALPSTF1_hit_otridx, &b_Harm_HCALPSTF1_hit_otridx);
   // fChain->SetBranchAddress("Harm.HCALPSTF1.hit.ptridx", &Harm_HCALPSTF1_hit_ptridx, &b_Harm_HCALPSTF1_hit_ptridx);
   // fChain->SetBranchAddress("Harm.HCALPSTF1.hit.sdtridx", &Harm_HCALPSTF1_hit_sdtridx, &b_Harm_HCALPSTF1_hit_sdtridx);
   // fChain->SetBranchAddress("Harm.HCalScint.det.esum", &Harm_HCalScint_det_esum, &b_Harm_HCalScint_det_esum);
   // fChain->SetBranchAddress("Harm.HCalScint.hit.nhits", &Harm_HCalScint_hit_nhits, &b_Harm_HCalScint_hit_nhits);
   // fChain->SetBranchAddress("Harm.HCalScint.hit.row", &Harm_HCalScint_hit_row, &b_Harm_HCalScint_hit_row);
   // fChain->SetBranchAddress("Harm.HCalScint.hit.col", &Harm_HCalScint_hit_col, &b_Harm_HCalScint_hit_col);
   // fChain->SetBranchAddress("Harm.HCalScint.hit.cell", &Harm_HCalScint_hit_cell, &b_Harm_HCalScint_hit_cell);
   // fChain->SetBranchAddress("Harm.HCalScint.hit.plane", &Harm_HCalScint_hit_plane, &b_Harm_HCalScint_hit_plane);
   // fChain->SetBranchAddress("Harm.HCalScint.hit.wire", &Harm_HCalScint_hit_wire, &b_Harm_HCalScint_hit_wire);
   // fChain->SetBranchAddress("Harm.HCalScint.hit.xcell", &Harm_HCalScint_hit_xcell, &b_Harm_HCalScint_hit_xcell);
   // fChain->SetBranchAddress("Harm.HCalScint.hit.ycell", &Harm_HCalScint_hit_ycell, &b_Harm_HCalScint_hit_ycell);
   // fChain->SetBranchAddress("Harm.HCalScint.hit.zcell", &Harm_HCalScint_hit_zcell, &b_Harm_HCalScint_hit_zcell);
   // fChain->SetBranchAddress("Harm.HCalScint.hit.xcellg", &Harm_HCalScint_hit_xcellg, &b_Harm_HCalScint_hit_xcellg);
   // fChain->SetBranchAddress("Harm.HCalScint.hit.ycellg", &Harm_HCalScint_hit_ycellg, &b_Harm_HCalScint_hit_ycellg);
   // fChain->SetBranchAddress("Harm.HCalScint.hit.zcellg", &Harm_HCalScint_hit_zcellg, &b_Harm_HCalScint_hit_zcellg);
   // fChain->SetBranchAddress("Harm.HCalScint.hit.xhit", &Harm_HCalScint_hit_xhit, &b_Harm_HCalScint_hit_xhit);
   // fChain->SetBranchAddress("Harm.HCalScint.hit.yhit", &Harm_HCalScint_hit_yhit, &b_Harm_HCalScint_hit_yhit);
   // fChain->SetBranchAddress("Harm.HCalScint.hit.zhit", &Harm_HCalScint_hit_zhit, &b_Harm_HCalScint_hit_zhit);
   // fChain->SetBranchAddress("Harm.HCalScint.hit.xhitg", &Harm_HCalScint_hit_xhitg, &b_Harm_HCalScint_hit_xhitg);
   // fChain->SetBranchAddress("Harm.HCalScint.hit.yhitg", &Harm_HCalScint_hit_yhitg, &b_Harm_HCalScint_hit_yhitg);
   // fChain->SetBranchAddress("Harm.HCalScint.hit.zhitg", &Harm_HCalScint_hit_zhitg, &b_Harm_HCalScint_hit_zhitg);
   // fChain->SetBranchAddress("Harm.HCalScint.hit.sumedep", &Harm_HCalScint_hit_sumedep, &b_Harm_HCalScint_hit_sumedep);
   // fChain->SetBranchAddress("Harm.HCalScint.hit.tavg", &Harm_HCalScint_hit_tavg, &b_Harm_HCalScint_hit_tavg);
   // fChain->SetBranchAddress("Harm.HCalScint.hit.trms", &Harm_HCalScint_hit_trms, &b_Harm_HCalScint_hit_trms);
   // fChain->SetBranchAddress("Harm.HCalScint.hit.tmin", &Harm_HCalScint_hit_tmin, &b_Harm_HCalScint_hit_tmin);
   // fChain->SetBranchAddress("Harm.HCalScint.hit.tmax", &Harm_HCalScint_hit_tmax, &b_Harm_HCalScint_hit_tmax);
   // fChain->SetBranchAddress("Harm.HCalScint.hit.otridx", &Harm_HCalScint_hit_otridx, &b_Harm_HCalScint_hit_otridx);
   // fChain->SetBranchAddress("Harm.HCalScint.hit.ptridx", &Harm_HCalScint_hit_ptridx, &b_Harm_HCalScint_hit_ptridx);
   // fChain->SetBranchAddress("Harm.HCalScint.hit.sdtridx", &Harm_HCalScint_hit_sdtridx, &b_Harm_HCalScint_hit_sdtridx);
   // fChain->SetBranchAddress("Harm.SBSGEM.hit.nhits", &Harm_SBSGEM_hit_nhits, &b_Harm_SBSGEM_hit_nhits);
   // fChain->SetBranchAddress("Harm.SBSGEM.hit.plane", &Harm_SBSGEM_hit_plane, &b_Harm_SBSGEM_hit_plane);
   // fChain->SetBranchAddress("Harm.SBSGEM.hit.strip", &Harm_SBSGEM_hit_strip, &b_Harm_SBSGEM_hit_strip);
   // fChain->SetBranchAddress("Harm.SBSGEM.hit.x", &Harm_SBSGEM_hit_x, &b_Harm_SBSGEM_hit_x);
   // fChain->SetBranchAddress("Harm.SBSGEM.hit.y", &Harm_SBSGEM_hit_y, &b_Harm_SBSGEM_hit_y);
   // fChain->SetBranchAddress("Harm.SBSGEM.hit.z", &Harm_SBSGEM_hit_z, &b_Harm_SBSGEM_hit_z);
   // fChain->SetBranchAddress("Harm.SBSGEM.hit.polx", &Harm_SBSGEM_hit_polx, &b_Harm_SBSGEM_hit_polx);
   // fChain->SetBranchAddress("Harm.SBSGEM.hit.poly", &Harm_SBSGEM_hit_poly, &b_Harm_SBSGEM_hit_poly);
   // fChain->SetBranchAddress("Harm.SBSGEM.hit.polz", &Harm_SBSGEM_hit_polz, &b_Harm_SBSGEM_hit_polz);
   // fChain->SetBranchAddress("Harm.SBSGEM.hit.t", &Harm_SBSGEM_hit_t, &b_Harm_SBSGEM_hit_t);
   // fChain->SetBranchAddress("Harm.SBSGEM.hit.trms", &Harm_SBSGEM_hit_trms, &b_Harm_SBSGEM_hit_trms);
   // fChain->SetBranchAddress("Harm.SBSGEM.hit.tmin", &Harm_SBSGEM_hit_tmin, &b_Harm_SBSGEM_hit_tmin);
   // fChain->SetBranchAddress("Harm.SBSGEM.hit.tmax", &Harm_SBSGEM_hit_tmax, &b_Harm_SBSGEM_hit_tmax);
   // fChain->SetBranchAddress("Harm.SBSGEM.hit.tx", &Harm_SBSGEM_hit_tx, &b_Harm_SBSGEM_hit_tx);
   // fChain->SetBranchAddress("Harm.SBSGEM.hit.ty", &Harm_SBSGEM_hit_ty, &b_Harm_SBSGEM_hit_ty);
   // fChain->SetBranchAddress("Harm.SBSGEM.hit.xin", &Harm_SBSGEM_hit_xin, &b_Harm_SBSGEM_hit_xin);
   // fChain->SetBranchAddress("Harm.SBSGEM.hit.yin", &Harm_SBSGEM_hit_yin, &b_Harm_SBSGEM_hit_yin);
   // fChain->SetBranchAddress("Harm.SBSGEM.hit.zin", &Harm_SBSGEM_hit_zin, &b_Harm_SBSGEM_hit_zin);
   // fChain->SetBranchAddress("Harm.SBSGEM.hit.xout", &Harm_SBSGEM_hit_xout, &b_Harm_SBSGEM_hit_xout);
   // fChain->SetBranchAddress("Harm.SBSGEM.hit.yout", &Harm_SBSGEM_hit_yout, &b_Harm_SBSGEM_hit_yout);
   // fChain->SetBranchAddress("Harm.SBSGEM.hit.zout", &Harm_SBSGEM_hit_zout, &b_Harm_SBSGEM_hit_zout);
   // fChain->SetBranchAddress("Harm.SBSGEM.hit.txp", &Harm_SBSGEM_hit_txp, &b_Harm_SBSGEM_hit_txp);
   // fChain->SetBranchAddress("Harm.SBSGEM.hit.typ", &Harm_SBSGEM_hit_typ, &b_Harm_SBSGEM_hit_typ);
   // fChain->SetBranchAddress("Harm.SBSGEM.hit.xg", &Harm_SBSGEM_hit_xg, &b_Harm_SBSGEM_hit_xg);
   // fChain->SetBranchAddress("Harm.SBSGEM.hit.yg", &Harm_SBSGEM_hit_yg, &b_Harm_SBSGEM_hit_yg);
   // fChain->SetBranchAddress("Harm.SBSGEM.hit.zg", &Harm_SBSGEM_hit_zg, &b_Harm_SBSGEM_hit_zg);
   // fChain->SetBranchAddress("Harm.SBSGEM.hit.trid", &Harm_SBSGEM_hit_trid, &b_Harm_SBSGEM_hit_trid);
   // fChain->SetBranchAddress("Harm.SBSGEM.hit.mid", &Harm_SBSGEM_hit_mid, &b_Harm_SBSGEM_hit_mid);
   // fChain->SetBranchAddress("Harm.SBSGEM.hit.pid", &Harm_SBSGEM_hit_pid, &b_Harm_SBSGEM_hit_pid);
   // fChain->SetBranchAddress("Harm.SBSGEM.hit.vx", &Harm_SBSGEM_hit_vx, &b_Harm_SBSGEM_hit_vx);
   // fChain->SetBranchAddress("Harm.SBSGEM.hit.vy", &Harm_SBSGEM_hit_vy, &b_Harm_SBSGEM_hit_vy);
   // fChain->SetBranchAddress("Harm.SBSGEM.hit.vz", &Harm_SBSGEM_hit_vz, &b_Harm_SBSGEM_hit_vz);
   // fChain->SetBranchAddress("Harm.SBSGEM.hit.p", &Harm_SBSGEM_hit_p, &b_Harm_SBSGEM_hit_p);
   // fChain->SetBranchAddress("Harm.SBSGEM.hit.edep", &Harm_SBSGEM_hit_edep, &b_Harm_SBSGEM_hit_edep);
   // fChain->SetBranchAddress("Harm.SBSGEM.hit.beta", &Harm_SBSGEM_hit_beta, &b_Harm_SBSGEM_hit_beta);
   // fChain->SetBranchAddress("Harm.SBSGEM.hit.otridx", &Harm_SBSGEM_hit_otridx, &b_Harm_SBSGEM_hit_otridx);
   // fChain->SetBranchAddress("Harm.SBSGEM.hit.ptridx", &Harm_SBSGEM_hit_ptridx, &b_Harm_SBSGEM_hit_ptridx);
   // fChain->SetBranchAddress("Harm.SBSGEM.hit.sdtridx", &Harm_SBSGEM_hit_sdtridx, &b_Harm_SBSGEM_hit_sdtridx);
   // fChain->SetBranchAddress("Harm.SBSGEM.Track.ntracks", &Harm_SBSGEM_Track_ntracks, &b_Harm_SBSGEM_Track_ntracks);
   // fChain->SetBranchAddress("Harm.SBSGEM.Track.TID", &Harm_SBSGEM_Track_TID, &b_Harm_SBSGEM_Track_TID);
   // fChain->SetBranchAddress("Harm.SBSGEM.Track.PID", &Harm_SBSGEM_Track_PID, &b_Harm_SBSGEM_Track_PID);
   // fChain->SetBranchAddress("Harm.SBSGEM.Track.MID", &Harm_SBSGEM_Track_MID, &b_Harm_SBSGEM_Track_MID);
   // fChain->SetBranchAddress("Harm.SBSGEM.Track.NumHits", &Harm_SBSGEM_Track_NumHits, &b_Harm_SBSGEM_Track_NumHits);
   // fChain->SetBranchAddress("Harm.SBSGEM.Track.NumPlanes", &Harm_SBSGEM_Track_NumPlanes, &b_Harm_SBSGEM_Track_NumPlanes);
   // fChain->SetBranchAddress("Harm.SBSGEM.Track.NDF", &Harm_SBSGEM_Track_NDF, &b_Harm_SBSGEM_Track_NDF);
   // fChain->SetBranchAddress("Harm.SBSGEM.Track.Chi2fit", &Harm_SBSGEM_Track_Chi2fit, &b_Harm_SBSGEM_Track_Chi2fit);
   // fChain->SetBranchAddress("Harm.SBSGEM.Track.Chi2true", &Harm_SBSGEM_Track_Chi2true, &b_Harm_SBSGEM_Track_Chi2true);
   // fChain->SetBranchAddress("Harm.SBSGEM.Track.X", &Harm_SBSGEM_Track_X, &b_Harm_SBSGEM_Track_X);
   // fChain->SetBranchAddress("Harm.SBSGEM.Track.Y", &Harm_SBSGEM_Track_Y, &b_Harm_SBSGEM_Track_Y);
   // fChain->SetBranchAddress("Harm.SBSGEM.Track.Xp", &Harm_SBSGEM_Track_Xp, &b_Harm_SBSGEM_Track_Xp);
   // fChain->SetBranchAddress("Harm.SBSGEM.Track.Yp", &Harm_SBSGEM_Track_Yp, &b_Harm_SBSGEM_Track_Yp);
   // fChain->SetBranchAddress("Harm.SBSGEM.Track.T", &Harm_SBSGEM_Track_T, &b_Harm_SBSGEM_Track_T);
   // fChain->SetBranchAddress("Harm.SBSGEM.Track.P", &Harm_SBSGEM_Track_P, &b_Harm_SBSGEM_Track_P);
   // fChain->SetBranchAddress("Harm.SBSGEM.Track.Sx", &Harm_SBSGEM_Track_Sx, &b_Harm_SBSGEM_Track_Sx);
   // fChain->SetBranchAddress("Harm.SBSGEM.Track.Sy", &Harm_SBSGEM_Track_Sy, &b_Harm_SBSGEM_Track_Sy);
   // fChain->SetBranchAddress("Harm.SBSGEM.Track.Sz", &Harm_SBSGEM_Track_Sz, &b_Harm_SBSGEM_Track_Sz);
   // fChain->SetBranchAddress("Harm.SBSGEM.Track.Xfit", &Harm_SBSGEM_Track_Xfit, &b_Harm_SBSGEM_Track_Xfit);
   // fChain->SetBranchAddress("Harm.SBSGEM.Track.Yfit", &Harm_SBSGEM_Track_Yfit, &b_Harm_SBSGEM_Track_Yfit);
   // fChain->SetBranchAddress("Harm.SBSGEM.Track.Xpfit", &Harm_SBSGEM_Track_Xpfit, &b_Harm_SBSGEM_Track_Xpfit);
   // fChain->SetBranchAddress("Harm.SBSGEM.Track.Ypfit", &Harm_SBSGEM_Track_Ypfit, &b_Harm_SBSGEM_Track_Ypfit);
   // fChain->SetBranchAddress("Harm.SBSGEM.Track.otridx", &Harm_SBSGEM_Track_otridx, &b_Harm_SBSGEM_Track_otridx);
   // fChain->SetBranchAddress("Harm.SBSGEM.Track.ptridx", &Harm_SBSGEM_Track_ptridx, &b_Harm_SBSGEM_Track_ptridx);
   // fChain->SetBranchAddress("Harm.SBSGEM.Track.sdtridx", &Harm_SBSGEM_Track_sdtridx, &b_Harm_SBSGEM_Track_sdtridx);
   fChain->SetBranchAddress("SBS.mTPC.det.esum", &SBS_mTPC_det_esum, &b_SBS_mTPC_det_esum);
   fChain->SetBranchAddress("SBS.mTPC.hit.nhits", &SBS_mTPC_hit_nhits, &b_SBS_mTPC_hit_nhits);
   fChain->SetBranchAddress("SBS.mTPC.hit.cell", &SBS_mTPC_hit_cell, &b_SBS_mTPC_hit_cell);
   fChain->SetBranchAddress("SBS.mTPC.hit.xcell", &SBS_mTPC_hit_xcell, &b_SBS_mTPC_hit_xcell);
   fChain->SetBranchAddress("SBS.mTPC.hit.ycell", &SBS_mTPC_hit_ycell, &b_SBS_mTPC_hit_ycell);
   fChain->SetBranchAddress("SBS.mTPC.hit.zcell", &SBS_mTPC_hit_zcell, &b_SBS_mTPC_hit_zcell);
   fChain->SetBranchAddress("SBS.mTPC.hit.xcellg", &SBS_mTPC_hit_xcellg, &b_SBS_mTPC_hit_xcellg);
   fChain->SetBranchAddress("SBS.mTPC.hit.ycellg", &SBS_mTPC_hit_ycellg, &b_SBS_mTPC_hit_ycellg);
   fChain->SetBranchAddress("SBS.mTPC.hit.zcellg", &SBS_mTPC_hit_zcellg, &b_SBS_mTPC_hit_zcellg);
   fChain->SetBranchAddress("SBS.mTPC.hit.xhit", &SBS_mTPC_hit_xhit, &b_SBS_mTPC_hit_xhit);
   fChain->SetBranchAddress("SBS.mTPC.hit.yhit", &SBS_mTPC_hit_yhit, &b_SBS_mTPC_hit_yhit);
   fChain->SetBranchAddress("SBS.mTPC.hit.zhit", &SBS_mTPC_hit_zhit, &b_SBS_mTPC_hit_zhit);
   fChain->SetBranchAddress("SBS.mTPC.hit.xhitg", &SBS_mTPC_hit_xhitg, &b_SBS_mTPC_hit_xhitg);
   fChain->SetBranchAddress("SBS.mTPC.hit.yhitg", &SBS_mTPC_hit_yhitg, &b_SBS_mTPC_hit_yhitg);
   fChain->SetBranchAddress("SBS.mTPC.hit.zhitg", &SBS_mTPC_hit_zhitg, &b_SBS_mTPC_hit_zhitg);
   fChain->SetBranchAddress("SBS.mTPC.hit.edep", &SBS_mTPC_hit_edep, &b_SBS_mTPC_hit_edep);
   fChain->SetBranchAddress("SBS.mTPC.hit.tavg", &SBS_mTPC_hit_tavg, &b_SBS_mTPC_hit_tavg);
   fChain->SetBranchAddress("SBS.mTPC.hit.trms", &SBS_mTPC_hit_trms, &b_SBS_mTPC_hit_trms);
   fChain->SetBranchAddress("SBS.mTPC.hit.tmin", &SBS_mTPC_hit_tmin, &b_SBS_mTPC_hit_tmin);
   fChain->SetBranchAddress("SBS.mTPC.hit.tmax", &SBS_mTPC_hit_tmax, &b_SBS_mTPC_hit_tmax);
   fChain->SetBranchAddress("SBS.mTPC.hit.hitL", &SBS_mTPC_hit_hitL, &b_SBS_mTPC_hit_hitL);
   fChain->SetBranchAddress("SBS.mTPC.hit.px", &SBS_mTPC_hit_px, &b_SBS_mTPC_hit_px);
   fChain->SetBranchAddress("SBS.mTPC.hit.py", &SBS_mTPC_hit_py, &b_SBS_mTPC_hit_py);
   fChain->SetBranchAddress("SBS.mTPC.hit.pz", &SBS_mTPC_hit_pz, &b_SBS_mTPC_hit_pz);
   fChain->SetBranchAddress("SBS.mTPC.hit.px_v", &SBS_mTPC_hit_px_v, &b_SBS_mTPC_hit_px_v);
   fChain->SetBranchAddress("SBS.mTPC.hit.py_v", &SBS_mTPC_hit_py_v, &b_SBS_mTPC_hit_py_v);
   fChain->SetBranchAddress("SBS.mTPC.hit.pz_v", &SBS_mTPC_hit_pz_v, &b_SBS_mTPC_hit_pz_v);
   fChain->SetBranchAddress("SBS.mTPC.hit.trid", &SBS_mTPC_hit_trid, &b_SBS_mTPC_hit_trid);
   fChain->SetBranchAddress("SBS.mTPC.hit.mid", &SBS_mTPC_hit_mid, &b_SBS_mTPC_hit_mid);
   fChain->SetBranchAddress("SBS.mTPC.hit.pid", &SBS_mTPC_hit_pid, &b_SBS_mTPC_hit_pid);
   fChain->SetBranchAddress("SBS.mTPC.hit.otridx", &SBS_mTPC_hit_otridx, &b_SBS_mTPC_hit_otridx);
   fChain->SetBranchAddress("SBS.mTPC.hit.ptridx", &SBS_mTPC_hit_ptridx, &b_SBS_mTPC_hit_ptridx);
   fChain->SetBranchAddress("SBS.mTPC.hit.sdtridx", &SBS_mTPC_hit_sdtridx, &b_SBS_mTPC_hit_sdtridx);
   fChain->SetBranchAddress("SBS.mTPCHV.det.esum", &SBS_mTPCHV_det_esum, &b_SBS_mTPCHV_det_esum);
   fChain->SetBranchAddress("SBS.mTPCHV.hit.nhits", &SBS_mTPCHV_hit_nhits, &b_SBS_mTPCHV_hit_nhits);
   fChain->SetBranchAddress("SBS.mTPCHV.hit.row", &SBS_mTPCHV_hit_row, &b_SBS_mTPCHV_hit_row);
   fChain->SetBranchAddress("SBS.mTPCHV.hit.col", &SBS_mTPCHV_hit_col, &b_SBS_mTPCHV_hit_col);
   fChain->SetBranchAddress("SBS.mTPCHV.hit.cell", &SBS_mTPCHV_hit_cell, &b_SBS_mTPCHV_hit_cell);
   fChain->SetBranchAddress("SBS.mTPCHV.hit.plane", &SBS_mTPCHV_hit_plane, &b_SBS_mTPCHV_hit_plane);
   fChain->SetBranchAddress("SBS.mTPCHV.hit.wire", &SBS_mTPCHV_hit_wire, &b_SBS_mTPCHV_hit_wire);
   fChain->SetBranchAddress("SBS.mTPCHV.hit.xcell", &SBS_mTPCHV_hit_xcell, &b_SBS_mTPCHV_hit_xcell);
   fChain->SetBranchAddress("SBS.mTPCHV.hit.ycell", &SBS_mTPCHV_hit_ycell, &b_SBS_mTPCHV_hit_ycell);
   fChain->SetBranchAddress("SBS.mTPCHV.hit.zcell", &SBS_mTPCHV_hit_zcell, &b_SBS_mTPCHV_hit_zcell);
   fChain->SetBranchAddress("SBS.mTPCHV.hit.xcellg", &SBS_mTPCHV_hit_xcellg, &b_SBS_mTPCHV_hit_xcellg);
   fChain->SetBranchAddress("SBS.mTPCHV.hit.ycellg", &SBS_mTPCHV_hit_ycellg, &b_SBS_mTPCHV_hit_ycellg);
   fChain->SetBranchAddress("SBS.mTPCHV.hit.zcellg", &SBS_mTPCHV_hit_zcellg, &b_SBS_mTPCHV_hit_zcellg);
   fChain->SetBranchAddress("SBS.mTPCHV.hit.xhit", &SBS_mTPCHV_hit_xhit, &b_SBS_mTPCHV_hit_xhit);
   fChain->SetBranchAddress("SBS.mTPCHV.hit.yhit", &SBS_mTPCHV_hit_yhit, &b_SBS_mTPCHV_hit_yhit);
   fChain->SetBranchAddress("SBS.mTPCHV.hit.zhit", &SBS_mTPCHV_hit_zhit, &b_SBS_mTPCHV_hit_zhit);
   fChain->SetBranchAddress("SBS.mTPCHV.hit.xhitg", &SBS_mTPCHV_hit_xhitg, &b_SBS_mTPCHV_hit_xhitg);
   fChain->SetBranchAddress("SBS.mTPCHV.hit.yhitg", &SBS_mTPCHV_hit_yhitg, &b_SBS_mTPCHV_hit_yhitg);
   fChain->SetBranchAddress("SBS.mTPCHV.hit.zhitg", &SBS_mTPCHV_hit_zhitg, &b_SBS_mTPCHV_hit_zhitg);
   fChain->SetBranchAddress("SBS.mTPCHV.hit.sumedep", &SBS_mTPCHV_hit_sumedep, &b_SBS_mTPCHV_hit_sumedep);
   fChain->SetBranchAddress("SBS.mTPCHV.hit.tavg", &SBS_mTPCHV_hit_tavg, &b_SBS_mTPCHV_hit_tavg);
   fChain->SetBranchAddress("SBS.mTPCHV.hit.trms", &SBS_mTPCHV_hit_trms, &b_SBS_mTPCHV_hit_trms);
   fChain->SetBranchAddress("SBS.mTPCHV.hit.tmin", &SBS_mTPCHV_hit_tmin, &b_SBS_mTPCHV_hit_tmin);
   fChain->SetBranchAddress("SBS.mTPCHV.hit.tmax", &SBS_mTPCHV_hit_tmax, &b_SBS_mTPCHV_hit_tmax);
   fChain->SetBranchAddress("SBS.mTPCHV.hit.otridx", &SBS_mTPCHV_hit_otridx, &b_SBS_mTPCHV_hit_otridx);
   fChain->SetBranchAddress("SBS.mTPCHV.hit.ptridx", &SBS_mTPCHV_hit_ptridx, &b_SBS_mTPCHV_hit_ptridx);
   fChain->SetBranchAddress("SBS.mTPCHV.hit.sdtridx", &SBS_mTPCHV_hit_sdtridx, &b_SBS_mTPCHV_hit_sdtridx);
   fChain->SetBranchAddress("OTrack.ntracks", &OTrack_ntracks, &b_OTrack_ntracks);
   fChain->SetBranchAddress("OTrack.TID", &OTrack_TID, &b_OTrack_TID);
   fChain->SetBranchAddress("OTrack.MID", &OTrack_MID, &b_OTrack_MID);
   fChain->SetBranchAddress("OTrack.PID", &OTrack_PID, &b_OTrack_PID);
   fChain->SetBranchAddress("OTrack.MPID", &OTrack_MPID, &b_OTrack_MPID);
   fChain->SetBranchAddress("OTrack.posx", &OTrack_posx, &b_OTrack_posx);
   fChain->SetBranchAddress("OTrack.posy", &OTrack_posy, &b_OTrack_posy);
   fChain->SetBranchAddress("OTrack.posz", &OTrack_posz, &b_OTrack_posz);
   fChain->SetBranchAddress("OTrack.momx", &OTrack_momx, &b_OTrack_momx);
   fChain->SetBranchAddress("OTrack.momy", &OTrack_momy, &b_OTrack_momy);
   fChain->SetBranchAddress("OTrack.momz", &OTrack_momz, &b_OTrack_momz);
   fChain->SetBranchAddress("OTrack.polx", &OTrack_polx, &b_OTrack_polx);
   fChain->SetBranchAddress("OTrack.poly", &OTrack_poly, &b_OTrack_poly);
   fChain->SetBranchAddress("OTrack.polz", &OTrack_polz, &b_OTrack_polz);
   fChain->SetBranchAddress("OTrack.Etot", &OTrack_Etot, &b_OTrack_Etot);
   fChain->SetBranchAddress("OTrack.T", &OTrack_T, &b_OTrack_T);
   fChain->SetBranchAddress("PTrack.ntracks", &PTrack_ntracks, &b_PTrack_ntracks);
   fChain->SetBranchAddress("PTrack.TID", &PTrack_TID, &b_PTrack_TID);
   fChain->SetBranchAddress("PTrack.PID", &PTrack_PID, &b_PTrack_PID);
   fChain->SetBranchAddress("PTrack.posx", &PTrack_posx, &b_PTrack_posx);
   fChain->SetBranchAddress("PTrack.posy", &PTrack_posy, &b_PTrack_posy);
   fChain->SetBranchAddress("PTrack.posz", &PTrack_posz, &b_PTrack_posz);
   fChain->SetBranchAddress("PTrack.momx", &PTrack_momx, &b_PTrack_momx);
   fChain->SetBranchAddress("PTrack.momy", &PTrack_momy, &b_PTrack_momy);
   fChain->SetBranchAddress("PTrack.momz", &PTrack_momz, &b_PTrack_momz);
   fChain->SetBranchAddress("PTrack.polx", &PTrack_polx, &b_PTrack_polx);
   fChain->SetBranchAddress("PTrack.poly", &PTrack_poly, &b_PTrack_poly);
   fChain->SetBranchAddress("PTrack.polz", &PTrack_polz, &b_PTrack_polz);
   fChain->SetBranchAddress("PTrack.Etot", &PTrack_Etot, &b_PTrack_Etot);
   fChain->SetBranchAddress("PTrack.T", &PTrack_T, &b_PTrack_T);
   fChain->SetBranchAddress("SDTrack.ntracks", &SDTrack_ntracks, &b_SDTrack_ntracks);
   fChain->SetBranchAddress("SDTrack.TID", &SDTrack_TID, &b_SDTrack_TID);
   fChain->SetBranchAddress("SDTrack.MID", &SDTrack_MID, &b_SDTrack_MID);
   fChain->SetBranchAddress("SDTrack.PID", &SDTrack_PID, &b_SDTrack_PID);
   fChain->SetBranchAddress("SDTrack.MPID", &SDTrack_MPID, &b_SDTrack_MPID);
   fChain->SetBranchAddress("SDTrack.posx", &SDTrack_posx, &b_SDTrack_posx);
   fChain->SetBranchAddress("SDTrack.posy", &SDTrack_posy, &b_SDTrack_posy);
   fChain->SetBranchAddress("SDTrack.posz", &SDTrack_posz, &b_SDTrack_posz);
   fChain->SetBranchAddress("SDTrack.momx", &SDTrack_momx, &b_SDTrack_momx);
   fChain->SetBranchAddress("SDTrack.momy", &SDTrack_momy, &b_SDTrack_momy);
   fChain->SetBranchAddress("SDTrack.momz", &SDTrack_momz, &b_SDTrack_momz);
   fChain->SetBranchAddress("SDTrack.polx", &SDTrack_polx, &b_SDTrack_polx);
   fChain->SetBranchAddress("SDTrack.poly", &SDTrack_poly, &b_SDTrack_poly);
   fChain->SetBranchAddress("SDTrack.polz", &SDTrack_polz, &b_SDTrack_polz);
   fChain->SetBranchAddress("SDTrack.Etot", &SDTrack_Etot, &b_SDTrack_Etot);
   fChain->SetBranchAddress("SDTrack.T", &SDTrack_T, &b_SDTrack_T);
   fChain->SetBranchAddress("SDTrack.vx", &SDTrack_vx, &b_SDTrack_vx);
   fChain->SetBranchAddress("SDTrack.vy", &SDTrack_vy, &b_SDTrack_vy);
   fChain->SetBranchAddress("SDTrack.vz", &SDTrack_vz, &b_SDTrack_vz);
   fChain->SetBranchAddress("SDTrack.vnx", &SDTrack_vnx, &b_SDTrack_vnx);
   fChain->SetBranchAddress("SDTrack.vny", &SDTrack_vny, &b_SDTrack_vny);
   fChain->SetBranchAddress("SDTrack.vnz", &SDTrack_vnz, &b_SDTrack_vnz);
   fChain->SetBranchAddress("SDTrack.vEkin", &SDTrack_vEkin, &b_SDTrack_vEkin);
   Notify();
}

Bool_t mtpc_tree::Notify()
{
   // The Notify() function is called when a new file is opened. This
   // can be either for a new TTree in a TChain or when when a new TTree
   // is started when using PROOF. It is normally not necessary to make changes
   // to the generated code, but the routine can be extended by the
   // user if needed. The return value is currently not used.

   return kTRUE;
}

void mtpc_tree::Show(Long64_t entry)
{
// Print contents of entry.
// If entry is not specified, print current entry
   if (!fChain) return;
   fChain->Show(entry);
}
Int_t mtpc_tree::Cut(Long64_t entry)
{
// This function may be called from Loop.
// returns  1 if entry is accepted.
// returns -1 otherwise.
   return 1;
}
#endif // #ifdef mtpc_tree_cxx
