#include <TROOT.h>
#include <TGraph.h>
#include <iostream>
#include <fstream>
#include <TChainElement.h>
#include <TMath.h>
#include <TH2Poly.h>
#include <TF1.h>
#include <TFitResultPtr.h>
#include <TFitResult.h>
#include <TRandom3.h>
#include <TRandom.h>
#include <string>
#include <TString.h>
#include <TObjArray.h>
#include <TObjString.h>
#include <TCanvas.h>
#include <vector>
#include <algorithm>
#include <TLorentzVector.h>
// #include <TIter.h>

//#include "g4sbs_tree_acqu.C"
#include "g4sbs_tree_acqu_light.C"

// #include "GetPadLoaded.cpp"
#include "GetPadLoadedQuick.cpp"
#include "SampaShapingAndSample_ReturnVals.cpp"

#include <chrono>
#include <cmath>
#include <stdexcept>
#include "PadPulses.h"

using namespace std;

//==============================================================================
// FUNCTIONS
vector<Double_t> CalcCharge(Double_t Edep, Double_t PathLength);
Double_t ZtoGEM(Double_t zpos, Int_t planeid);


//==============================================================================
// GLOBAL VARIABLES
const Int_t GEMGain = 1000;//700;//1000; //is typical gem gain 1k?
// const Int_t Nevents = 50000;
//const Int_t Nevents = 10000;


