#include <TROOT.h>
#include "THaEvent.h"
#include <TChain.h>
#include <TFile.h>
#include <TClass.h>
#include <TLatex.h>
#include <TH2.h>
#include <TStyle.h>
#include <TCanvas.h>
#include <cstdlib>
#include <TMath.h>
#include <iostream>
#include <iomanip>

void Offsets(Int_t run)
{

  const Int_t nBlock = 1080;
  const Int_t nRow = 36;
  const Int_t nColumn = 30;
  Int_t blockX;
  Int_t blockY;
  const Double_t setTime = 150.; //desired time to align the blocks to
  const Double_t replayOffset[nBlock] = {0.}; //if data was replayed with offsets applied, put the offsets used here
  
  const Int_t nDisplay = 16; //number of histograms to display on one page
  Int_t currentDisplay = 0;
  const Int_t nCanvas = nBlock/nDisplay + 1;
  Int_t currentCanvas = 0;
  TCanvas *c[nCanvas];
  TH1F *h[nBlock];
  Int_t maxbin[nBlock];
  Double_t pulseTime[nBlock];
  Double_t maxval[nBlock];
  TF1 *fitb1[nBlock];
  TF1 *fitb2[nBlock];
  TF1 *fit1[nBlock];
  TF1 *fit2[nBlock];
  Double_t bkgamp[nBlock];
  Double_t bkgmean[nBlock];
  Double_t bkgstddev[nBlock];
  Double_t mean[nBlock];
  Double_t stddev[nBlock];
  Double_t background[nBlock];
  Double_t noise[nBlock];
  Double_t chi2[nBlock];
  Double_t ndf[nBlock];
  Int_t fitstatus[nBlock] = {0}; //0->fit succeeded, 1->fit failed, 2->low stats
  TLine *meanline[nBlock];
  Double_t offset[nBlock];
  Double_t changeOffset[nBlock];
  TCanvas *cFitTime;
  TH2F *hFitTime;
  TCanvas *cChange;
  TH2F *hChange;
  TCanvas *cOffset;
  TH2F *hOffset;
  TCanvas *cMaxval;
  TH2F *hMaxval;
  TCanvas *cBackground;
  TH2F *hBackground;
  TCanvas *cPeakvBackground;
  TGraph *gPeakvBackground;
  TCanvas *cSNRatio;
  TH2F *hSNRatio;
  TCanvas *cChi2;
  TH2F *hChi2;
  TCanvas *cStddev;
  TH2F *hStddev;
  Bool_t skipEdges = kFALSE;


  //load root file
  TString filename = Form("/cache/hallc/c-nps/analysis/pass1/replays/skim/nps_hms_skim_%i_1_-1.root", run);
  TFile *f = new TFile(filename);
  TTree *tree = (TTree*)f->Get("T");
  Double_t NPS_cal_fly_goodAdcTdcDiffTime[nBlock];
  TBranch *b_NPS_cal_fly_goodAdcTdcDiffTime;
  tree->SetBranchAddress("NPS.cal.fly.goodAdcTdcDiffTime", NPS_cal_fly_goodAdcTdcDiffTime, &b_NPS_cal_fly_goodAdcTdcDiffTime);
  if (tree == 0) return;

  Long64_t nentries = tree->GetEntriesFast();
  //nentries = 100000;

  ofstream outFile;


  gStyle->SetOptStat("ne");
  gStyle->SetOptFit(100);


  //create and fill pulse time histograms for cal blocks
  for (Int_t i = 0; i < nBlock; i++) {
    h[i] = new TH1F(Form("Block_%i", i), "", 160, 110, 190);
  }
  
  if (skipEdges) cout << "Skipping edge blocks" << endl;

  for (Long64_t jentry = 0; jentry < nentries; jentry++) {
    if ((jentry%10000)==0) cout << jentry << " out of " << nentries << " entries processed."<< endl;
    tree->GetEntry(jentry);

    for (Int_t i = 0; i < nBlock; i++) {
      if (skipEdges) {
	if ((i / nColumn) < 1 || (i / nColumn) > (nRow - 2) || (i % nColumn) < 1 || (i % nColumn) > (nColumn - 2)) continue;
      }
      if (NPS_cal_fly_goodAdcTdcDiffTime[i] > 1000) continue;
      h[i]->Fill(NPS_cal_fly_goodAdcTdcDiffTime[i]);
    }

  }
  
  for (Int_t i = 0; i < nBlock; i++) {
    if (h[i]->GetEntries() < 1) {
      cout << "No events in histogram for block " << i << ", cannot not be drawn." << endl;
      fitstatus[i] = 1;
      continue;
    }
      if (skipEdges) {
	if (i < 60 || i > 1019 || (i % 30) < 6 || (i % 30) > 27) {
	  stddev[i] = 0;
	  background[i] = 0;
	  maxval[i] = 0;
	  continue;
	}
      }
    maxbin[i] = h[i]->GetMaximumBin();
    pulseTime[i] = h[i]->GetXaxis()->GetBinCenter(maxbin[i]);
    maxval[i] = h[i]->GetMaximum();

    //Fit background of pulse time histograms
    //Gaussians spaced by 2ns
    
    fitb1[i] = new TF1("fitb1", "[0]+[1]*(exp(-0.5*(pow((x-[2])/[3],2)))+exp(-0.5*(pow((x-[2]-2)/[3],2)))+exp(-0.5*(pow((x-[2]-4)/[3],2)))+exp(-0.5*(pow((x-[2]-6)/[3],2)))+exp(-0.5*(pow((x-[2]-8)/[3],2)))+exp(-0.5*(pow((x-[2]+2)/[3],2)))+exp(-0.5*(pow((x-[2]+4)/[3],2)))+exp(-0.5*(pow((x-[2]+6)/[3],2)))+exp(-0.5*(pow((x-[2]+8)/[3],2))))", 116., 134.);
    fitb1[i]->SetParameters(100., maxval[i]/5., 125., 0.5);
    fitb1[i]->SetParLimits(0, 0., maxval[i]/3.);
    fitb1[i]->SetParLimits(1, 0., maxval[i]/3.);
    fitb1[i]->SetParLimits(2, 124., 126.);
    fitb1[i]->SetParLimits(3, 0., 1.);
    h[i]->Fit("fitb1", "RQ0");

    background[i] = fitb1[i]->GetParameter(0);
    bkgamp[i] = fitb1[i]->GetParameter(1);
    bkgmean[i] = fitb1[i]->GetParameter(2);
    bkgstddev[i] = fitb1[i]->GetParameter(3);

    //refit background
    
    fitb2[i] = new TF1("fitb2", "[0]+[1]*(exp(-0.5*(pow((x-[2])/[3],2)))+exp(-0.5*(pow((x-[2]-2)/[3],2)))+exp(-0.5*(pow((x-[2]-4)/[3],2)))+exp(-0.5*(pow((x-[2]-6)/[3],2)))+exp(-0.5*(pow((x-[2]-8)/[3],2)))+exp(-0.5*(pow((x-[2]+2)/[3],2)))+exp(-0.5*(pow((x-[2]+4)/[3],2)))+exp(-0.5*(pow((x-[2]+6)/[3],2)))+exp(-0.5*(pow((x-[2]+8)/[3],2))))", 116., 134.);
    fitb2[i]->SetParameters(background[i], bkgamp[i], bkgmean[i], bkgstddev[i]);
    fitb2[i]->SetParLimits(0, 0., maxval[i]/3.);
    fitb2[i]->SetParLimits(1, 0., maxval[i]/3.);
    fitb2[i]->SetParLimits(2, 124., 126.);
    fitb2[i]->SetParLimits(3, 0., 1.);
    h[i]->Fit("fitb2", "RQ0");

    background[i] = fitb2[i]->GetParameter(0);
    bkgamp[i] = fitb2[i]->GetParameter(1);
    bkgmean[i] = fitb2[i]->GetParameter(2);
    bkgstddev[i] = fitb2[i]->GetParameter(3);

    //fit coincidence peak
    //Gaussian + fitted background function
    
    fit1[i] = new TF1("fit1", "gaus(0)+[3]+[4]*(exp(-0.5*(pow((x-[5])/[6],2)))+exp(-0.5*(pow((x-[5]-2)/[6],2)))+exp(-0.5*(pow((x-[5]-4)/[6],2)))+exp(-0.5*(pow((x-[5]-6)/[6],2)))+exp(-0.5*(pow((x-[5]-8)/[6],2)))+exp(-0.5*(pow((x-[5]+2)/[6],2)))+exp(-0.5*(pow((x-[5]+4)/[6],2)))+exp(-0.5*(pow((x-[5]+6)/[6],2)))+exp(-0.5*(pow((x-[5]+8)/[6],2))))", pulseTime[i] - 9.0, pulseTime[i] + 9.0);
    fit1[i]->SetParameters(maxval[i] - background[i], setTime, 2., background[i], bkgamp[i], setTime, bkgstddev[i]);

    fit1[i]->SetParLimits(0, 0., maxval[i]);
    fit1[i]->SetParLimits(1, pulseTime[i] - 4., pulseTime[i] + 4.);
    fit1[i]->SetParLimits(2, 0., 10.);
    fit1[i]->FixParameter(3, background[i]);
    fit1[i]->FixParameter(4, bkgamp[i]);
    fit1[i]->SetParLimits(5, pulseTime[i] - 1., pulseTime[i] + 1.);
    fit1[i]->FixParameter(6, bkgstddev[i]);
    h[i]->Fit("fit1", "RQ0B");
    mean[i] = fit1[i]->GetParameter(1);
    stddev[i] = fit1[i]->GetParameter(2);

    //refit coincidence peak
    
    fit2[i] = new TF1("fit2", "gaus(0)+[3]+[4]*(exp(-0.5*(pow((x-[5])/[6],2)))+exp(-0.5*(pow((x-[5]-2)/[6],2)))+exp(-0.5*(pow((x-[5]-4)/[6],2)))+exp(-0.5*(pow((x-[5]-6)/[6],2)))+exp(-0.5*(pow((x-[5]-8)/[6],2)))+exp(-0.5*(pow((x-[5]+2)/[6],2)))+exp(-0.5*(pow((x-[5]+4)/[6],2)))+exp(-0.5*(pow((x-[5]+6)/[6],2)))+exp(-0.5*(pow((x-[5]+8)/[6],2))))", pulseTime[i] - 9.0, pulseTime[i] + 9.0);
    fit2[i]->SetParameters(maxval[i] - background[i], mean[i], stddev[i], background[i], bkgamp[i], fit1[i]->GetParameter(5), bkgstddev[i]);

    fit2[i]->SetParLimits(0, 0., maxval[i]);
    fit2[i]->SetParLimits(1, pulseTime[i] - 4., pulseTime[i] + 4.);
    fit2[i]->SetParLimits(2, 0., 10.);
    fit2[i]->FixParameter(3, background[i]);
    fit2[i]->FixParameter(4, bkgamp[i]);
    fit2[i]->SetParLimits(5, pulseTime[i] - 1., pulseTime[i] + 1.);
    fit2[i]->FixParameter(6, bkgstddev[i]);
    h[i]->Fit("fit2", "RQB");
    
    mean[i] = fit2[i]->GetParameter(1);
    stddev[i] = fit2[i]->GetParameter(2);
    background[i] = fit2[i]->GetParameter(3);
    noise[i] = 0.5*(h[i]->GetBinContent(h[i]->FindBin(bkgmean[i]))+h[i]->GetBinContent(h[i]->FindBin(bkgmean[i]+1.)));
    chi2[i] = fit2[i]->GetChisquare();
    ndf[i] = fit2[i]->GetNDF();

    if (h[i]->GetEntries() < nentries/1080. || maxval[i] < 100) {
      fitstatus[i] = 2;
      cout << "Block " << i << " has low statistics!" << endl;
    }

    //basic checks on fit
    
    if (stddev[i] > 10.) fitstatus[i] = 1;
    if (background[i] > 10000. || background[i] < -100.) fitstatus[i] = 1;
    if (fit2[i]->GetParameter(0) < maxval[i]/5.) fitstatus[i] = 1;
    if (abs(mean[i]-setTime) > 10.0) fitstatus[i] = 1;
    if (fit2[i]->GetParameter(4) > fit2[i]->GetParameter(0)) fitstatus[i] = 1;

    //create canvases
    
    if (currentDisplay == 0) {
      c[currentCanvas] = new TCanvas(Form("c%i",currentCanvas),Form("c%i",currentCanvas),1200,800);
      c[currentCanvas]->DivideSquare(nDisplay);
    }
    
    c[currentCanvas]->cd(currentDisplay+1);
    h[i]->Draw();
    gPad->SetLogy();
    if(fitstatus[i]==1) h[i]->SetLineColor(kRed); //fit failed -> red histo
    if(fitstatus[i]==2) h[i]->SetLineColor(kGreen+2); //low statistics -> green histo
    currentDisplay++;

    if (currentDisplay == nDisplay) {
      currentCanvas++;
      currentDisplay = 0;
    }
    
  }

  //calculate block offsets
  for (Int_t i = 0; i < nBlock; i++) {
    if (fitstatus[i] == 1) {
      offset[i] = replayOffset[i]; //if fit failed, don't update offsets
      changeOffset[i] = -1000.;
    }
    else {
      changeOffset[i] = setTime - mean[i];
      offset[i] = changeOffset[i] + replayOffset[i];
    }

  }

  /*cout << "Changes to previous offsets:" << endl;
  for (Int_t i = 0; i < nBlock; i++) {
    cout << fixed;
    cout << setprecision(2);
    cout << changeOffset[i] << ", ";
    if (i % 30 == 29) cout << endl;
  }

  cout << endl << "-----------------------------------------" << endl;
  cout << "-----------------------------------------" << endl;
  cout << "-----------------------------------------" << endl << endl;

  cout << "Overall offsets to set pulse time to " << setTime <<":" << endl;
  for (Int_t i = 0; i < nBlock; i++) {
    cout << fixed;
    cout << setprecision(2);
    cout << offset[i] << ", ";
    if (i % 30 == 29) cout << endl;
   }

  cout << endl << "-----------------------------------------" << endl;
  cout << "-----------------------------------------" << endl;
  cout << "-----------------------------------------" << endl << endl;

  cout << "Peak number of events:" << endl;
  for (Int_t i = 0; i < nBlock; i++) {
    cout << maxval[i] << ", ";
    if (i % 30 == 29) cout << endl;
  }

  cout << endl << "-----------------------------------------" << endl;
  cout << "-----------------------------------------" << endl;
  cout << "-----------------------------------------" << endl << endl;

  cout << "Background events:" << endl;
  for (Int_t i = 0; i < nBlock; i++) {
    cout << background[i] << ", ";
    if (i % 30 == 29) cout << endl;
    }

  cout << endl << "-----------------------------------------" << endl;
  cout << "-----------------------------------------" << endl;
  cout << "-----------------------------------------" << endl << endl;

  cout << "Std dev of pulse time fit:" << endl;
  for (Int_t i = 0; i < nBlock; i++) {
    cout << stddev[i] << ", ";
    if (i % 30 == 29) cout << endl;
    }*/

  //write output file
  
  outFile.open(Form("Offsets_%i_test.txt", run), ios::out);

  for (Int_t i = 0; i < nBlock; i++) {
    outFile << setprecision(2) << fixed;
    if (i % 30 == 0 && i != 0) {
      outFile << endl;
    }
    outFile << offset[i] << " ";
  }

  outFile.close();

  //create summary histograms
  
  TH2F *hLabels = new TH2F("Block Labels", "Block Labels", 30, 0, 30, 36, 0, 36);
  
  hFitTime = new TH2F("Pulse Time", "Fitted Pulse Time", 30, 0, 30, 36, 0, 36);
  hChange = new TH2F("Offset Change", "Change to Offset from Previous", 30, 0, 30, 36, 0, 36);
  hOffset = new TH2F("Offset", "Overall Offset", 30, 0, 30, 36, 0, 36);
  hMaxval = new TH2F("Peak", "Peak Value from Data", 30, 0, 30, 36, 0, 36);
  hBackground = new TH2F("Bkg", "Average background from Data", 30, 0, 30, 36, 0, 36);
  gPeakvBackground = new TGraph();
  hSNRatio = new TH2F("S/N Ratio", "S/N Ratio (Peak Value/Avg of Background)", 30, 0, 30, 36, 0, 36);
  hChi2 = new TH2F("Chi2/NDF", "Chi2/NDF", 30, 0, 30, 36, 0, 36);
  hStddev = new TH2F("Std Dev", "Standard Deviation from Fit", 30, 0, 30, 36, 0, 36);
  for (Int_t i = 0; i < nBlock; i++) {
    blockX = i % 30;
    blockY = i / 30;
    hLabels->Fill(blockX, blockY, i);
    hOffset->Fill(blockX, blockY, offset[i]);
    if(fitstatus[i] != 1) {
      hFitTime->Fill(blockX, blockY, mean[i]);
      hChange->Fill(blockX, blockY, changeOffset[i]);
      hMaxval->Fill(blockX, blockY, maxval[i]);
      hBackground->Fill(blockX, blockY, noise[i]);
      gPeakvBackground->SetPoint(i, noise[i], maxval[i]);
      hSNRatio->Fill(blockX, blockY, maxval[i]/noise[i]);
      hChi2->Fill(blockX, blockY, chi2[i]/ndf[i]);
      hStddev->Fill(blockX, blockY, stddev[i]);
    }
  }


  cFitTime = new TCanvas("cFitTime","cFitTime",1200,800);
  hFitTime->SetStats(0);
  hFitTime->Draw("colz");
  hFitTime->GetXaxis()->SetLabelSize(0.02);
  hFitTime->GetXaxis()->SetNdivisions(30);
  hFitTime->GetXaxis()->SetTickLength(1);
  hFitTime->GetYaxis()->SetLabelSize(0.02);
  hFitTime->GetYaxis()->SetNdivisions(36);
  hFitTime->GetYaxis()->SetTickLength(1);
  hFitTime->SetMinimum(140);
  hFitTime->SetMaximum(160);
  hLabels->Draw("text same");

  cChange = new TCanvas("cChange","cChange",1200,800);
  hChange->SetStats(0);
  hChange->Draw("colz");
  hChange->GetXaxis()->SetLabelSize(0.02);
  hChange->GetXaxis()->SetNdivisions(30);
  hChange->GetXaxis()->SetTickLength(1);
  hChange->GetYaxis()->SetLabelSize(0.02);
  hChange->GetYaxis()->SetNdivisions(36);
  hChange->GetYaxis()->SetTickLength(1);
  hChange->SetMinimum(-10);
  hChange->SetMaximum(10);
  hLabels->Draw("text same");

  cOffset = new TCanvas("cOffset","cOffset",1200,800);
  hOffset->SetStats(0);
  hOffset->Draw("colz");
  hOffset->GetXaxis()->SetLabelSize(0.02);
  hOffset->GetXaxis()->SetNdivisions(30);
  hOffset->GetXaxis()->SetTickLength(1);
  hOffset->GetYaxis()->SetLabelSize(0.02);
  hOffset->GetYaxis()->SetNdivisions(36);
  hOffset->GetYaxis()->SetTickLength(1);
  hLabels->Draw("text same");

  cMaxval = new TCanvas("cMaxval","cMaxval",1200,800);
  hMaxval->SetStats(0);
  hMaxval->Draw("colz");
  hMaxval->GetXaxis()->SetLabelSize(0.02);
  hMaxval->GetXaxis()->SetNdivisions(30);
  hMaxval->GetXaxis()->SetTickLength(1);
  hMaxval->GetYaxis()->SetLabelSize(0.02);
  hMaxval->GetYaxis()->SetNdivisions(36);
  hMaxval->GetYaxis()->SetTickLength(1);
  hLabels->Draw("text same");

  cBackground = new TCanvas("cBackground","cBackground",1200,800);
  hBackground->SetStats(0);
  hBackground->Draw("colz");
  hBackground->GetXaxis()->SetLabelSize(0.02);
  hBackground->GetXaxis()->SetNdivisions(30);
  hBackground->GetXaxis()->SetTickLength(1);
  hBackground->GetYaxis()->SetLabelSize(0.02);
  hBackground->GetYaxis()->SetNdivisions(36);
  hBackground->GetYaxis()->SetTickLength(1);
  hLabels->Draw("text same");

  cPeakvBackground = new TCanvas("cPeakvBackground","cPeakvBackground",1200,800);
  gPeakvBackground->Draw("AP");
  gPeakvBackground->SetMarkerStyle(6);
  gPeakvBackground->SetTitle("Peak Value vs Background Value;Background Value;Peak Value");

  cSNRatio = new TCanvas("cSNRatio","CSNRatio",1200,800);
  hSNRatio->SetStats(0);
  hSNRatio->Draw("colz");
  hSNRatio->GetXaxis()->SetLabelSize(0.02);
  hSNRatio->GetXaxis()->SetNdivisions(30);
  hSNRatio->GetXaxis()->SetTickLength(1);
  hSNRatio->GetYaxis()->SetLabelSize(0.02);
  hSNRatio->GetYaxis()->SetNdivisions(36);
  hSNRatio->GetYaxis()->SetTickLength(1);
  hLabels->Draw("text same");

  cChi2 = new TCanvas("cChi2","cChi2",1200,800);
  hChi2->SetStats(0);
  hChi2->Draw("colz");
  hChi2->GetXaxis()->SetLabelSize(0.02);
  hChi2->GetXaxis()->SetNdivisions(30);
  hChi2->GetXaxis()->SetTickLength(1);
  hChi2->GetYaxis()->SetLabelSize(0.02);
  hChi2->GetYaxis()->SetNdivisions(36);
  hChi2->GetYaxis()->SetTickLength(1);
  hLabels->Draw("text same");

  cStddev = new TCanvas("cStddev","cStddev",1200,800);
  hStddev->SetStats(0);
  hStddev->Draw("colz");
  hStddev->GetXaxis()->SetLabelSize(0.02);
  hStddev->GetXaxis()->SetNdivisions(30);
  hStddev->GetXaxis()->SetTickLength(1);
  hStddev->GetYaxis()->SetLabelSize(0.02);
  hStddev->GetYaxis()->SetNdivisions(36);
  hStddev->GetYaxis()->SetTickLength(1);
  hLabels->Draw("text same");

  //save summary and block histograms to pdf
  
  cOffset->Print(Form("Offsets_%i_test.pdf(",run));
  cChange->Print(Form("Offsets_%i_test.pdf",run));
  cFitTime->Print(Form("Offsets_%i_test.pdf",run));
  cMaxval->Print(Form("Offsets_%i_test.pdf",run));
  cBackground->Print(Form("Offsets_%i_test.pdf",run));
  cPeakvBackground->Print(Form("Offsets_%i_test.pdf",run));
  cSNRatio->Print(Form("Offsets_%i_test.pdf",run));
  cChi2->Print(Form("Offsets_%i_test.pdf",run));
  cStddev->Print(Form("Offsets_%i_test.pdf",run));
  for (Int_t i = 0; i < currentCanvas; i++) {
    c[i]->Print(Form("Offsets_%i_test.pdf",run));
  }
  c[currentCanvas]->Print(Form("Offsets_%i_test.pdf)",run));

  return;
  
}

void ManyOffsets()
{
  ifstream file;
  Int_t run;
  vector<Int_t> runlist;

  file.open("Offsets_runlist.txt");

  while (file.is_open()) {
    file >> run;
    runlist.push_back(run);
    cout << "Added run " << run << " to run list." << endl;
    if(file.eof()) break;
  }
  runlist.pop_back();
  file.close();

  for (vector<Int_t>::iterator runlistIt = runlist.begin(); runlistIt != runlist.end(); ++runlistIt) {
    cout << "Running offset analysis for run " << *runlistIt << endl;  
    Offsets(*runlistIt);
  }

  return;
  
}
