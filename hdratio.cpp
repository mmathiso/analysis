#include "getHMSAngle.cpp"

void hdratio(string kin = "x60_2", Int_t hList = 1, Int_t dList = 1, bool useLoop3 = 0) 
{
  TFile *fh;
  //if(kin == "x25_3") fh = new TFile(Form("%s_LH2_40psi_ratios.root", kin.c_str()));
  //else if(kin == "x36_4") fh = new TFile(Form("%s_LH2_Loop3_HighPressure_ratios.root", kin.c_str()));
  //else if(kin == "x50_0") fh = new TFile(Form("%s_LH2_40Hz_ratios.root", kin.c_str()));
  /*else*/
  if(useLoop3) fh = new TFile(Form("%s_loop3_%i_ratios.root", kin.c_str(), hList));
  else fh = new TFile(Form("%s_LH2_%i_ratios.root", kin.c_str(), hList));
  if(!fh->IsOpen())return;

  //histograms
  //h(1)(2)(3)
  //(1) -> target: h -> hydrogen; d -> deuterium; r -> ratio h/d
  //(2) -> dummy subtracted?: d -> no (data); s -> yes (subtracted)
  //(3) -> what the histogram is a plot of. So far only z -> react z
  //e.g. hhdz -> react z histogram for hydrogen (unsubtracted) data
  //     hrsz -> react z histogram for h/d with dummy subtraction

  TH1F *hhdz = (TH1F*)fh->Get("hdz");
  TH1F *hhsz = (TH1F*)fh->Get("hsz");

  TFile *fd;
  //if(kin == "x50_0") fd = new TFile(Form("%s_LD2_54Hz_ratios.root", kin.c_str()));
  /*else*/ fd = new TFile(Form("%s_LD2_%i_ratios.root", kin.c_str(), dList));
  if(!fd->IsOpen())return;

  TH1F *hddz = (TH1F*)fd->Get("hdz");
  TH1F *hdsz = (TH1F*)fd->Get("hsz");

  TH1F *hrdz = (TH1F*)hhdz->Clone();
  hrdz->SetName("hrdz");
  hrdz->Divide(hddz);
  
  TH1F *hrsz = (TH1F*)hhsz->Clone();
  hrsz->SetName("hrsz");
  hrsz->Divide(hdsz);

  TCanvas *c = new TCanvas();

  Double_t HMSthetaRad = Double_t(getHMSAngle(kin))*TMath::Pi()/180.;
  Double_t histmin = -6;//*sin(HMSthetaRad); //for ytar
  Double_t histmax = 6;//*sin(HMSthetaRad);
  Double_t fitmin = -2;//*sin(HMSthetaRad);
  Double_t fitmax = 2;//*sin(HMSthetaRad);

  hrsz->SetTitle(Form("Ratio LH2/LD2: %s, Lists %i,%i", kin.c_str(), hList, dList));
  if(useLoop3)hrsz->SetTitle(Form("Ratio LH2(Loop3)/LD2: %s, Lists %i,%i", kin.c_str(), hList, dList));
  hrsz->Draw("hist");
  hrsz->Rebin(3);
  hrsz->Scale(1./3.);
  hrsz->GetXaxis()->SetRangeUser(histmin, histmax);
  hrsz->GetYaxis()->SetRangeUser(0, 1);
  hrsz->SetLineColor(kBlue);
  hrsz->GetXaxis()->SetTitle("Z_{react} (cm)");
  hrsz->GetYaxis()->SetTitle("h/d");

  hrdz->Draw("hist same");
  hrdz->Rebin(3);
  hrdz->Scale(1./3.);
  hrdz->SetLineColor(kBlack);

  Double_t xb;
  if(kin == "x25_1") xb = 0.24;
  if(kin == "x25_2") xb = 0.24;
  if(kin == "x25_3") xb = 0.26;
  if(kin == "x25_4") xb = 0.25;

  if(kin == "x36_1") xb = 0.36;
  if(kin == "x36_2") xb = 0.36;
  if(kin == "x36_3") xb = 0.36;
  if(kin == "x36_4") xb = 0.36;
  if(kin == "x36_5") xb = 0.36;
  if(kin == "x36_6") xb = 0.36;

  if(kin == "x50_0") xb = 0.48;
  if(kin == "x50_1") xb = 0.48;
  if(kin == "x50_2") xb = 0.48;
  if(kin == "x50_3") xb = 0.48;

  if(kin == "x60_1") xb = 0.58;
  if(kin == "x60_2") xb = 0.58;
  if(kin == "x60_3") xb = 0.58;
  if(kin == "x60_4") xb = 0.58;

  Double_t Q2;
  if(kin == "x25_1") Q2 = 2.10;
  if(kin == "x25_2") Q2 = 2.40;
  if(kin == "x25_3") Q2 = 2.40;
  if(kin == "x25_4") Q2 = 3.00;

  if(kin == "x36_1") Q2 = 3.00;
  if(kin == "x36_2") Q2 = 3.00;
  if(kin == "x36_3") Q2 = 3.00;
  if(kin == "x36_4") Q2 = 4.00;
  if(kin == "x36_5") Q2 = 4.00;
  if(kin == "x36_6") Q2 = 5.50;

  if(kin == "x50_0") Q2 = 3.40;
  if(kin == "x50_1") Q2 = 3.40;
  if(kin == "x50_2") Q2 = 3.40;
  if(kin == "x50_3") Q2 = 4.80;

  if(kin == "x60_1") Q2 = 5.10;
  if(kin == "x60_2") Q2 = 5.10;
  if(kin == "x60_3") Q2 = 5.10;
  if(kin == "x60_4") Q2 = 6.00;
  

  Double_t xb2 = xb*xb;
  Double_t xb3 = xb2*xb;
  Double_t A = 0.979 -1.692*xb +2.797*xb2 -4.313*xb3 +3.075*xb3*xb;
  Double_t B = -.171*xb2 + .244*xb3; //replaced 10/22/97 by correct valu$
  Double_t NtoPratio = A *(1+xb2/Q2)*pow((Q2/20.),B); //Fit from P.Bosted NMC fitting. 
  //Gives neutron yield relative to proton yield
  //https://logbooks.jlab.org/entry/4298838

  Double_t expratio =  2/(1+NtoPratio) * (0.0723/0.167); 
  //yield(2 protons)/yield(1 proton + 1 neutron) * (density h/density d)
    //2/(2-0.8*xb)*(0.072/0.16); //approximate fit

  TLine *lexpratio = new TLine(hrsz->GetXaxis()->GetBinLowEdge(hrsz->GetXaxis()->GetFirst()), expratio, hrsz->GetXaxis()->GetBinUpEdge(hrsz->GetXaxis()->GetLast()), expratio);
  lexpratio->Draw("same");
  lexpratio->SetLineColor(kRed);

  TF1 *fit = new TF1("fit","pol0",fitmin,fitmax);
  hrsz->Fit("fit","R");
  Double_t dataratio = fit->GetParameter(0);
  Double_t diffratio = dataratio/expratio;
  gStyle->SetOptStat(0);
  //gStyle->SetOptFit(1);

  TLine *ldataratio = new TLine(fitmin, dataratio, fitmax, dataratio);
  ldataratio->Draw("same");
  ldataratio->SetLineColor(kRed);
  ldataratio->SetLineStyle(2);
  
  TLegend *leg = new TLegend(0.65, 0.7, 0.95, 0.9);
  leg->AddEntry(hrdz,"Data LH2/LD2","l");
  leg->AddEntry(hrsz,"Data-Dummy LH2/LD2","l");
  leg->AddEntry(lexpratio,Form("Expected ratio: %.3f",expratio),"l");
  leg->AddEntry(ldataratio,Form("Avg data ratio: %.3f",dataratio),"l");
  leg->AddEntry((TObject*)0,Form("%.1f%s of expected ratio",100*dataratio/expratio,"%"),"");
  leg->Draw("same");
  
  cout << diffratio << endl;

  return;
}

