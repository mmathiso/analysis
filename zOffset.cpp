#include <iostream>
#include <iomanip>
#include <fstream>
#include "TROOT.h"
#include "TFile.h"
#include "TTree.h"
#include "TSystem.h"
#include "TPaveLabel.h"
#include "TH1F.h"
#include "TCanvas.h"
#include "TGraph2D.h"
#include "TF1.h"
#include "readReport.cpp"
#include "getCerEffDelta.cpp"
#include "getCSBerr.cpp"
#include "getCalEff.cpp"
#include "getKineUnc.cpp"
#include "fidCut.cpp"
#include "collCut.cpp"
#include "getRadCorrW2.cpp"
using namespace std;



void zOffset(string target = "LH2", Double_t centerOffset = 0., Double_t step = 0.1)
{
  TFile *f = new TFile("worksim/dataYield/x60_1_LH2/6769.root");
  

  
  return;

}

void dummy(string kin = "x25_1") {
  
  Int_t run;
  if (kin == "x25_1") run = 5918;
  if (kin == "x25_3") run = 6580;
  if (kin == "x25_4") run = 6941;
  
  if (kin == "x36_1") run = 6004;
  if (kin == "x36_2") run = 6874;
  if (kin == "x36_3") run = 6986;
  if (kin == "x36_4") run = 6427;
  if (kin == "x36_5") run = 6931;
  if (kin == "x36_6") run = 4655;
  
  if (kin == "x50_0") run = 5249;
  if (kin == "x50_1") run = 6698;
  if (kin == "x50_2") run = 6963;
  if (kin == "x50_3") run = 6912;
  
  if (kin == "x60_1") run = 5537;
  if (kin == "x60_2") run = 6198;
  if (kin == "x60_3") run = 6905;
  if (kin == "x60_4") run = 4281;

  //TFile *f = new TFile(Form("worksim/dataYield/%s_Dummy/LD2scal/%i.root", kin.c_str(), run));
  TFile *f = new TFile(Form("worksim/%s_Dummy_LD2scal_1_dataYield.root", kin.c_str()));
  
  TH1F *h = (TH1F*)f->Get("hzd");
  h->Scale(1/(h->Integral()));
  h->Draw("Same Hist");

  TF1 *fit1 = new TF1("fit1","gaus(0)+[3]",2,8);
  fit1->SetParameter(0, 0.03);
  fit1->SetParameter(1, 5);
  fit1->SetParameter(2, 0.5);
  fit1->SetParameter(3, 0.);
  h->Fit("fit1","RQ");
  gStyle->SetOptFit(0);

  Double_t amp1, mean1, stddev1, bkg1;
  amp1 = fit1->GetParameter(0);
  mean1 = fit1->GetParameter(1);
  stddev1 = fit1->GetParameter(2);
  bkg1 = fit1->GetParameter(3);
  
  fit1->SetParameter(0, amp1);
  fit1->SetParameter(1, mean1);
  fit1->SetParameter(2, stddev1);
  fit1->SetParameter(3, bkg1);
  h->Fit("fit1","R");
  fit1->Draw("same");

  //Cauchy distribution fit
  /*TF1 *fit1 = new TF1("fit1","[0]*TMath::CauchyDist(x,[1],[2])",2,8);
  fit1->SetParameters(0.03,5,0.5);
  h->Fit("fit1","RQ");

  Double_t amp1, mean1, stddev1;
  amp1 = fit1->GetParameter(0);
  mean1 = fit1->GetParameter(1);
  stddev1 = fit1->GetParameter(2);

  fit1->SetParameters(amp1,mean1,stddev1);
  h->Fit("fit1","R");
  fit1->Draw("same");*/
  
  TF1 *fit2 = new TF1("fit2","gaus(0)+[3]",-8,-2);
  fit2->SetParameter(0, 0.03);
  fit2->SetParameter(1, -5);
  fit2->SetParameter(2, 0.5);
  fit2->SetParameter(3, 0.);
  h->Fit("fit2","RQ");

  Double_t amp2, mean2, stddev2, bkg2;
  amp2 = fit2->GetParameter(0);
  mean2 = fit2->GetParameter(1);
  stddev2 = fit2->GetParameter(2);
  bkg2 = fit2->GetParameter(3);

  fit2->SetParameter(0, amp2);
  fit2->SetParameter(1, mean2);
  fit2->SetParameter(2, stddev2);
  fit2->SetParameter(3, bkg2);
  h->Fit("fit2","R");
  fit2->Draw("same");

  //Cauchy distribution fit
  /*TF1 *fit2 = new TF1("fit2","[0]*TMath::CauchyDist(x,[1],[2])",-8,-2);
  fit2->SetParameters(0.03,-5,0.5);
  h->Fit("fit2","RQ");

  Double_t amp2, mean2, stddev2;
  amp2 = fit2->GetParameter(0);
  mean2 = fit2->GetParameter(1);
  stddev2 = fit2->GetParameter(2);

  fit2->SetParameters(amp2,mean2,stddev2);
  h->Fit("fit2","R");
  fit2->Draw("same");*/

  return;
}

