#include <iostream>
#include <iomanip>
#include "TGraph2D.h"
#include "TROOT.h"
#include "TChain.h"
#include "TFile.h"
#include "TF1.h"
#include "TH2.h"
#include "TStyle.h"
#include "TCanvas.h"
#include "TTree.h"
#include "TSystem.h"
#include "THaEvent.h"
#include "readReport.cpp"

void dummySub() 
{
  Int_t run = 5807;
  Double_t charge;
  Int_t dummyrun = 5820;
  Double_t dummycharge;
  Double_t entr_fact = 0.23213; //LH2
  Double_t exit_fact = 0.29571;
  Double_t ytar;
  TBranch *b_ytar;
  TString fname;
  TH1F *hdata;
  TH1F *hdummy;
  TH1F *hsub;

  fname = Form("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_%i_1_-1.root", run);
  TFile *f = new TFile(fname);
  f->Print();
  TTree *tr = (TTree*)f->Get("T");
  tr->SetBranchAddress("H.gtr.y", &ytar, &b_ytar);
  Long64_t nentries = tr->GetEntries();
  
  hdata = new TH1F("Data", "Y_{tar}", 160, -8, 8);

  for (Long64_t ientry = 0; ientry < nentries; ientry++) {
    if (ientry % 10000 == 0) cout << ientry << " out of " << nentries << endl;
    tr->GetEntry(ientry);
    if (ytar < 10 && ytar > -10)
      hdata->Fill(ytar);
  }
  
  charge = readReport(run, "BCM4C charge");
  hdata->Scale(1/charge);

  fname = Form("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_%i_1_-1.root", dummyrun);
  f = new TFile(fname);
  tr = (TTree*)f->Get("T");
  tr->SetBranchAddress("H.gtr.y", &ytar, &b_ytar);
  nentries = tr->GetEntries();
  
  hdummy = new TH1F("Dummy", "Y_{tar}", 160, -8, 8);
  
  for (Long64_t ientry = 0; ientry < nentries; ientry++) {
    if (ientry % 10000 == 0) cout << ientry << " out of " << nentries << endl;
    tr->GetEntry(ientry);
    if (ytar < 10 && ytar > 0)
      hdummy->Fill(ytar, exit_fact);
    if (ytar > -10 && ytar < 0)
      hdummy->Fill(ytar, entr_fact);
  }
  
  dummycharge = readReport(dummyrun, "BCM4C charge");
  hdummy->Scale(1/dummycharge);

  hsub = (TH1F*)hdata->Clone();
  hsub->SetName("Data - Dummy");
  hsub->Add(hdummy,-1);

  TCanvas *c = new TCanvas();
  hdata->Draw("HIST");
  hdata->SetLineColor(kBlack);
  hdummy->Draw("HIST same");
  hdummy->SetLineColor(kBlue);
  hsub->Draw("HIST same");
  hsub->SetLineColor(kRed);
  

return;
}