void hdratiosvTime() {

  TGraphErrors *g = new TGraphErrors();

  fstream file;
  file.open("hdratios_summary.txt", ios::in);

  Int_t npoint = 0;

  while(1){
    Double_t time, yield;
    string word;
    file >> word >> word >> word >> word >> word >> word >> word >> word >> word >> time >> yield;
    g->SetPoint(npoint,time,yield);
    npoint++;
    if(file.eof()) break;
  }

  file.close();

  TCanvas *c = new TCanvas();
  g->Draw("AP");
  g->SetTitle("Hydrogen/Deuterium DIS Yield Ratio Compared to Expected Ratio Over Time");
  g->SetMarkerStyle(8);
  g->GetXaxis()->SetRangeUser(0, 240);
  g->GetYaxis()->SetRangeUser(0, 1.1);
  g->GetXaxis()->SetTitle("Time (Days)");
  g->GetYaxis()->SetTitle("h/d Yield Ratio/Expected Ratio");

  TLine *l1 = new TLine(74, 0, 74, 1.1);
  l1->SetLineColor(kBlack);
  l1->SetLineWidth(2);
  l1->Draw();

  TLine *l2 = new TLine(108, 0, 108, 1.1);
  l2->SetLineColor(kBlack);
  l2->SetLineWidth(2);
  l2->Draw();

  TLine *l3 = new TLine(211, 0, 211, 0.925);
  l3->SetLineColor(kRed);
  l3->SetLineWidth(2);
  l3->Draw();

  TLatex *sad = new TLatex();
  sad->SetNDC();
  sad->SetTextSize(0.05);
  sad->DrawLatex(0.35, 0.7, "SAD");

  g->Fit("pol1", "", "", 0, 210);
  gStyle->SetOptFit(1);

  return;
}