//==============================================================================
// START MAIN FUNCTION
// void DigiSimpleFarm(const char *infile = "/w/work0/home/rachel/HallA/TDIS/EventsFromSteve/Sim/g4sbsout_EPCEvents_0"){
//void DigiSimpleFarm(Int_t EvStart){
void DigiSimpleFarm(const char* filelist, const char* outpath, const Int_t Nevents = 10000, const Int_t EvStart = 0){

  //============================================================================
  // CHECK START EVENT
  // std::string str = infile;
  // size_t t=0;
  // for(; t < str.length(); t++){
  //   if (isdigit(str[t])) break;
  // }
  // int id = atoi(str.c_str());
  // cout << "testing id " << id << endl;
  // Int_t EvStart=id;
  double pad_gap_ns = 200.;  // Same-pad arrival window for 80 ns SAMPA shaping.

  //Read the file list:
  ifstream configfile(filelist);
  TChain *C_poi = new TChain("T");
  TChain *C_pqe = new TChain("T");
  TChain *C_pip = new TChain("T");
  TChain *C_pim = new TChain("T");
  TFile* f_beam;
  Int_t nprotons_avg = 0;
  Int_t npiplus_avg = 0;
  Int_t npiminus_avg = 0;
  TH2D* h2D_mTPChits_EvR_electrons;
  TH2D* h2D_mTPChits_RvZ_electrons;
  TH1D* h1_mTPChits_E_electrons;
  TH1D* h1_mTPChits_Z_electrons;
  vector<TH1D*> h1_mTPChits_R_electrons;

  
  TString currentline;

  while( currentline.ReadLine( configfile ) && !currentline.BeginsWith("end_tdis_files") ){
    if( !currentline.BeginsWith("#") ){
      C_poi->Add(currentline);
    }
  }

  while( currentline.ReadLine( configfile ) && !currentline.BeginsWith("end_elastic_files") ){
    if( !currentline.BeginsWith("#") ){
      C_pqe->Add(currentline);
    }
  }

  while( currentline.ReadLine( configfile ) && !currentline.BeginsWith("end_piplus_files") ){
    if( !currentline.BeginsWith("#") ){
      C_pip->Add(currentline);
    }
  }

  while( currentline.ReadLine( configfile ) && !currentline.BeginsWith("end_piminus_files") ){
    if( !currentline.BeginsWith("#") ){
      C_pim->Add(currentline);
    }
  }

  while( currentline.ReadLine( configfile ) && !currentline.BeginsWith("end_beambkgd_files") ){
    if( !currentline.BeginsWith("#") ){
      f_beam = TFile::Open(currentline.Data());
      h2D_mTPChits_EvR_electrons = (TH2D*)f_beam->Get("h2D_mTPChits_EvR_electrons");
      h2D_mTPChits_RvZ_electrons = (TH2D*)f_beam->Get("h2D_mTPChits_RvZ_electrons");
      // Use the stored physical bins: x=R for EvR, x=z/y=R for RvZ.
      h1_mTPChits_E_electrons = h2D_mTPChits_EvR_electrons->ProjectionY(
          "h1_mTPChits_E_electrons", 1, h2D_mTPChits_EvR_electrons->GetNbinsX());
      h1_mTPChits_Z_electrons = h2D_mTPChits_RvZ_electrons->ProjectionX(
          "h1_mTPChits_Z_electrons", 1, h2D_mTPChits_RvZ_electrons->GetNbinsY());
      h1_mTPChits_R_electrons.resize(h2D_mTPChits_RvZ_electrons->GetNbinsX());
      for (int bin = 1; bin <= h2D_mTPChits_RvZ_electrons->GetNbinsX(); ++bin) {
        h1_mTPChits_R_electrons[bin - 1] = h2D_mTPChits_RvZ_electrons->ProjectionY(
            Form("h1_mTPChits_R_electrons_%d", bin), bin, bin);
      }
    }
  }
  
  while( currentline.ReadLine( configfile ) && !currentline.BeginsWith("end_config_file") ){
    if( !currentline.BeginsWith("#") ){
      TObjArray *tokens = currentline.Tokenize(" ");

      int ntokens = tokens->GetEntries();
      
      if( ntokens >= 2 ){
	TString skey = ( (TObjString*) (*tokens)[0] )->GetString();
	
        if (skey == "pad_gap_ns") {
          TString value = ((TObjString*) (*tokens)[1])->GetString();
          if (!value.IsFloat() || !std::isfinite(value.Atof()) || value.Atof() < 0)
            throw std::invalid_argument("pad_gap_ns must be a finite, nonnegative number");
          pad_gap_ns = value.Atof();
        }

	if( skey == "nprotons_pertdisevent" ){
	  TString stemp = ( (TObjString*) (*tokens)[1] )->GetString();
	  nprotons_avg = stemp.Atoi();
	}
	
	if( skey == "npiplus_pertdisevent" ){
	  TString stemp = ( (TObjString*) (*tokens)[1] )->GetString();
	  npiplus_avg = stemp.Atoi();
	}
	
	if( skey == "npiminus_pertdisevent" ){
	  TString stemp = ( (TObjString*) (*tokens)[1] )->GetString();
	  npiminus_avg = stemp.Atoi();
	}
	
      }
    }
  }
  
  
  //============================================================================
  // FLAGS AND VARIABLES
  //Int_t EventCounter = 0;
  //Int_t nevent = 0;
  TRandom3 RandomVar(0);

  //
  // values for diffusion from 07/04/10 update tdis daq
  //
  // he:ch4 90:10 at 1.2kV/cm:
  // Double_t DL = 0.022;//0.015;//0.03;//0.015;//sqrt(cm) up to 0.03sqrt(cm)
  // Double_t DT = 0.025;
  // vd = 19um/ns = max 2.6us
  //
  // he:ch4 70:30 at 1.2kV/cm:
  // density for this mix is 0.000316706 g/cm3
  Double_t DL = 0.015;//0.015;//0.03;//0.015;//sqrt(cm) up to 0.03sqrt(cm)
  Double_t DT = 0.015;
  Double_t MaxDriftTime = 1700.0;// convert 1.7e-6 to ns
  Double_t DriftVelocity = 32.1;//30um/ns
  // vd = 30um/ns = max 1.7us

  // he:ch4 70:30 at 3kV/cm for gem regions
  // Double_t DL_GEM = 0.017;////sqrt(cm)
  // Double_t DT_GEM = 0.025;//sqrt(cm)
  // Double_t DriftVelocity_GEM = 32.0; // um/ns

  // he:ch4 70:30 at 3.4kV/cm for gem regions
  Double_t DL_GEM = 0.014468; //sqrt(cm)
  Double_t DT_GEM = 0.0263103; //sqrt(cm)
  Double_t DriftVelocity_GEM = 33.04; // um/ns


  // gem dimensions
  const Double_t GEMGap = 0.1; // take 1mm, units cm to match diffusion units
  // smear the transverse drift of each electron to get charge cloud area
  Double_t sigmatransverse_GEM = DT_GEM * TMath::Sqrt(GEMGap);
  // smear the longitudinal drift of each electron to get time window 
  Double_t sigmalongitudinal_GEM = DL_GEM * TMath::Sqrt(GEMGap); 

  //============================================================================
  
  // // get histo of readout pads
  // TFile *fPads =  TFile::Open("hPads2.root"); //hPads2 is steve's suggested pad phis
  // TCanvas *c1 = (TCanvas*)fPads->Get("c1");
  // TH2Poly *hReadoutPads = (TH2Poly*)c1->GetPrimitive("hPolyBins");
  // // to draw the pads
  // // TCanvas *cPads = new TCanvas();
  // // cPads->cd();
  // // hReadoutPads->Draw();
  // fPads->Close();
  // // get bin list
  // TList *bin_list=hReadoutPads->GetBins();
  // if( !bin_list ){
  //   cout << "Problem in getting bin list from hReadoutPads, exitting." << endl;
  //   exit (EXIT_FAILURE);
  // }
  // TIter next(bin_list);
  // TObject *obj;
  // TH2PolyBin *bin;
  // double area;
  // vector<Double_t> vbinareas;
  // while((obj=next())){
  //   bin = (TH2PolyBin*) obj;
  //   vbinareas.push_back(bin->GetArea());
  // }
  
  // ASSIGN TREES
  // g4sbs_tdis_tree *T = new g4sbs_tdis_tree(C);
  g4sbs_tree_acqu_light *T_poi = new g4sbs_tree_acqu_light(C_poi);
  g4sbs_tree_acqu_light *T_pqe = new g4sbs_tree_acqu_light(C_pqe);
  g4sbs_tree_acqu_light *T_pip = new g4sbs_tree_acqu_light(C_pip);
  g4sbs_tree_acqu_light *T_pim = new g4sbs_tree_acqu_light(C_pim);

  Long64_t NEventsChain = C_poi->GetEntries();
  Long64_t Npqe_total = C_pqe->GetEntries();
  Long64_t Npip_total = C_pip->GetEntries();
  Long64_t Npim_total = C_pim->GetEntries();
  cout << "N protons of interest in chain is " << NEventsChain << "; " << endl
       << " Total available: " << endl
       << "  => elastic protons: " << Npqe_total << endl
       << "  => pi+ " << Npip_total << endl
       << "  => pi- " << Npim_total << endl
       << endl;
  
  // Text file for hit outputs
  // TString txtfile = "/w/work0/home/rachel/TDIS/EPC/Aug24/DigiOut/1p5T";
  // txtfile += EvStart;
  // txtfile += "/g4sbsout_EPCEvents_";
  // txtfile += EvStart;
  // txtfile += ".txt";
  // TString txtfile = infile;
  // TString txtfile = "g4sbsout_EPCEvents_digitised_";
  // txtfile += EvStart;
  // txtfile += ".txt";

  TString txtfile = Form("%s/mTPCdig_sumperimposed_firstevt%d_Nevts%d.txt", outpath, EvStart, Nevents);
  //*outpath;
  //txtfile += EvStart;
  // txtfile += "/mTPCdig_sumperimposed_firstevt";
  // txtfile += EvStart;
  // txtfile += "_Nevts";
  // txtfile += Nevents;
  // txtfile += ".txt";


  ofstream TxtFileOut;
  TxtFileOut.open (txtfile);

  int planeid, ringid, padid;

  Bool_t Goodevent = false;
  
  Int_t PID;
  Double_t hitx, hity, hitz;
  Double_t HitTime, drifttime, TotalTime, ztogem;
  Int_t nprotons_gen, npiplus_gen, npiminus_gen, nbeambkgdhits_gen;
  Double_t acctime0, edep, hitr, hitphi;
  Int_t binz;
  
  ///////////////////////////////
  // varaibles for charge sharing
  ///////////////////////////////

  Int_t electronInc,HitElectronInc, GemGainInc, Deltainc, circleinc;
    
  Double_t steplength;
  Double gemgain;
  vector<Double_t> vCharge;
  Double_t hitcharge, nDeltaE, nEAfterGem;
  Double_t sigmatransverse, sigmalongitudinal;
  double nelectrons;
  
  vector<Double_t> vSmearedDriftTimes;
  vector<Double_t> vSmearedZDrift;
  vector<Double_t> vSmearedXHit;
  vector<Double_t> vSmearedYHit;
  vector<Double_t> vSmearedRHit;
  
  // gem 1
  vector<Double_t> vSmearedZGem1;
  vector<Double_t> vSmearedTimeGem1;
  vector<Double_t> vSmearedXGem1;
  vector<Double_t> vSmearedYGem1;
  vector<Double_t> vSmearedRGem1;
  // gem 2
  vector<Double_t> vSmearedZGem2;
  vector<Double_t> vSmearedTimeGem2;
  vector<Double_t> vSmearedXGem2;
  vector<Double_t> vSmearedYGem2;
  vector<Double_t> vSmearedRGem2;
  
  Double_t TimeSmearDist, SmearedDistToGEM, SmearedTimeDriftToGEM;
  Double_t xe_smeared, ye_smeared;
  Double_t TimeSmearDistGEM1, SmearedDistToGEM1, SmearedTimeToGEM1;
  Double_t xSmearedGEM1, ySmearedGEM1;
  Double_t TimeSmearDistGEM2, SmearedDistToGEM2, SmearedTimeToGEM2;
  Double_t xSmearedGEM2, ySmearedGEM2;

  Int_t SizevSmearedRHit;
  vector<Double_t> vSmearedRHitSorted;
  Double_t ChargeDimension, ChargeCloudRadius, ChargeCloudArea;
  Int_t SizevSmearedRGem2;
  vector<Double_t> vSmearedRGem2Sorted;
  Double_t ChargeDimensionGem2, ChargeCloudRadiusGem2, ChargeCloudAreaGem2;
  
  vector<int> vhitpadsAfterGEMsID;
  vector<int> vhitpadsAfterGEMsRing;
  vector<int> vhitpadsAfterGEMsPad;
  vector<int> vhitpadsAfterGEMsPlane;
  vector<double> vhitpadsAfterGEMsTime;
  vector<double> vhitpadsAfterGEMsZDrift;
  vector<int> vhitpadcentre;
  vector<int> vhitpadgems;
  int npoints = 1000;
  
  double x0, y0;
  double theta, radius;
  double x, y;

  vector<int> vhitpadsAfterGEMsIDred;
  vector<int> vhitpadsAfterGEMsRingred;
  vector<int> vhitpadsAfterGEMsPadred;
  vector<int> vhitpadsAfterGEMsPlanered;
  vector<double> vhitpadsAfterGEMsTimered;
  vector<double> vhitpadsAfterGEMsZDriftred;

  std::unordered_set<int> seen;
  std::vector<size_t> keep_indices;
  
  /////////////////////
  Long64_t ipqe_global = 0;
  Long64_t ipip_global = 0;
  Long64_t ipim_global = 0;
  //============================================================================
  // EVENT LOOP
  
  // Variables outside loop
  //------------------------------------------------------------ start event loop
  // for TDIS events, Set "ProtonOfInterest" flag to true!
  for(Int_t ev_poi=0; ev_poi<Nevents; ev_poi++){
    Goodevent = false;
    T_poi->GetEntry(EvStart+ev_poi);
    if (ev_poi % 100 == 0) cout << ev_poi << "/" << NEventsChain << endl;
    if(T_poi->SBS_mTPC_hit_nhits>=4){//very very minimum number of hits
      Goodevent = true;
    }else{
      continue;
    }
    
    //Int_t evid = EvStart+;
    TxtFileOut << "Event " << right << ev_poi << "\n";
    // TxtFileOut << "Event " << right << i << "\n";
     
    // for acqu
    //TVector3 vprimary(T_poi->AcquMCPrimaries_Px, T_poi->AcquMCPrimaries_Py, T_poi->AcquMCPrimaries_Pz);
    //Double_t thetaprimary = T_poi->ev_p1th;//vprimary.Theta()*TMath::RadToDeg();
    //Double_t phiprimary = T_poi->ev_p1ph;//vprimary.Phi()*TMath::RadToDeg();
    TxtFileOut << "\t" << right << T_poi->ev_tdis_p2p*sin(T_poi->ev_tdis_p2th*TMath::DegToRad())
	       << "\t" << right << T_poi->ev_tdis_p2th
	       << "\t" << right << T_poi->ev_tdis_p2ph
	       << "\t" << right << T_poi->ev_vz
	       << "\n";
    if( strstr(filelist, "d2")!=nullptr ){//d2...
      TxtFileOut << "\t" << right << T_poi->ev_tdis_p1p*sin(T_poi->ev_tdis_p1th*TMath::DegToRad())
		 << "\t" << right << T_poi->ev_tdis_p1th
		 << "\t" << right << T_poi->ev_tdis_p1ph
		 << "\t" << right << T_poi->ev_vz
		 << "\n";
    }
     
    // mTPC hits
    // cout << "new event" << endl;
    
    // Collect arrivals on the common clock before forming pulses across all sources.
    vector<vector<PadDeposit>> pad_hits(nPlanes * nRings * nPads);
    auto add_hit = [&](double energy_GeV, int pid, bool poi) {
      const int channel = (planeid * nRings + ringid) * nPads + padid;
      pad_hits[channel].push_back({TotalTime, energy_GeV, pid, poi, hitx, hity, hitz, ztogem});
    };
    for(int hitinc = 0; hitinc<T_poi->SBS_mTPC_hit_nhits; hitinc++){

      
      hitx =  (*(T_poi->SBS_mTPC_hit_xhitg))[hitinc];
      hity =  (*(T_poi->SBS_mTPC_hit_yhitg))[hitinc];
      hitz =  (*(T_poi->SBS_mTPC_hit_zhitg))[hitinc];
      
      if (!GetPadLoadedSuperQuick(hitx*1000.0,
			     hity*1000.0,
			     hitz*1000.0,
			     planeid,
			     ringid,
			     padid)) continue;
      
      HitTime = (*(T_poi->SBS_mTPC_hit_tavg))[hitinc];
      // ztogem must be in cm since diff coeffs in cm
      ztogem =  ZtoGEM(hitz*1000.0, planeid); // convert argument, from g4, to mm for fncn, return is mm
      ztogem = ztogem/10.0; // convert to cm
      drifttime = (ztogem*10000.0)/DriftVelocity;// convert z to gem from cm to um, result will be ns
      TotalTime = HitTime+drifttime;

      steplength = (*(T->SBS_mTPC_hit_hitL))[hitinc];       
      gemgain = RandomVarGain.Gaus(GEMGain,GEMGain*0.01);
      
      vCharge = CalcCharge(energydepositedbyhit, steplength, gemgain);
      hitcharge = vCharge[0]; // charge in fC
      nDeltaE = vCharge[1]; // number of electrons before gem
      nEAfterGem = vCharge[2]; // number after gem gain
      
      // Adding diffusion - loop over delta electrons and smear each one
      // smear the transverse drift of each electron to get the charge cloud size
      sigmatransverse = DT * TMath::Sqrt(ztogem);
      // smear the longitudinal drift of each electron to get time window 
      sigmalongitudinal = DL * TMath::Sqrt(ztogem); 
      // Int_t nelectrons = floor(nDeltaE);
      nelectrons = ceil(nDeltaE);

      vSmearedDriftTimes.clear();
      vSmearedZDrift.clear();
      vSmearedXHit.clear();
      vSmearedYHit.clear();
      vSmearedRHit.clear();

      for(electronInc=0; electronInc<nelectrons; electronInc++){
	// time smearing
	TimeSmearDist = RandomVar.Gaus(0.0,sigmalongitudinal); //cm
	SmearedDistToGEM = ztogem + TimeSmearDist; //cm
	if(SmearedDistToGEM<0.0) SmearedDistToGEM = ztogem; // if we over subtract - set to original
	vSmearedZDrift.push_back(SmearedDistToGEM); // in cm
	// convert z to gem from cm to um, result will be ns
	SmearedTimeDriftToGEM = HitTime + (SmearedDistToGEM*10000.0)/DriftVelocity;
	vSmearedDriftTimes.push_back(SmearedTimeDriftToGEM);
	// hDriftTime->Fill(SmearedTimeDriftToGEM/1000.0); // convert to us

	// position smearing, all should be in cm, must convert g4 from m
	xe_smeared = (hitx*100.0) + RandomVar.Gaus(0.0,sigmatransverse);
	vSmearedXHit.push_back(xe_smeared);
	ye_smeared = (hity*100.0) + RandomVar.Gaus(0.0,sigmatransverse);
	vSmearedYHit.push_back(ye_smeared);
	vSmearedRHit.push_back(TMath::Sqrt(xe_smeared*xe_smeared + ye_smeared*ye_smeared));

      }// end electron loop, this is delta electrons produced in mtpc gas

      // now do the GEM smearing if we have delta electrons
      // for moment double layer gem
      // variables for smearing by gems
      // gem 1
      vSmearedZGem1.clear();
      vSmearedTimeGem1.clear();
      vSmearedXGem1.clear();
      vSmearedYGem1.clear();
      vSmearedRGem1.clear();
      // gem 2
      vSmearedZGem2.clear();
      vSmearedTimeGem2.clear();
      vSmearedXGem2.clear();
      vSmearedYGem2.clear();
      vSmearedRGem2.clear();
      
      if(nelectrons>0){
	// loop through the delta electrons for the hit
	for(HitElectronInc=0; HitElectronInc<nelectrons; HitElectronInc++){
	  // loop through the hit delta electrons and add gem gain, smearing for each
	  // gem layer and each electron after smeared gain factor

	  for(GemGainInc=0; GemGainInc<gemgain; GemGainInc++){

	    // GEM LAYER 1
	    // time smearing, in ns
	    TimeSmearDistGEM1 = RandomVar.Gaus(0.0,sigmalongitudinal_GEM); //cm
	    SmearedDistToGEM1 = GEMGap + TimeSmearDistGEM1; //cm
	    vSmearedZGem1.push_back(SmearedDistToGEM1);// cm
	    SmearedTimeToGEM1 = vSmearedDriftTimes[HitElectronInc] + (SmearedDistToGEM1*10000.0)/DriftVelocity;
	    vSmearedTimeGem1.push_back(SmearedTimeToGEM1);//ns
	    // position smearing in cm
	    xSmearedGEM1 = vSmearedXHit[HitElectronInc] + RandomVar.Gaus(0.0,sigmatransverse_GEM);
	    ySmearedGEM1 = vSmearedYHit[HitElectronInc] + RandomVar.Gaus(0.0,sigmatransverse_GEM);
	    vSmearedXGem1.push_back(xSmearedGEM1);
	    vSmearedYGem1.push_back(ySmearedGEM1);
	    vSmearedRGem1.push_back(TMath::Sqrt(xSmearedGEM1*xSmearedGEM1 + ySmearedGEM1*ySmearedGEM1));

	    // GEM LAYER 2
	    // time smearing, in ns
	    TimeSmearDistGEM2 = RandomVar.Gaus(0.0,sigmalongitudinal_GEM); //cm
	    SmearedDistToGEM2 = GEMGap + TimeSmearDistGEM2; //cm
	    vSmearedZGem2.push_back(SmearedDistToGEM2);
	    SmearedTimeToGEM2 = SmearedTimeToGEM1 + (SmearedDistToGEM2*10000.0)/DriftVelocity;
	    vSmearedTimeGem2.push_back(SmearedTimeToGEM2);
	    // position smearing in cm
	    xSmearedGEM2 = xSmearedGEM1 + RandomVar.Gaus(0.0,sigmatransverse_GEM);
	    ySmearedGEM2 = ySmearedGEM1 + RandomVar.Gaus(0.0,sigmatransverse_GEM);
	    vSmearedXGem2.push_back(xSmearedGEM2);
	    vSmearedYGem2.push_back(ySmearedGEM2);
	    vSmearedRGem2.push_back(TMath::Sqrt(xSmearedGEM2*xSmearedGEM2 + ySmearedGEM2*ySmearedGEM2));
	      
	  } // gem gain loop
	} // original electrons loop
      }// if we have delta electrons

      // ///////////
      // Check charge cloud sizes before and after double layer gems
      // ///////////
      //Before
      //smeared is in cm
      SizevSmearedRHit = vSmearedRHit.size();
      vSmearedRHitSorted(SizevSmearedRHit);
      copy(vSmearedRHit.begin(),vSmearedRHit.end(), vSmearedRHitSorted.begin());
      sort(vSmearedRHitSorted.begin(),vSmearedRHitSorted.end());
      ChargeDimension = fabs(vSmearedRHitSorted[SizevSmearedRHit-1] - vSmearedRHitSorted[0]);
      ChargeCloudRadius = (ChargeDimension*10.0)/2.0;
      ChargeCloudArea = TMath::Pi()*ChargeCloudRadius*ChargeCloudRadius; //mm^2
      // cout << "ChargeCloudArea in mm before GEMs " << ChargeCloudArea << endl;
      // hChargeCloudAreaBeforeGEMs->Fill(ChargeCloudArea);

      // After GEM 2
      SizevSmearedRGem2 = vSmearedRGem2.size();
      vSmearedRGem2Sorted(SizevSmearedRGem2);
      copy(vSmearedRGem2.begin(),vSmearedRGem2.end(), vSmearedRGem2Sorted.begin());
      sort(vSmearedRGem2Sorted.begin(),vSmearedRGem2Sorted.end());
      ChargeDimensionGem2 = fabs(vSmearedRGem2Sorted[SizevSmearedRGem2-1] - vSmearedRGem2Sorted[0]);
      ChargeCloudRadiusGem2 = (ChargeDimensionGem2*10.0)/2.0;
      ChargeCloudAreaGem2 = TMath::Pi()*ChargeCloudRadiusGem2*ChargeCloudRadiusGem2; // mm^2
      // cout << "ChargeCloudAreaGem2 in mm after GEMs " << ChargeCloudAreaGem2 << endl;
      // hChargeCloudAreaAfterGEMs->Fill(ChargeCloudAreaGem2);

      //
      // check a circle randomly matching charge cloud to find pads hit
      // digi pads
      vhitpadsAfterGEMsID.clear();
      vhitpadsAfterGEMsRing.clear();
      vhitpadsAfterGEMsPad.clear();
      vhitpadsAfterGEMsPlane.clear();
      vhitpadsAfterGEMsTime.clear();
      vhitpadsAfterGEMsZDrift.clear();
      vhitpadcentre.clear();
      vhitpadgems.clear();
      npoints = 1000; // sample 1k points in circle - could probably reduce this
      if(SizevSmearedRHit>0){
	// for(Int_t Deltainc=0; Deltainc<SizevSmearedRHit; Deltainc++){
	for(Deltainc=0; Deltainc<1; Deltainc++){// only really care about any of the deltas to take as the circle centre
	    
	  x0 = vSmearedXHit[Deltainc]*10.0;// convert from cm to mm 
	  y0 = vSmearedYHit[Deltainc]*10.0;// convert from cm to mm
	  // vhitpadcentre= GetPadLoadedQuick(x0,
	  // 				   y0,
	  // 				   hitz*1000.0,
	  // 				   hReadoutPads);
	  
	  for(circleinc=0; circleinc<npoints; circleinc++){

	    theta = RandomVarCircle.Uniform(0,2.0*TMath::Pi()); 
	    radius = ChargeCloudRadiusGem2*TMath::Sqrt(RandomVarCircle.Uniform());
	      
	    x = x0 + radius * TMath::Cos(theta);
	    y = y0 + radius * TMath::Sin(theta);
	      
	    // get hit pad in digi
	    // GetPadLoaded works in mm
	    if (!GetPadLoadedSuperQuick(x,
					y,
					hitz*1000.0,
					planeid,
					ringid,
					padid)	) continue;
	    
	    vhitpadsAfterGEMsID.push_back();
	    vhitpadsAfterGEMsRing.push_back(ringid);
	    vhitpadsAfterGEMsPad.push_back(padid);
	    vhitpadsAfterGEMsPlane.push_back(planeid);
	    vhitpadsAfterGEMsTime.push_back(vSmearedDriftTimes[Deltainc]); // ns
	    vhitpadsAfterGEMsZDrift.push_back(vSmearedZDrift[Deltainc]/100.0); // convert z to gem into m

	    // cout << "circle  ring " << vhitpadgems[1] << " pad " << vhitpadgems[2]
	    // 	 << " plane " << vhitpadgems[3] << endl;
	    
	  }//circle points
	  vhitpadcentre.clear();
	}// delta e for
      }// if we have delta electrons

     // remove duplicate pads for the text file
      vhitpadsAfterGEMsIDred.clear();
      vhitpadsAfterGEMsRingred.clear();
      vhitpadsAfterGEMsPadred.clear();
      vhitpadsAfterGEMsPlanered.clear();
      vhitpadsAfterGEMsTimered.clear();
      vhitpadsAfterGEMsZDriftred.clear();

#IFDEF FALSE
      std::unordered_set<int> seen;
      std::vector<size_t> keep_indices;

      for(size_t i=0; i<vhitpadsAfterGEMsID.size(); i++){
	if(seen.find(vhitpadsAfterGEMsID[i]) == seen.end()){
	  seen.insert(vhitpadsAfterGEMsID[i]);
	  keep_indices.push_back(i);
	}
      }

      auto filter_int = [&](std::vector<int>& v){
	std::vector<int> temp;
	for(size_t i : keep_indices) temp.push_back(v[i]);
	v=temp;
      };
      auto filter_double = [&](std::vector<double>& v){
	std::vector<double> temp;
	for(size_t i : keep_indices) temp.push_back(v[i]);
	v=temp;
      };

      filter_int(vhitpadsAfterGEMsID);
      filter_int(vhitpadsAfterGEMsRing);
      filter_int(vhitpadsAfterGEMsPad);
      filter_int(vhitpadsAfterGEMsPlane);
      filter_double(vhitpadsAfterGEMsTime);
      filter_double(vhitpadsAfterGEMsZDrift);
#ENDIF
      
      const int hit_pid = (*T_poi->SBS_mTPC_hit_pid)[hitinc];
      add_hit((*T_poi->SBS_mTPC_hit_edep)[hitinc], hit_pid, hit_pid == 2212);
    }// tdis  hit loop


    
    nprotons_gen = RandomVar.Poisson(nprotons_avg);
    for(Int_t ev_pqe=0; ev_pqe<nprotons_gen; ev_pqe++){
      if(ipqe_global>=Npqe_total){
	cout << " POI Evt: " << ev_poi << " global elastic proton index beyond total number of available elastic protons: rolling back index to 0" << endl;
	ipqe_global = 0;
      }
      T_pqe->GetEntry(ipqe_global);
      acctime0 = RandomVar.Uniform(-1000., 1000.);
      for(int hitinc = 0; hitinc<T_pqe->SBS_mTPC_hit_nhits; hitinc++){
      
	hitx =  (*(T_pqe->SBS_mTPC_hit_xhitg))[hitinc];
	hity =  (*(T_pqe->SBS_mTPC_hit_yhitg))[hitinc];
	hitz =  (*(T_pqe->SBS_mTPC_hit_zhitg))[hitinc];
      
	if (!GetPadLoadedSuperQuick(hitx*1000.0,
			       hity*1000.0,
			       hitz*1000.0,
			       planeid,
			       ringid,
			       padid)) continue;
	
	HitTime = (*(T_pqe->SBS_mTPC_hit_tavg))[hitinc];
	// ztogem must be in cm since diff coeffs in cm
	ztogem =  ZtoGEM(hitz*1000.0, planeid); // convert argument, from g4, to mm for fncn, return is mm
	ztogem = ztogem/10.0; // convert to cm
	drifttime = (ztogem*10000.0)/DriftVelocity;// convert z to gem from cm to um, result will be ns
	TotalTime = acctime0+HitTime+drifttime;

      
	const int hit_pid = (*T_pqe->SBS_mTPC_hit_pid)[hitinc];
	add_hit((*T_pqe->SBS_mTPC_hit_edep)[hitinc], hit_pid, false);
      }// elastic protons hit loop
      ipqe_global++;
    }
    
    npiplus_gen = RandomVar.Poisson(npiplus_avg);
    for(Int_t ev_pip=0; ev_pip<npiplus_gen; ev_pip++){
      if(ipip_global>=Npip_total){
	cout << " POI Evt: " << ev_poi << " global pi+ index beyond total number of available pi+: rolling back index to 0" << endl;
	ipip_global = 0;
      }
      T_pip->GetEntry(ipip_global);
      acctime0 = RandomVar.Uniform(-1000., 1000.);
      for(int hitinc = 0; hitinc<T_pip->SBS_mTPC_hit_nhits; hitinc++){
      
	hitx =  (*(T_pip->SBS_mTPC_hit_xhitg))[hitinc];
	hity =  (*(T_pip->SBS_mTPC_hit_yhitg))[hitinc];
	hitz =  (*(T_pip->SBS_mTPC_hit_zhitg))[hitinc];
      
	if (!GetPadLoadedSuperQuick(hitx*1000.0,
			       hity*1000.0,
			       hitz*1000.0,
			       planeid,
			       ringid,
			       padid)) continue;
      
	HitTime = (*(T_pip->SBS_mTPC_hit_tavg))[hitinc];
	// ztogem must be in cm since diff coeffs in cm
	ztogem =  ZtoGEM(hitz*1000.0, planeid); // convert argument, from g4, to mm for fncn, return is mm
	ztogem = ztogem/10.0; // convert to cm
	drifttime = (ztogem*10000.0)/DriftVelocity;// convert z to gem from cm to um, result will be ns
	TotalTime = acctime0+HitTime+drifttime;

      
	const int hit_pid = (*T_pip->SBS_mTPC_hit_pid)[hitinc];
	add_hit((*T_pip->SBS_mTPC_hit_edep)[hitinc], hit_pid, false);
      }// pi+ hit loop
      ipip_global++;
    }
    
    npiminus_gen = RandomVar.Poisson(npiminus_avg);
    for(Int_t ev_pim=0; ev_pim<npiminus_gen; ev_pim++){
      if(ipim_global>=Npim_total){
	cout << " POI Evt: " << ev_poi << " global pi- index beyond total number of available pi-: rolling back index to 0" << endl;
	ipim_global = 0;
      }
      T_pim->GetEntry(ipim_global);
      acctime0 = RandomVar.Uniform(-1000., 1000.);
      for(int hitinc = 0; hitinc<T_pim->SBS_mTPC_hit_nhits; hitinc++){
      
	hitx =  (*(T_pim->SBS_mTPC_hit_xhitg))[hitinc];
	hity =  (*(T_pim->SBS_mTPC_hit_yhitg))[hitinc];
	hitz =  (*(T_pim->SBS_mTPC_hit_zhitg))[hitinc];
      
	if (!GetPadLoadedSuperQuick(hitx*1000.0,
			       hity*1000.0,
			       hitz*1000.0,
			       planeid,
			       ringid,
			       padid)) continue;
      
	HitTime = (*(T_pim->SBS_mTPC_hit_tavg))[hitinc];
	// ztogem must be in cm since diff coeffs in cm
	ztogem =  ZtoGEM(hitz*1000.0, planeid); // convert argument, from g4, to mm for fncn, return is mm
	ztogem = ztogem/10.0; // convert to cm
	drifttime = (ztogem*10000.0)/DriftVelocity;// convert z to gem from cm to um, result will be ns
	TotalTime = acctime0+HitTime+drifttime;

      
	const int hit_pid = (*T_pim->SBS_mTPC_hit_pid)[hitinc];
	add_hit((*T_pim->SBS_mTPC_hit_edep)[hitinc], hit_pid, false);
      }// pi- hit loop
      ipim_global++;
    }
    
    
    nbeambkgdhits_gen = RandomVar.Poisson(h1_mTPChits_Z_electrons->Integral());
    for(Int_t ev_beam=0; ev_beam<nbeambkgdhits_gen; ev_beam++){
      acctime0 = RandomVar.Uniform(-1000.0, 1000.0);
      edep = h1_mTPChits_E_electrons->GetRandom()*1.e-9; // eV histogram -> GeV
      hitz = h1_mTPChits_Z_electrons->GetRandom();
      binz = h2D_mTPChits_RvZ_electrons->GetXaxis()->FindBin(hitz);
      hitr = h1_mTPChits_R_electrons[binz-1]->GetRandom();
      hitphi = RandomVar.Uniform(0.0, 6.283185307);//0->twopi
      hitx = hitr*cos(hitphi);
      hity = hitr*sin(hitphi);
      
      if (!GetPadLoadedSuperQuick(hitx*1000.0,
			     hity*1000.0,
			     hitz*1000.0,
			     planeid,
			     ringid,
			     padid)) continue;
      
      ztogem =  ZtoGEM(hitz*1000.0, planeid); // convert argument, from g4, to mm for fncn, return is mm
      ztogem = ztogem/10.0; // convert to cm
      drifttime = (ztogem*10000.0)/DriftVelocity;
      TotalTime = acctime0+drifttime;
      add_hit(edep, 11, false);
    }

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

    //EventCounter++;
  } //------------------------------------------------------------ end event loop
 
  cout << endl;
 
  //============================================================================
 
 
  // CLOSE FILES
  TxtFileOut.close();
 
  
} //------------------------------------------------------------ end main function
  
  vector<Double_t> CalcCharge(Double_t Edep, Double_t PathLength){
    // helium values from pdg table 33.5
    Double_t He_density = 0.179; // mg/cm^3
    Double_t He_Ex = 19.8; // eV
    Double_t He_Ei = 24.6; // eV
    Double_t He_Wi = 41.3; // eV
    Double_t He_dEdx_MIP = 0.32; // 0.32 keV/cm
    Double_t He_Np = 3.5; // cm^-1
    Double_t He_Nt = 8.0; // cm^-1
    // methane values from pdg table 33.5
    Double_t CH4_density = 0.667; // mg/cm^3
    Double_t CH4_Ex = 8.8; // eV
    Double_t CH4_Ei = 12.6; // eV
    Double_t CH4_Wi = 30.0; // eV
    Double_t CH4_dEdx_MIP = 1.61; // 0.32 keV/cm
    Double_t CH4_Np = 28.0; // cm^-1
    Double_t CH4_Nt = 54.0; // cm^-1
    
    Double_t He_Frac = 0.7;//0.9;
    Double_t CH4_Frac = 0.3;//0.1;
    Double_t Mix_Nt = (He_Frac*He_Nt) + (CH4_Frac*CH4_Nt); // cm^-1
    Double_t Mix_Wi = (He_Frac*He_Wi) + (CH4_Frac*CH4_Wi); // cm^-1
    // cout << "Wi of mix " << Mix_Wi << endl;
    
    Double_t PathLengthIncm = PathLength*100.0; // assume g4 in [m]
    // cout << "PathLengthincm " << PathLengthIncm << endl;
    
    Double_t EDepInkeV = Edep*1000000.0;
    // cout << "EDep in keV " << EDepInkeV << endl;
    
    Double_t EDep_keVPercm = EDepInkeV/PathLengthIncm;
    Double_t EDep_eVPercm = EDep_keVPercm*1000.0;
    Double_t NDeltaElecPercm = EDep_eVPercm/Mix_Wi; // this is per cm
    // cout << "NDeltaElec per cm " << NDeltaElecPercm << endl;
    
    Double_t NDeltaElec = NDeltaElecPercm * PathLengthIncm;
    // cout << "NDeltaElec per path length " << NDeltaElec << endl;
    
    Double_t GainDoubleGem = GEMGain;
    Double_t TotalElec = GainDoubleGem * NDeltaElec;
    
    Double_t ChargeElectronInfC = 1.60217662e-19/1.0e-15;
    // Double_t Charge = NDeltaElec * ChargeElectronInfC;
    Double_t Charge = TotalElec * ChargeElectronInfC;
    
    vector<Double_t> vreturn;
    vreturn.push_back(Charge);
    vreturn.push_back(NDeltaElec);
    vreturn.push_back(TotalElec);
    
    return vreturn;
  }
  
  
  Double_t ZtoGEM(Double_t zpos, Int_t planeid) {
    // Mapping already checked the active volume; return distance in mm.
    return std::abs(zpos - ReadoutZ[planeid]);
  }

  // incCell 0 Z of readout is -0.24987;
  // incCell 1 Z of readout is -0.15013;
  // incCell 2 Z of readout is -0.14987;
  // incCell 3 Z of readout is -0.0501305;
  // incCell 4 Z of readout is -0.0498695;
  // incCell 5 Z of readout is 0.0498695;
  // incCell 6 Z of readout is 0.0501305;
  // incCell 7 Z of readout is 0.14987;
  // incCell 8 Z of readout is 0.15013;
  // incCell 9 Z of readout is 0.24987;
