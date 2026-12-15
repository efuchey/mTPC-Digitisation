#include "TMatrixD.h"
#include "TVectorD.h"
#include "TFile.h"
#include "TChain.h"
#include <iostream>
#include <fstream>
#include <vector>
#include "TString.h"
#include "TDecompSVD.h"
#include "TCut.h"
#include "TEventList.h"
#include "G4SBSRunData.hh"
#include "mtpc_tree.C"
#include "TH1D.h"
#include "TH2D.h"
#include "TProfile.h"
#include "TVector3.h"
#include "TMath.h"
#include "TF2.h"
#include "TChainElement.h"
#include "TRandom3.h"
#include "TGraph.h"
#include "TSystem.h"

const Double_t N_A = 6.02e23;
const Double_t q_e = 1.602e-19;
const Double_t d_H2 = 0.084*4e-3;
const Double_t d_D2 = 0.169*4e-3;
const Double_t A_H = 1.00794;
const Double_t A_D = 2.0141;
const Double_t NH2 = 40.0*N_A*d_H2/A_H;
const Double_t ND2 = 40.0*N_A*d_D2/A_D;
const double Ibeam_H2 = 5.e-5;
const double Ibeam_D2 = 2.5e-5;
const double Nebeam_[2] = {Ibeam_H2/q_e, Ibeam_D2/q_e};
const double Lumi_[2] = {Ibeam_H2/q_e*NH2, Ibeam_D2/q_e*ND2};
const double Deltat = 2.e-6;

#define ALLHISTOS 1

