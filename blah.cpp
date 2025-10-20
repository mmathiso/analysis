#include <TH2.h>
#include <TH1.h>
#include <TFile.h>
#include <TTree.h>
#include <TStyle.h>
#include <TCanvas.h>
#include <cstdlib>
#include <TMath.h>
#include <vector>
#include <iostream>
#include <iomanip>

void drawTime() {
  
  TChain *chT1 = new TChain("T","");
  TString f1 = "/cache/hallc/c-nps/analysis/pass1/replays/skim/nps_hms_skim_4860_1_-1.root?#T";
  chT1->Add(f1,0);

  TChain *chT2 = new TChain("T","");
  TString f2 = "/cache/hallc/c-nps/analysis/pass2/replays/updated/nps_hms_coin_4860_0_1_-1.root?#T";
  chT2->Add(f2,0);

  TH1D *hClusT1 = new TH1D("hClusT1","Cluster Times Without Offsets;Cluster time [ns];Counts",160,130,170);
  TH1D *hClusT2 = new TH1D("hClusT2","Cluster Times With Offsets;Cluster time [ns];Counts",160,130,170);

  Double_t clusT[100] = {0};
  Int_t nClus = 0;
  TBranch *b_clusT;
  TBranch *b_nClus;

  chT1->SetBranchAddress("Ndata.NPS.cal.clusT",&nClus,&b_nClus);
  chT1->SetBranchAddress("NPS.cal.clusT",&clusT,&b_clusT);
  
  gStyle->SetOptStat("ne");
  gStyle->SetOptFit(1);

  Long64_t nentries = chT1->GetEntries();
  //nentries = 100000;

  cout << "File 1" << endl;
  
  for(Long64_t jentry = 0; jentry < nentries; jentry++) {
    if (jentry%10000==0) cout << jentry << " of " << nentries << endl;
    chT1->GetEntry(jentry);
    for(Int_t i = 0; i < nClus; i++) {
      hClusT1->Fill(clusT[i]);
    }    
  }

  chT2->SetBranchAddress("NPS.cal.clusT",&clusT,&b_clusT);
  chT2->SetBranchAddress("Ndata.NPS.cal.clusT",&nClus,&b_nClus);

  nentries = chT2->GetEntries();
  //nentries = 100000;

  cout << "File 2" << endl;
  
  for(Long64_t jentry = 0; jentry < nentries; jentry++) {
    if (jentry%10000==0) cout << jentry << " of " << nentries << endl;
    chT2->GetEntry(jentry);
    for(Int_t i = 0; i < nClus; i++) {
      hClusT2->Fill(clusT[i]);
    }
  }

  TF1 *fit1 = new TF1("fit1","gaus(0)+[3]+[4]*(exp(-0.5*(pow((x-[5])/[6],2)))+exp(-0.5*(pow((x-[5]-2)/[6],2)))+exp(-0.5*(pow((x-[5]-4)/[6],2)))+exp(-0.5*(pow((x-[5]-6)/[6],2)))+exp(-0.5*(pow((x-[5]-8)/[6],2)))+exp(-0.5*(pow((x-[5]+2)/[6],2)))+exp(-0.5*(pow((x-[5]+4)/[6],2)))+exp(-0.5*(pow((x-[5]+6)/[6],2)))+exp(-0.5*(pow((x-[5]+8)/[6],2))))", 155-9, 155+9);
  fit1->SetParameters(9000-2500, 155, 2, 0, 2500, 155, 2);
  fit1->SetParLimits(0,0,20000);
  fit1->SetParLimits(1,153,157);
  fit1->SetParLimits(2,0,4);
  fit1->SetParLimits(3,0,3000);
  fit1->SetParLimits(4,0,4000);
  fit1->SetParLimits(5,153,157);
  fit1->SetParLimits(6,0,20);
  hClusT1->Fit("fit1","RB");


  TF1 *fit2 = new TF1("fit2","gaus(0)+[3]+[4]*(exp(-0.5*(pow((x-[5])/[6],2)))+exp(-0.5*(pow((x-[5]-2)/[6],2)))+exp(-0.5*(pow((x-[5]-4)/[6],2)))+exp(-0.5*(pow((x-[5]-6)/[6],2)))+exp(-0.5*(pow((x-[5]-8)/[6],2)))+exp(-0.5*(pow((x-[5]+2)/[6],2)))+exp(-0.5*(pow((x-[5]+4)/[6],2)))+exp(-0.5*(pow((x-[5]+6)/[6],2)))+exp(-0.5*(pow((x-[5]+8)/[6],2))))", 150-9, 150+9);
  fit2->SetParameters(15000-2500, 150, 2, 0, 3000, 150, 2);
  fit2->SetParLimits(0,0,20000);
  fit2->SetParLimits(1,149,151);
  fit2->SetParLimits(2,0,2);
  fit2->SetParLimits(3,0,3000);
  fit2->SetParLimits(4,0,3000);
  fit2->SetParLimits(5,149,151);
  fit2->SetParLimits(6,0,2);
  hClusT2->Fit("fit2","RB");
  
  TCanvas *cClusT1 = new TCanvas();
  hClusT1->Draw();
  gPad->SetLogy();

  

  TCanvas *cClusT2 = new TCanvas();
  hClusT2->Draw();
  gPad->SetLogy();
  
  
  return;
}

