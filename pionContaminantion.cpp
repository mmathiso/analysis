#include <iostream>
#include <iomanip>
#include "TGraph2D.h"
#include "TROOT.h"
#include "TFile.h"
#include "TF1.h"
#include "TTree.h"
#include "TSystem.h"

void pionContamination(Int_t run=5903) {

  TString froot = Form("/cache/hallc/c-nps/analysis/pass2/replays/updated/nps_hms_coin_%i_*_1_-1.root",run);
  TString frootcheck = Form("/cache/hallc/c-nps/analysis/pass2/replays/updated/nps_hms_coin_%i_0_1_-1.root",run);

  if(gSystem->AccessPathName(frootcheck)!=0) {
    froot = Form("/cache/hallc/c-nps/analysis/pass2/replays/production/nps_hms_coin_%i_*_1_-1.root",run);
    frootcheck = Form("/cache/hallc/c-nps/analysis/pass2/replays/production/nps_hms_coin_%i_0_1_-1.root",run);
  }
  

  if(gSystem->AccessPathName(frootcheck)==0) {
    TChain *chT = new TChain("T","");
    TString trname = froot+"?#T";
    Int_t nfiles;
    nfiles = chT->Add(trname,0);
    //cout << "done " << chT->GetEntries() << endl;
    cout << nfiles << " file(s) for run " << run << " opened." << endl;

    Int_t nentries = chT->GetEntries();
    //nentries = 50000;

    TH1F *hCergt2 = new TH1F("hCergt2",Form("HMS Cal E/P, Run %i",run), 120, 0., 3.);
    TH1F *hCerlt2 = new TH1F("hCerlt2","hCerlt2", 120, 0., 3.);
    TH1F *hCerlt2cut = new TH1F("hCerlt2cut","hCerlt2cut", 120, 0., 3.);
    TH1F *hCalgt0p6 = new TH1F("hCalgt0p6",Form("Number of Photoelectrons, Run %i",run), 150, 0., 50.);
    TH1F *hCallt0p6 = new TH1F("hCallt0p6","hCallt0p6", 150, 0., 50.);
    TH1F *hCallt0p6cut = new TH1F("hCallt0p6cut","hCallt0p6cut", 150, 0., 50.);
    TH2F *hEPvNpe = new TH2F("hEPvNpe",Form("E/P vs Number of Photoelectrons, Run %i",run), 28, 0., 1.4, 40, 0., 20.);

    Double_t etracknorm, npeSum;

    chT->SetBranchAddress("H.cal.etracknorm",&etracknorm);
    chT->SetBranchAddress("H.cer.npeSum",&npeSum);

    cout << "Done setting branch addresses." << endl;
    
    for(Int_t i = 0; i < nentries; i++){
      if(i%10000==0) cout << i << " of " << nentries << endl;
      chT->GetEntry(i);
      if(etracknorm==0.) continue;
      if(npeSum>2.) hCergt2->Fill(etracknorm);
      if(npeSum<2.) {
	hCerlt2->Fill(etracknorm);
	if(etracknorm>0.6) hCerlt2cut->Fill(etracknorm);
      }
      if(etracknorm>0.6) hCalgt0p6->Fill(npeSum);
      if(etracknorm<0.6) {
	hCallt0p6->Fill(npeSum);
	if(npeSum>2.) hCallt0p6cut->Fill(npeSum);
      }    
      hEPvNpe->Fill(etracknorm,npeSum);
    }

    gStyle->SetOptStat(0);
    
    TH1F *hCerlt2scale = (TH1F*)hCerlt2->Clone();
    hCerlt2->GetXaxis()->SetRangeUser(0.05,0.6);
    Double_t maxVal = hCerlt2->GetMaximum();
    Int_t maxBin = hCerlt2->GetMaximumBin();
    Double_t scaleTo = hCergt2->GetBinContent(maxBin);
    hCerlt2scale->Scale(scaleTo/maxVal);
    hCerlt2cut->Scale(scaleTo/maxVal);
    hCerlt2->GetXaxis()->SetRangeUser(0.,3.);

    TH1F *hCallt0p6scale = (TH1F*)hCallt0p6->Clone();
    hCallt0p6->GetXaxis()->SetRangeUser(0.34,2.);
    maxVal = hCallt0p6->GetMaximum();
    maxBin = hCallt0p6->GetMaximumBin();
    scaleTo = hCalgt0p6->GetBinContent(maxBin);
    hCallt0p6scale->Scale(scaleTo/maxVal);
    hCallt0p6cut->Scale(scaleTo/maxVal);
    hCallt0p6->GetXaxis()->SetRangeUser(0.,50.);

    TCanvas *cEP = new TCanvas();
    hCergt2->Draw();
    hCergt2->GetXaxis()->SetTitle("E/P");
    hCerlt2->Draw("same");
    hCerlt2->SetLineColor(kRed);
    hCerlt2scale->Draw("same hist");
    hCerlt2scale->SetLineColor(kMagenta);
    hCerlt2scale->SetFillColor(kMagenta);
    hCerlt2scale->SetFillStyle(3003);
    hCerlt2cut->Draw("same hist");
    hCerlt2cut->SetLineColor(kGreen+2);
    hCerlt2cut->SetFillColor(kGreen+2);
    hCerlt2cut->SetFillStyle(3003);
    gPad->SetLogy();
    TLine *lEP = new TLine(0.6, 0, 0.6, hCergt2->GetMaximum());
    lEP->Draw();
    lEP->SetLineStyle(2);
    TLegend *legEP = new TLegend(0.7,0.7,0.9,0.9);
    legEP->AddEntry(hCergt2,"Npe > 2","lfp");
    legEP->AddEntry(hCerlt2,"Npe < 2","lfp");
    legEP->AddEntry(hCerlt2scale,"Npe < 2, scaled","lfp");
    legEP->AddEntry(hCerlt2cut,"Pion contamination","lfp");
    legEP->Draw("same");
    Double_t piCont1 = hCerlt2cut->Integral() / hCergt2->Integral( hCergt2->FindBin(0.6), hCergt2->GetNbinsX() );
    cout << piCont1 << endl;
    
    TCanvas *cNpe = new TCanvas();
    hCalgt0p6->Draw();
    hCalgt0p6->GetXaxis()->SetTitle("Number of Photoelectrons");
    hCallt0p6->Draw("same");
    hCallt0p6->SetLineColor(kRed);
    hCallt0p6scale->Draw("same hist");
    hCallt0p6scale->SetLineColor(kMagenta);
    hCallt0p6scale->SetFillColor(kMagenta);
    hCallt0p6scale->SetFillStyle(3003);
    hCallt0p6cut->Draw("same hist");
    hCallt0p6cut->SetLineColor(kGreen+2);
    hCallt0p6cut->SetFillColor(kGreen+2);
    hCallt0p6cut->SetFillStyle(3003);
    gPad->SetLogy();
    TLine *lNpe = new TLine(2., 0, 2., hCalgt0p6->GetMaximum());
    lNpe->Draw();
    lNpe->SetLineStyle(2);
    TLegend *legNpe = new TLegend(0.7,0.7,0.9,0.9);
    legNpe->AddEntry(hCalgt0p6,"E/P > 0.6","lfp");
    legNpe->AddEntry(hCallt0p6,"E/P < 0.6","lfp");
    legNpe->AddEntry(hCallt0p6scale,"E/P < 0.6, scaled","lfp");
    legNpe->AddEntry(hCallt0p6cut,"Pion contamination","lfp");
    legNpe->Draw("same");
    Double_t piCont2 = hCallt0p6cut->Integral() / hCalgt0p6->Integral( hCalgt0p6->FindBin(2.), hCalgt0p6->GetNbinsX() );
    cout << piCont2 << endl;
    
    
    TCanvas *cEPvNpe = new TCanvas();
    hEPvNpe->Draw("LEGO2 0");
    //TLine *lEP2D = new TLine(0.6, 0., 0.6, 20.);
    //lEP2D->Draw();
    //TLine *lNpe2D = new TLine(0, 2., 1.4, 2.);
    //lNpe2D->Draw();
    
  }
  
  else cout << "can't open file" << endl;

  return;
}