void BeamBackground_mTPC(const char *inputfilename = "tdis_h2_beambkgd.txt", 
			 const char *root_outfile = "tdis_h2_beambkgd.root", 
			 const short tgtflag = 0,
			 const bool debug = false)
{
  double p_bins[121];//in GeV: ranges from 1.e-5 to <1.e+1
  double edep_bins[181];//in eV: ranges from 1.e-4 to <1.e+5
  double dEdx_bins[181];//in MeV/cm: ranges from 1.e-4 to <1.e+5
  for(int l = 0; l<181; l++){
    if(l<=120)p_bins[l] = pow(10, l*0.05-5);
    edep_bins[l] = pow(10, l*0.05-4);
    dEdx_bins[l] = pow(10, l*0.05-4);
  }
  cout << "reading input files" << endl;

  Double_t Nebeam = Nebeam_[tgtflag];
  Double_t Lumi = Lumi_[tgtflag];
  
  ifstream inputfile(inputfilename);
  TChain *C = new TChain("T");

  set<TString> files;
  
  TString currentline;
  while( currentline.ReadLine(inputfile) && !currentline.BeginsWith("endlist") ){
    if( !currentline.BeginsWith("#") ){
      C->Add(currentline.Data());

      files.insert( currentline );
    }
  }
  Long64_t N1_tot = 0;

  TFile *fout = new TFile( root_outfile, "RECREATE" );

  TH1D *h1_Ntries = new TH1D("h1_Ntries","number of total generated events",1, 0, 1);
  
#ifdef ALLHISTOS
  TH1D *h1_mTPChits_rhit = new TH1D("h1_mTPChits_rhit", "mTPC hits;R (m)", 1000, 0.05, 0.15);
  TH1D *h1_mTPChits_zhit = new TH1D("h1_mTPChits_zhit", "mTPC hits;Z (m)", 2500,-0.25, 0.25);
  TH1D *h1_mTPChits_edep = new TH1D("h1_mTPChits_edep", "mTPC hits;Edep (eV)", 180, edep_bins);
  TH2D *h2D_mTPChits_RvZ = new TH2D("h2D_mTPChits_RvZ", "mTPC hits;z (m);R (m)", 500, -0.25, 0.25, 200, 0.05, 0.15);
  TH2D *h2D_mTPChits_EvR = new TH2D("h2D_mTPChits_EvR", "mTPC hits;R (m);Edep (eV)", 200, 0.05, 0.15, 180, edep_bins);
  TH2D *h2D_mTPChits_EvZ = new TH2D("h2D_mTPChits_EvZ", "mTPC hits;R (m);Edep (eV)", 500,-0.25, 0.25, 180, edep_bins);
  
  TH1D *h1_mTPChits_rhit_electrons = new TH1D("h1_mTPChits_rhit_electrons", "mTPC hits, electrons;R (m)", 1000, 0.05, 0.15);
  TH1D *h1_mTPChits_zhit_electrons = new TH1D("h1_mTPChits_zhit_electrons", "mTPC hits, electrons;Z (m)", 2500,-0.25, 0.25);
  TH1D *h1_mTPChits_edep_electrons = new TH1D("h1_mTPChits_edep_electrons", "mTPC hits, electrons;Edep (eV)", 180, edep_bins);
  TH2D *h2D_mTPChits_RvZ_electrons = new TH2D("h2D_mTPChits_RvZ_electrons", "mTPC hits, electrons;z (m);R (m)", 500, -0.25, 0.25, 200, 0.05, 0.15);
  TH2D *h2D_mTPChits_EvR_electrons = new TH2D("h2D_mTPChits_EvR_electrons", "mTPC hits, electrons;R (m);Edep (eV)", 200, 0.05, 0.15, 180, edep_bins);
  TH2D *h2D_mTPChits_EvZ_electrons = new TH2D("h2D_mTPChits_EvZ_electrons", "mTPC hits, electrons;z (m);Edep (eV)", 500,-0.25, 0.25, 180, edep_bins);

  TH2D *h1_mTPChits_PThitVmotherPID_electrons = new TH2D("h1_mTPChits_PThitVmotherPID_electrons", "mTPC hits, electrons;p_{T} (GeV/c);Mother PID: 0 - e, 1 - %pi, 2 - p, 3 - other", 120, p_bins, 4, 0, 4);
  TH2D *h1_mTPChits_PThitVRhit_electrons = new TH2D("h1_mTPChits_PThitVRhit_electrons", "mTPC hits, electrons;p_{T} (GeV/c);R_{hit} (m)", 120, p_bins, 150, 0, 0.15);
  TH2D *h1_mTPChits_PThitVElectronRvtx_electrons = new TH2D("h1_mTPChits_PThitVElectronRvtx_electrons", "mTPC hits, electrons;p_{T} (GeV/c);Electron R_{vtx} (m)", 120, p_bins, 150, 0, 0.15);
  TH2D *h1_mTPChits_PThitVElectronZvtx_electrons = new TH2D("h1_mTPChits_PThitVElectronZVtx_electrons", "mTPC hits, electrons;p_{T} (GeV/c);Electron Z_{vtx} (m)", 120, p_bins, 500, -0.5, 0.5);
  TH2D *h1_mTPChits_PThitVElectronPTvtx_electrons = new TH2D("h1_mTPChits_PThitVElectronPTVtx_electrons", "mTPC hits, electrons;p_{T} (GeV/c);Electron P_{T, vtx} (GeV/c)", 120, p_bins, 120, p_bins);
  
  TH1D *h1_mTPChits_rhit_module[10];
  TH1D *h1_mTPChits_zhit_module[10];
  TH1D *h1_mTPChits_edep_module[10];
  TH2D *h2D_mTPChits_RvZ_module[10];
  TH2D *h2D_mTPChits_EvR_module[10];
  TH2D *h2D_mTPChits_EvZ_module[10];
  
#endif	
  TH1D *h1_mTPChits_rhit_electrons_module[10];
  TH1D *h1_mTPChits_zhit_electrons_module[10];
  TH1D *h1_mTPChits_edep_electrons_module[10];
  TH2D *h2D_mTPChits_RvZ_electrons_module[10];
  TH2D *h2D_mTPChits_EvR_electrons_module[10];
  TH2D *h2D_mTPChits_EvZ_electrons_module[10];
  
  int k;
  for(k = 0; k<10; k++){
#ifdef ALLHISTOS
    h1_mTPChits_rhit_module[k] = new TH1D(Form("h1_mTPChits_rhit_module_%d", k), Form("mTPC hits, module %d;R (m)", k), 1000, 0.05, 0.15);
    h1_mTPChits_zhit_module[k] = new TH1D(Form("h1_mTPChits_zhit_module_%d", k), Form("mTPC hits, module %d;Z (m)", k), 500, -0.25+0.05*k, -0.25+0.05*(k+1));
    h1_mTPChits_edep_module[k] = new TH1D(Form("h1_mTPChits_edep_module_%d", k), Form("mTPC hits, module %d;Edep (eV)", k), 180, edep_bins);
    h2D_mTPChits_EvR_module[k] = new TH2D(Form("h2D_mTPChits_EvR_module_%d", k), Form("mTPC hits, module %d;R (m);Edep (eV)", k), 200, 0.05, 0.15, 180, edep_bins);
    h2D_mTPChits_EvZ_module[k] = new TH2D(Form("h2D_mTPChits_EvZ_module_%d", k), Form("mTPC hits, module %d;R (m);Edep (eV)", k), 100, -0.25+0.05*k, -0.25+0.05*(k+1), 180, edep_bins);
    h2D_mTPChits_RvZ_module[k] = new TH2D(Form("h2D_mTPChits_RvZ_module_%d", k), Form("mTPC hits, module %d;z (m);R (m)", k), 100, -0.25+0.05*k, -0.25+0.05*(k+1), 500, 0.05, 0.15);
    
#endif	
    h1_mTPChits_rhit_electrons_module[k] = new TH1D(Form("h1_mTPChits_rhit_electrons_module_%d", k), Form("mTPC hits, electrons, module %d;R (m)", k), 1000, 0.05, 0.15);
    h1_mTPChits_zhit_electrons_module[k] = new TH1D(Form("h1_mTPChits_zhit_electrons_module_%d", k), Form("mTPC hits, electrons, module %d;Z (m)", k), 500, -0.25+0.05*k, -0.25+0.05*(k+1));
    h1_mTPChits_edep_electrons_module[k] = new TH1D(Form("h1_mTPChits_edep_electrons_module_%d", k), Form("mTPC hits, electrons, module %d;Edep (eV)", k), 180, edep_bins);
    h2D_mTPChits_EvR_electrons_module[k] = new TH2D(Form("h2D_mTPChits_EvR_electrons_module_%d", k), Form("mTPC hits, electrons, module %d;R (m);Edep (eV)", k), 200, 0.05, 0.15, 180, edep_bins);
    h2D_mTPChits_EvZ_electrons_module[k] = new TH2D(Form("h2D_mTPChits_EvZ_electrons_module_%d", k), Form("mTPC hits, electrons, module %d;z (m);Edep (eV)", k), 100, -0.25+0.05*k, -0.25+0.05*(k+1), 180, edep_bins);
    h2D_mTPChits_RvZ_electrons_module[k] = new TH2D(Form("h2D_mTPChits_RvZ_electrons_module_%d", k), Form("mTPC hits, electrons, module %d;z (m);R (m)", k), 100, -0.25+0.05*k, -0.25+0.05*(k+1), 500, 0.05, 0.15);
  }
   
  int module;
  double weight;
  double R_hit;
  double Z_hit;
  // double dEdx;
  
  // double otrid_e;
  // double p_electron;
  // double theta_electron;
  double pt_hit;

  int otrid_e;
  int partflag;
  
  TObjArray *fileElements=C->GetListOfFiles();
  TIter next(fileElements);
  TChainElement *chEl=0;
  while (( chEl=(TChainElement*)next() )) {
    //TFile *f = new TFile(chEl->GetTitle());
    TFile f(chEl->GetTitle());
     
    G4SBSRunData *RD = (G4SBSRunData*)f.Get("run_data");
    N1_tot+= (double)RD->fNtries;
    
    TChain *C1 = (TChain*)f.Get("T");

    mtpc_tree *T1 = new mtpc_tree(C1);
    
    Long64_t MaxEvt = C1->GetEntries();
    cout << chEl->GetTitle() << ": " << MaxEvt << " entries" << endl;
    
    for(Long64_t nevent = 0; nevent<MaxEvt; nevent++){
      //while( T1->GetEntry(nevent++) && nevent < 10000 ){
      if( nevent%100000 == 0){// && nevent!=0){
	cout << nevent << endl;
      }
      // NsingleElectrons = 0;
      // etrid.clear();
      T1->GetEntry(nevent);
      
      for(int i = 0; i<T1->SBS_mTPC_hit_nhits; i++){
	module = T1->SBS_mTPC_hit_cell->at(i);
	weight = T1->SBS_mTPC_hit_edep->at(i)*1.e9;// in eV
	R_hit = sqrt(T1->SBS_mTPC_hit_xhitg->at(i)*T1->SBS_mTPC_hit_xhitg->at(i)+T1->SBS_mTPC_hit_yhitg->at(i)*T1->SBS_mTPC_hit_yhitg->at(i));
	Z_hit = T1->SBS_mTPC_hit_zhitg->at(i);
#ifdef ALLHISTOS
	h1_mTPChits_rhit->Fill(R_hit);
	h1_mTPChits_zhit->Fill(Z_hit);
	h1_mTPChits_edep->Fill(weight);
	h2D_mTPChits_EvR->Fill(R_hit, weight);
	h2D_mTPChits_EvZ->Fill(Z_hit, weight);
	h2D_mTPChits_RvZ->Fill(Z_hit, R_hit);
	
	h1_mTPChits_rhit_module[module]->Fill(R_hit);
	h1_mTPChits_zhit_module[module]->Fill(Z_hit);
	h1_mTPChits_edep_module[module]->Fill(weight);
	h2D_mTPChits_EvR_module[module]->Fill(R_hit, weight);
	h2D_mTPChits_EvZ_module[module]->Fill(Z_hit, weight);
	h2D_mTPChits_RvZ_module[module]->Fill(Z_hit, R_hit);
#endif	
	if(T1->SBS_mTPC_hit_pid->at(i)==11){
#ifdef ALLHISTOS
	  h1_mTPChits_rhit_electrons->Fill(R_hit);
	  h1_mTPChits_zhit_electrons->Fill(Z_hit);
	  h1_mTPChits_edep_electrons->Fill(weight);
	  h2D_mTPChits_RvZ_electrons->Fill(Z_hit, R_hit);
	  h2D_mTPChits_EvR_electrons->Fill(R_hit, weight);
	  h2D_mTPChits_EvZ_electrons->Fill(Z_hit, weight);

	  pt_hit = sqrt( T1->SBS_mTPC_hit_px->at(i)*T1->SBS_mTPC_hit_px->at(i) +
			 T1->SBS_mTPC_hit_py->at(i)*T1->SBS_mTPC_hit_py->at(i) );// +
	  //			T1->SBS_mTPC_hit_pz->at(i)*T1->SBS_mTPC_hit_pz->at(i) 
	  partflag = 3;
	  otrid_e = T1->SBS_mTPC_hit_otridx->at(i);
	  if( fabs( T1->OTrack_PID->at(otrid_e) )==11 )partflag = 0;
	  if( fabs( T1->OTrack_PID->at(otrid_e) )==211 )partflag = 1;
	  if( fabs( T1->OTrack_PID->at(otrid_e) )==2212 )partflag = 2;
	  
	  h1_mTPChits_PThitVmotherPID_electrons->Fill(pt_hit, partflag);
	  h1_mTPChits_PThitVRhit_electrons->Fill(pt_hit, R_hit);
	  if(partflag==0){
	    h1_mTPChits_PThitVElectronRvtx_electrons->Fill(pt_hit, sqrt( T1->OTrack_posx->at(otrid_e)*T1->OTrack_posx->at(otrid_e) + T1->OTrack_posy->at(otrid_e)*T1->OTrack_posy->at( otrid_e) ) );
	    h1_mTPChits_PThitVElectronZvtx_electrons->Fill(pt_hit, T1->OTrack_posz->at(otrid_e));
	    h1_mTPChits_PThitVElectronPTvtx_electrons->Fill(pt_hit, sqrt( T1->OTrack_momx->at(otrid_e)*T1->OTrack_momx->at(otrid_e) + T1->OTrack_momy->at(otrid_e)*T1->OTrack_momy->at( otrid_e ) ) );
	  }

#endif
	  h1_mTPChits_rhit_electrons_module[module]->Fill(R_hit);
	  h1_mTPChits_zhit_electrons_module[module]->Fill(Z_hit);
	  h1_mTPChits_edep_electrons_module[module]->Fill(weight);
	  h2D_mTPChits_EvR_electrons_module[module]->Fill(R_hit, weight);
	  h2D_mTPChits_EvZ_electrons_module[module]->Fill(Z_hit, weight);
	  h2D_mTPChits_RvZ_electrons_module[module]->Fill(Z_hit, R_hit);
	}
      }
    }
    if(debug)break;
  }//end while (( chEl= )) 
  h1_Ntries->Fill(0.5, N1_tot);

  //convert in counts per event (2us)
#ifdef ALLHISTOS
  h1_mTPChits_rhit->Scale(Nebeam/N1_tot*Deltat);
  h1_mTPChits_zhit->Scale(Nebeam/N1_tot*Deltat);
  h1_mTPChits_edep->Scale(Nebeam/N1_tot*Deltat);
  h2D_mTPChits_EvR->Scale(Nebeam/N1_tot*Deltat);
  h2D_mTPChits_EvZ->Scale(Nebeam/N1_tot*Deltat);
  h2D_mTPChits_RvZ->Scale(Nebeam/N1_tot*Deltat);

  h1_mTPChits_rhit_electrons->Scale(Nebeam/N1_tot*Deltat);
  h1_mTPChits_zhit_electrons->Scale(Nebeam/N1_tot*Deltat);
  h1_mTPChits_edep_electrons->Scale(Nebeam/N1_tot*Deltat);
  h2D_mTPChits_EvR_electrons->Scale(Nebeam/N1_tot*Deltat);
  h2D_mTPChits_EvZ_electrons->Scale(Nebeam/N1_tot*Deltat);
  h2D_mTPChits_RvZ_electrons->Scale(Nebeam/N1_tot*Deltat);
#endif	

  for(k = 0; k<10; k++){
#ifdef ALLHISTOS
    h1_mTPChits_rhit_module[k]->Scale(Nebeam/N1_tot*Deltat);
    h1_mTPChits_zhit_module[k]->Scale(Nebeam/N1_tot*Deltat);
    h1_mTPChits_edep_module[k]->Scale(Nebeam/N1_tot*Deltat);
    h2D_mTPChits_EvR_module[k]->Scale(Nebeam/N1_tot*Deltat);
    h2D_mTPChits_EvZ_module[k]->Scale(Nebeam/N1_tot*Deltat);
    h2D_mTPChits_RvZ_module[k]->Scale(Nebeam/N1_tot*Deltat);
    
#endif	
    h1_mTPChits_rhit_electrons_module[k]->Scale(Nebeam/N1_tot*Deltat);
    h1_mTPChits_zhit_electrons_module[k]->Scale(Nebeam/N1_tot*Deltat);
    h1_mTPChits_edep_electrons_module[k]->Scale(Nebeam/N1_tot*Deltat);
    h2D_mTPChits_EvR_electrons_module[k]->Scale(Nebeam/N1_tot*Deltat);
    h2D_mTPChits_EvZ_electrons_module[k]->Scale(Nebeam/N1_tot*Deltat);
    h2D_mTPChits_RvZ_electrons_module[k]->Scale(Nebeam/N1_tot*Deltat);
  }
  
  C->Delete();
  fout->Write();
}