void drawDoublePeak() {
  
  const Int_t nBlocks = 1080;
  TH2F *hLabels = new TH2F("Block Labels", "Block Labels", 30, 0, 30, 36, 0, 36);
  TH2F *hDoublePeak = new TH2F("Double peaks", "Double peaks", 30, 0, 30, 36, 0, 36);
  Int_t blockX;
  Int_t blockY;
  
  for (Int_t i = 0; i < nBlocks; i++) {
    blockX = i % 30;
    //cout << "block " << i << " x: " << blockX << endl;
    blockY = i / 30;
    //cout << "block " << i << " y: " << blockY << endl;
    hLabels->Fill(blockX, blockY, i);
  }

  ifstream file;
  string word;
  Int_t blockNumber;
  file.open("doublepeaklist.txt");

  if(file.is_open()){
    file >> word >> word >> word >> word >> word;
    while(file.is_open()) {
      if(file.eof()) break;

      file >> blockNumber >> word >> word;
      blockX = blockNumber % 30;
      blockY = blockNumber / 30;
      if(word=="y") hDoublePeak->Fill(blockX,blockY);
      file >> word;
      if(word=="y") hDoublePeak->Fill(blockX,blockY);
      file >> word;
      if(word=="y") hDoublePeak->Fill(blockX,blockY);
    }
  }

  blockNumber = 1078;
  blockX = blockNumber % 30;
  blockY = blockNumber / 30;
  hDoublePeak->Fill(blockX, blockY, -3);
  TCanvas *cDoublePeak = new TCanvas("cDoublePeak","cDoublePeak",1200,800);
  hDoublePeak->SetStats(0);
  hDoublePeak->Draw("colz");
  hDoublePeak->GetXaxis()->SetLabelSize(0.02);
  hDoublePeak->GetXaxis()->SetNdivisions(30);
  hDoublePeak->GetXaxis()->SetTickLength(1);
  hDoublePeak->GetYaxis()->SetLabelSize(0.02);
  hDoublePeak->GetYaxis()->SetNdivisions(36);
  hDoublePeak->GetYaxis()->SetTickLength(1);
  //hDoublePeak->SetMinimum(0);
  //hDoublePeak->SetMaximum(2);
  hLabels->Draw("text same");
  return;
}

void drawMoller() {


  return;
}

void drawBeta() {

  TFile *fOld = TFile::Open("/lustre24/expphy/volatile/hallc/nps/mathison/ROOTfiles/COIN/SKIM/nps_hms_skim_1145_1_-1.root");
  TFile *fNew = TFile::Open("/lustre24/expphy/volatile/hallc/nps/mathison/ROOTfiles/COIN/SKIM/nps_hms_skim_1145_1_-1_hodocalib.root");

  TTree *TOld;
  fOld->GetObject("T",TOld);
  TTree *TNew;
  fNew->GetObject("T",TNew);

  Double_t betaOld = 0.;
  Double_t betaNew = 0.;
  Double_t etracknormOld = 0.;
  Double_t etracknormNew = 0.;
  TBranch *b_betaOld;
  TBranch *b_betaNew;
  TBranch *b_etracknormOld;
  TBranch *b_etracknormNew;

  TOld->SetBranchAddress("H.gtr.beta",&betaOld,&b_betaOld);
  TOld->SetBranchAddress("H.cal.etracknorm",&etracknormOld,&b_etracknormOld);
  TNew->SetBranchAddress("H.gtr.beta",&betaNew,&b_betaNew);
  TNew->SetBranchAddress("H.cal.etracknorm",&etracknormNew,&b_etracknormNew);

  TH1D *hBetaOld = new TH1D("betaOld","HMS Hodoscope #beta (v/c);Hodoscope #beta (v/c);Counts",100, 0.4, 1.4);
  TH1D *hBetaNew = new TH1D("betaNew","HMS Hodoscope #beta (v/c);Hodoscope #beta (v/c);Counts",100, 0.4, 1.4);
  
  Long64_t nentries = TOld->GetEntries();
  //nentries = 100000;

  for(Long64_t jentry = 0; jentry < nentries; jentry++) {
    if(jentry%10000==0) cout << jentry << " of " << nentries << endl;
    
    TOld->GetEntry(jentry);
    if(etracknormOld>0.7) hBetaOld->Fill(betaOld);
  }

  nentries = TNew->GetEntries();
  //nentries = 100000;
  
  for(Long64_t jentry = 0; jentry < nentries; jentry++) {
    if(jentry%10000==0) cout << jentry << " of " << nentries << endl;
    
    TNew->GetEntry(jentry);
    if(etracknormNew>0.7) hBetaNew->Fill(betaNew);   
  }

  TCanvas *cBeta = new TCanvas();
  hBetaOld->Draw();
  hBetaOld->SetLineColor(kRed);

  gPad->Update();
  TPaveStats *psOld = (TPaveStats*)hBetaOld->GetListOfFunctions()->FindObject("stats");
  psOld->SetTextColor(kRed);

  hBetaNew->Draw("sames");
  hBetaNew->SetLineColor(kBlue);
  hBetaOld->GetYaxis()->SetRangeUser(0, 1.1*hBetaNew->GetMaximum());
  
  gPad->Update();
  TPaveStats *psNew = (TPaveStats*)hBetaNew->GetListOfFunctions()->FindObject("stats");
  psNew->SetTextColor(kBlue);

  
  TLine *l = new TLine(1., 0., 1., 1.1*hBetaNew->GetMaximum());
  l->Draw("same");
  l->SetLineWidth(3);
  l->SetLineStyle(7);

  return;
}