void plotDummy() {
  //TFile *f1 = new TFile("dummyOffset1.txt");
  //TFile *f2 = new TFile("dummyOffset2.txt");
  
  TGraphErrors *g1e = new TGraphErrors();
  TGraphErrors *g1mom = new TGraphErrors();
  TGraphErrors *g1ang = new TGraphErrors();
  TGraphErrors *g1q2 = new TGraphErrors();
  TGraphErrors *g1xb = new TGraphErrors();

  ifstream file;
  string word;
  file.open("dummyOffset1.txt");

  Int_t npoint = 0;
  Double_t ebeam, mom, ang, Q2, xb, mean, err;

  
  while (file.is_open()==1) {
    //if (word == "#kin")
    //file >> word >> word >> word >> word >> word >> word >> word >> word;
    file >> word >> ebeam >> mom >> ang >> Q2 >> xb >> mean >> err;
    if(mom > 5.8) continue;
    g1ang->SetPoint(npoint, ang, mean);
    g1ang->SetPointError(npoint, 0, err);
    g1mom->SetPoint(npoint, mom, mean);
    g1mom->SetPointError(npoint, 0, err);
    g1e->SetPoint(npoint, ebeam, mean);
    g1e->SetPointError(npoint, 0, err);
    npoint++;
    if (file.eof()) break;
  }

  file.close();
  
  TGraphErrors *g2e = new TGraphErrors();
  TGraphErrors *g2mom = new TGraphErrors();
  TGraphErrors *g2ang = new TGraphErrors();
  TGraphErrors *g2q2 = new TGraphErrors();
  TGraphErrors *g2xb = new TGraphErrors();

  file.open("dummyOffset2.txt");

  npoint = 0;
  
  while (file.is_open()==1) {
    file >> word >> ebeam >> mom >> ang >> Q2 >> xb >> mean >> err;
    //if (word != "#*")
    //asdf;
    if(mom > 5.8) continue;
    g2ang->SetPoint(npoint, ang, mean);
    g2ang->SetPointError(npoint, 0, err);
    g2mom->SetPoint(npoint, mom, mean);
    g2mom->SetPointError(npoint, 0, err);
    g2e->SetPoint(npoint, ebeam, mean);
    g2e->SetPointError(npoint, 0, err);
    npoint++;
    if (file.eof()) break;
  }

  file.close();
  
  TCanvas *c1ang = new TCanvas();
  g1ang->Draw("AP");
  g1ang->SetMarkerStyle(8);
  g1ang->SetTitle("Dummy Position vs. HMS Angle");
  g1ang->GetXaxis()->SetTitle("HMS angle [deg]");
  g1ang->GetYaxis()->SetTitle("Dummy position [cm]");
  TF1 *f1ang = new TF1("f1ang","pol1");
  f1ang->SetParameters(5,0);
  g1ang->Fit("f1ang");
  gStyle->SetOptFit(1);

  TCanvas *c1mom = new TCanvas();
  g1mom->Draw("AP");
  g1mom->SetMarkerStyle(8);
  g1mom->SetTitle("Dummy Position vs. HMS momentum");
  g1mom->GetXaxis()->SetTitle("HMS momentum [GeV]");
  g1mom->GetYaxis()->SetTitle("Dummy position [cm]");
  TF1 *f1mom = new TF1("f1mom","pol1");
  f1mom->SetParameters(5,0);
  g1mom->Fit("f1mom");

  TCanvas *c1e = new TCanvas();
  g1e->Draw("AP");
  g1e->SetMarkerStyle(8);
  g1e->SetTitle("Dummy Position vs. Beam Energy");
  g1e->GetXaxis()->SetTitle("Beam energy [GeV]");
  g1e->GetYaxis()->SetTitle("Dummy Position");

  
  TCanvas *c2ang = new TCanvas();
  g2ang->Draw("AP");
  g2ang->SetMarkerStyle(8);
  g2ang->SetTitle("Dummy Position vs. HMS Angle");
  g2ang->GetXaxis()->SetTitle("HMS angle [deg]");
  g2ang->GetYaxis()->SetTitle("Dummy position [cm]");
  TF1 *f2ang = new TF1("f2ang","pol1");
  f2ang->SetParameters(-5,0);
  g2ang->Fit("f2ang");

  TCanvas *c2mom = new TCanvas();
  g2mom->Draw("AP");
  g2mom->SetMarkerStyle(8);
  g2mom->SetTitle("Dummy Position vs. HMS momentum");
  g2mom->GetXaxis()->SetTitle("HMS momuntum [GeV]");
  g2mom->GetYaxis()->SetTitle("Dummy position [cm]");
  TF1 *f2mom = new TF1("f2mom","pol1");
  f2mom->SetParameters(-5,0);
  g2mom->Fit("f2mom");

  TCanvas *c2e = new TCanvas();
  g2e->Draw("AP");
  g2e->SetMarkerStyle(8);
  g2e->SetTitle("Dummy Position vs. Beam Energy");
  g2e->GetXaxis()->SetTitle("Beam energy [GeV]");
  g2e->GetYaxis()->SetTitle("Dummy Position");



  TGraphErrors *gDiffAng = new TGraphErrors();
  TGraphErrors *gDiffMom = new TGraphErrors();

  Double_t diffMean, diffErr;
  
  for(Int_t i=0;i<npoint;i++) {
    diffMean = g1ang->GetPointY(i) - g2ang->GetPointY(i);
    diffErr = sqrt(pow(g1ang->GetErrorY(i),2)+pow(g2ang->GetErrorY(i),2));
    gDiffAng->SetPoint(i, g1ang->GetPointX(i), diffMean);
    gDiffAng->SetPointError(i, 0, diffErr);
    gDiffMom->SetPoint(i, g1mom->GetPointX(i), diffMean);
    gDiffMom->SetPointError(i, 0, diffErr);
  }

  TCanvas *cDiffAng = new TCanvas();
  gDiffAng->Draw("AP");
  gDiffAng->SetMarkerStyle(8);
  gDiffAng->SetTitle("Reconstructed Target Length vs. HMS Angle");
  gDiffAng->GetXaxis()->SetTitle("HMS angle [deg]");
  gDiffAng->GetYaxis()->SetTitle("Reconstructed target length [cm]");
  TF1 *fDiffAng = new TF1("fDiffAng","pol1");
  fDiffAng->SetParameters(10,0);
  gDiffAng->Fit("fDiffAng");

  TCanvas *cDiffMom = new TCanvas();
  gDiffMom->Draw("AP");
  gDiffMom->SetMarkerStyle(8);
  gDiffMom->SetTitle("Reconstructed Target Length vs. HMS Momentum");
  gDiffMom->GetXaxis()->SetTitle("HMS momentum [GeV]");
  gDiffMom->GetYaxis()->SetTitle("Reconstructed target length [cm]");
  TF1 *fDiffMom = new TF1("fDiffMom","pol1");
  fDiffMom->SetParameters(10,0);
  gDiffMom->Fit("fDiffMom");

  
  return;
}

