#define TOffset_cxx
#include "TOffset.h"
#include <TH2.h>
#include <TStyle.h>
#include <TCanvas.h>
#include <cstdlib>
#include <TMath.h>
#include <iostream>
#include <iomanip>

void TOffset::Loop()
{
//   In a ROOT session, you can do:
//      root> .L TOffset.C
//      root> TOffset t
//      root> t.GetEntry(12); // Fill t data members with entry number 12
//      root> t.Show();       // Show values of entry 12
//      root> t.Show(16);     // Read and show values of entry 16
//      root> t.Loop();       // Loop on all entries
//

//     This is the loop skeleton where:
//    jentry is the global entry number in the chain
//    ientry is the entry number in the current Tree
//  Note that the argument to GetEntry must be:
//    jentry for TChain::GetEntry
//    ientry for TTree::GetEntry and TBranch::GetEntry
//
//       To read only selected branches, Insert statements like:
// METHOD1:
//    fChain->SetBranchStatus("*",0);  // disable all branches
//    fChain->SetBranchStatus("branchname",1);  // activate branchname
// METHOD2: replace line
//    fChain->GetEntry(jentry);       //read all branches
//by  b_branchname->GetEntry(ientry); //read only this branch
   if (fChain == 0) return;

   /*TChain *ch1 = new TChain("T");
   ch1->Add("$ROOTfiles/nps_318.root");
   ch1->Add("$ROOTfiles/nps_352.root");*/

   Long64_t nentries = fChain->GetEntriesFast();
   //nentries = 1000;
   const Int_t nPMT = 1080;
   const Int_t ncolumn = 30;
   const Int_t nrow = 36;
   const Int_t ncrate = 5;
   const Int_t ndisplay = 16; //number of histograms to display on one page
   Int_t edisplay = 0;
   const Int_t ncanvas = nPMT/ndisplay + 1;
   Int_t ecanvas = 0;
   Int_t ngraph = ncolumn * 3;
   TCanvas *c[ncanvas];
   TLatex *label[nPMT];
   TLatex *meanlabel[nPMT];
   TH1F *h[nPMT];
   TLine *meanline[nPMT];
   Double_t mean[nPMT];
   Double_t stddev[nPMT];
   Int_t maxbin[nPMT];
   Int_t maxval[nPMT];
   TCanvas *cgraph[ncolumn];
   TCanvas *ccrate[ncrate];
   TGraph *g[ngraph];
   TGraph *gcrate[ncrate];
   TLine *uavgline[ncolumn];
   TLine *avglinecrate[ncrate];
   TLine *maxavglinecrate[ncrate];
   TLine *minavglinecrate[ncrate];
   TLatex *uavglabel[ncolumn];
   TLatex *avglabelcrate[ncrate];
   TLatex *maxavglabelcrate[ncrate];
   TLatex *minavglabelcrate[ncrate];
   TLatex *columnlabel[ncolumn];
   Double_t offset[nPMT];
   Int_t vmeoffset[nPMT];
   

   for (Int_t i = 0; i < nPMT; i++) {
     h[i] = new TH1F(Form("PMT_%i", i), "", 440, 0, 440);
     //cout<<Form("PMT_%i", i);
   }

   for (Long64_t jentry = 0; jentry < nentries; jentry++) {
     if ((jentry%1000)==0) cout << jentry << " out of " << nentries << " entries processed."<< endl;
     GetEntry(jentry);
     Int_t read[1080] = {0};
     for (Int_t j = 0; j < Ndata_NPS_cal_fly_adcCounter; j++) {
       /* if (NPS_cal_fly_adcCounter[j] == 720)
	 NPS_cal_fly_adcCounter[j] = 1080; //PMT 720 is an fADC scintillator. This assigns it to a new block
       if (NPS_cal_fly_adcCounter[j] == 722)
	 NPS_cal_fly_adcCounter[j] = 1081; //Same for PMT 722
       if (NPS_cal_fly_adcCounter[j] >= 720+16)
       NPS_cal_fly_adcCounter[j] -= 16; //fADC slot has 16 channels, so the two scintillators take up channels 720-735. Channels 736+ need to be remapped to 720+*/
       Int_t n = Int_t(NPS_cal_fly_adcCounter[j]);
       if(n < nPMT) read[n] += 1;
       if(n > nPMT-1)
	 {
	   /* cout << "n larger than nPMT";
	   cout << "entry number: " << jentry << endl;
	   cout << "event number: " << j << endl;
	   cout << "n: " << n << endl;*/
	   //exit(EXIT_FAILURE);
	 }
       //else if (NPS_cal_fly_adcSampPulseAmp[j] < 10) continue;
       else {
	 if(read[n] == 1) 
	 h[n]->Fill(NPS_cal_fly_adcSampPulseTime[j]);

	 if(kFALSE) {
	   cout << "entry number: " << jentry << endl;
	   cout << "event number: " << j << endl;
	   cout << "adcCounter: " << NPS_cal_fly_adcCounter[j] << endl;
	   cout << "n: " << n << endl;
	   cout << "adcSampPulseTime: " << NPS_cal_fly_adcSampPulseTime[j] << endl;
	   cout << "-------------" << endl;
	 }
	 }
       if (j > 100) {
	 jentry++;
	 break;
       }
     }
   }

   //Long64_t nbytes = 0, nb = 0;
   
     // Long64_t ientry = LoadTree(jentry);
     // if (ientry < 0) break;
     // nb = fChain->GetEntry(jentry);   nbytes += nb;
      // if (Cut(ientry) < 0) continue;

   gStyle->SetOptStat(0);

   c[ecanvas] = new TCanvas();
   c[ecanvas]->Divide(sqrt(ndisplay+1), sqrt(ndisplay+1), 0.01, 0.01);

   for (Int_t i = 0; i < ngraph; i++) {
     g[i] = new TGraph();
   }
   
   for (Int_t i = 0; i < ncrate; i++) {
     gcrate[i] = new TGraph();
   }

   Int_t npoint[ncolumn] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
   Int_t cratenpoint[ncrate] = {0, 0, 0, 0, 0};

   Bool_t AnalysisCuts = kTRUE;
   if (AnalysisCuts) cout << "Implementing cuts, then taking mean." << endl;
   else cout << "Taking mean directly." << endl;

   for (Int_t i = 0; i < nPMT; i++) {
     //cout << "PMT = " << i << endl;
     //cout << "Number of entries = " << h[i]->GetEntries() << endl;
     maxval[i] = h[i]->GetMaximum();
     if (maxval[i] < 10) {
       mean[i] = 0;
       continue;
     }
     //if (h[i]->GetEntries() == 0) continue;

     //true -> Only look at mean value +- 3 stddev, then take the mean again. Meant to remove outliers.
     //false -> Directly take the mean.
     if (AnalysisCuts) {
       //maxbin[i] = h[i]->GetMaximumBin();
       mean[i] = h[i]->GetMean();
       stddev[i] = h[i]->GetStdDev();
       h[i]->SetAxisRange(mean[i] - 3*stddev[i], mean[i] + 3*stddev[i]);
       mean[i] = h[i]->GetMean();
       stddev[i] = h[i]->GetStdDev();

       //cout << maxbin[i] << endl;
       //cout << stddev[i] << endl;
       //cout << mean[i] << endl;
     }

     else {
       mean[i] = h[i]->GetMean();
       stddev[i] = h[i]->GetStdDev();

       //cout << mean[i] << endl;
       //cout << stddev[i] << endl;
     }

     if (edisplay == ndisplay) {
       ecanvas++;
       c[ecanvas] = new TCanvas();
       c[ecanvas]->Divide(sqrt(ndisplay+1), sqrt(ndisplay+1), 0.01, 0.01);
       edisplay = 0;
     }
     
     c[ecanvas]->cd(edisplay+1);
     h[i]->Draw();
     h[i]->SetXTitle("AdcSampPulseTime (ns)");
     label[i] = new TLatex();
     label[i]->SetNDC();
     label[i]->SetTextSize(0.07);
     label[i]->DrawLatex(0.6, 0.8, h[i]->GetName());
     meanlabel[i] = new TLatex();
     meanlabel[i]->SetNDC();
     meanlabel[i]->SetTextSize(0.06);
     meanlabel[i]->SetTextColor(kBlue);
     meanlabel[i]->DrawLatex(0.6, 0.7, Form("Mean: %.2f", mean[i]));
     //maxval[i] = h[i]->GetMaximum();
     meanline[i] = new TLine(mean[i], 0, mean[i], maxval[i]);
     meanline[i]->SetLineColor(kBlue);
     meanline[i]->Draw();
     edisplay++;


     //For graphing offsets by column
     /* Int_t row = i/30;
     Int_t col = i%30;
     
     g[col*3]->SetPoint(npoint[col], i, mean[i]);
     g[col*3+1]->SetPoint(npoint[col], i, stddev[i]);
     g[col*3+2]->SetPoint(npoint[col], i, h[i]->GetEntries());
     npoint[col]++;*/

     //For graphing offsets by crate
     Int_t crate = i/240;
     gcrate[crate]->SetPoint(cratenpoint[crate], i, mean[i]);
     cratenpoint[crate]++;

     }

   //For graphing offsets by crate
   for (Int_t crate = 0; crate < ncrate; crate++) {
     if (gcrate[crate]->GetN() == 0) continue;

     ccrate[crate] = new TCanvas();
     gcrate[crate]->Draw("AP");
     gcrate[crate]->SetMarkerStyle(kFullCircle);
     gcrate[crate]->SetMarkerSize(1);
     gcrate[crate]->SetTitle(Form("AdcSampPulseTime vs PMT: Crate %i;PMT Number;Mean Pulse Time (ns)", crate+1));
     gcrate[crate]->GetYaxis()->SetRangeUser(gcrate[crate]->GetMean(2) - 10, gcrate[crate]->GetMean(2) + 10);
     
     if (crate < ncrate - 1) {
       avglinecrate[crate] = new TLine (crate*240, gcrate[crate]->GetMean(2), (crate+1)*240, gcrate[crate]->GetMean(2));
       avglinecrate[crate]->SetLineColor(kBlue);
       avglinecrate[crate]->Draw();

       maxavglinecrate[crate] = new TLine (crate*240, gcrate[crate]->GetMean(2) + 4, (crate+1)*240, gcrate[crate]->GetMean(2) + 4);
       maxavglinecrate[crate]->SetLineColor(kRed);
       maxavglinecrate[crate]->Draw();

       minavglinecrate[crate] = new TLine (crate*240, gcrate[crate]->GetMean(2) - 4, (crate+1)*240, gcrate[crate]->GetMean(2) - 4);
       minavglinecrate[crate]->SetLineColor(kRed);
       minavglinecrate[crate]->Draw();
     }

     else {
       avglinecrate[crate] = new TLine (crate*240, gcrate[crate]->GetMean(2), crate*240 + 120, gcrate[crate]->GetMean(2));
       avglinecrate[crate]->SetLineColor(kBlue);
       avglinecrate[crate]->Draw();

       maxavglinecrate[crate] = new TLine (crate*240, gcrate[crate]->GetMean(2) + 4, crate*240 + 120, gcrate[crate]->GetMean(2) + 4);
       maxavglinecrate[crate]->SetLineColor(kRed);
       maxavglinecrate[crate]->Draw();

       minavglinecrate[crate] = new TLine (crate*240, gcrate[crate]->GetMean(2) - 4, crate*240 + 120, gcrate[crate]->GetMean(2) - 4);
       minavglinecrate[crate]->SetLineColor(kRed);
       minavglinecrate[crate]->Draw();
     }

     avglabelcrate[crate] = new TLatex();
     avglabelcrate[crate]->SetNDC();
     avglabelcrate[crate]->SetTextSize(0.03);
     avglabelcrate[crate]->SetTextColor(kBlue);
     avglabelcrate[crate]->DrawLatex(0.6, 0.4, Form("Avg pulse time: %.2fns", gcrate[crate]->GetMean(2)));

     maxavglabelcrate[crate] = new TLatex();
     maxavglabelcrate[crate]->SetNDC();
     maxavglabelcrate[crate]->SetTextSize(0.03);
     maxavglabelcrate[crate]->SetTextColor(kRed);
     maxavglabelcrate[crate]->DrawLatex(0.6, 0.7, "Avg pulse time + 4ns");

     minavglabelcrate[crate] = new TLatex();
     minavglabelcrate[crate]->SetNDC();
     minavglabelcrate[crate]->SetTextSize(0.03);
     minavglabelcrate[crate]->SetTextColor(kRed);
     minavglabelcrate[crate]->DrawLatex(0.6, 0.3, "Avg pulse time - 4ns");
     
     cout << "Unweighted average pulse time = " << gcrate[crate]->GetMean(2) << endl;
			     
   }

   //For graphing offsets by column
   /*for (Int_t col = 0; col < ncolumn; col++) {
     if (g[col*3]->GetN() == 0) continue;
     if (col < 14) continue;

     cgraph[col] = new TCanvas();
     cgraph[col]->Divide(2, 2, 0.01, 0.01);

     cgraph[col]->cd(1);
     
     g[col*3]->Draw("AP");
     g[col*3]->SetMarkerStyle(kFullCircle);
     g[col*3]->SetMarkerSize(1);
     g[col*3]->GetMean(2);
     g[col*3]->SetTitle("AdcSampPulseTime vs PMT;PMT Number;Mean Pulse Time (ns)");

     uavgline[col] = new TLine (0, g[col*3]->GetMean(2), 1080, g[col*3]->GetMean(2));
     uavgline[col]->SetLineColor(kBlue);
     uavgline[col]->Draw();*/
   
     /*TLatex *unweighted[col] = new TLatex();
       unweighted[col]->SetNDC();
       unweighted[col]->SetTextSize(0.06);
       unweighted[col]->SetTextColor(kBlue);
       unweighted[col]->DrawLatex(0.6, 0.4, "Unweighted");*/
   
     /*uavglabel[col] = new TLatex();
     uavglabel[col]->SetNDC();
     uavglabel[col]->SetTextSize(0.03);
     uavglabel[col]->SetTextColor(kBlue);
     uavglabel[col]->DrawLatex(0.6, 0.4, Form("Avg pulse time: %.2fns", g[col*3]->GetMean(2)));
   
     cout << "Unweighted average pulse time = " << g[col*3]->GetMean(2) << endl;*/
   
     /*Int_t totentries[col] = 0;
       Double_t sum[col] = 0;

       for (Int_t j=0; j < npoint; j++) {
       Int_t i[col] = g[col*3]->GetPointX(j);
       totentries[col] += h[i]->GetEntries();
       sum[col] += (mean[i]*h[i]->GetEntries());
       }

       //cout << totentries[col] << endl;
       //cout << sum[col] << endl;

       Double_t wavg[col] = (sum/totentries);

       TLine *wavgline[col] = new TLine (0, wavg, 1080, wavg);
       wavgline[col]->SetLineColor(kRed);
       wavgline[col]->Draw();

       TLatex *weighted[col] = new TLatex();
       weighted[col]->SetNDC();
       weighted[col]->SetTextSize(0.06);
       weighted[col]->SetTextColor(kRed);
       weighted[col]->DrawLatex(0.6, 0.3, "Weighted");
       cout << "Weighted average pulse time = " << wavg[col] << endl;*/

     /*cgraph[col]->cd(2);
   
     g[col*3+1]->Draw("AP");
     g[col*3+1]->SetMarkerStyle(kFullCircle);
     g[col*3+1]->SetMarkerSize(1);
     g[col*3+1]->SetTitle("Std Dev of AdcSampPulseTime vs PMT;PMT Number;Std Dev of Pulse Time (ns)");

     cgraph[col]->cd(3);

     g[col*3+2]->Draw("AP");
     g[col*3+2]->SetMarkerStyle(kFullCircle);
     g[col*3+2]->SetMarkerSize(1);
     g[col*3+2]->SetTitle("Number of Events vs PMT;PMT Number;Events");

     cgraph[col]->cd(4);

     columnlabel[col] = new TLatex();
     columnlabel[col]->SetNDC();
     columnlabel[col]->SetTextSize(0.1);
     columnlabel[col]->DrawLatex(0.25, 0.5, Form("Column %i", col));
     
     }*/

   /*Int_t N = g1->GetN();
   for (Int_t n=0; n<N; n++){
     cout << g1->GetPointX(n) << "," << g1->GetPointY(n) << endl;
   }
   cout << N << endl; */



   //Generate a PDF of all the plots:
   //Ideally make the filename a Form command w/ the run name
   //This works for now because I know I'll have graphs for only columns 25-29.
   //Need to fix for if you don't know which columns will be filled.
   /*c[0]->Print("Pulse_Time_nps_722.pdf(");
   for (Int_t i = 1; i <= ecanvas; i++)
   c[i]->Print("Pulse_Time_nps_722.pdf");*/
   //Printing column graphs
   /*for (Int_t col = 14; col < ncolumn-1; col++)
     cgraph[col]->Print("Pulse_Time_nps_615.pdf");
     cgraph[ncolumn-1]->Print("Pulse_Time_nps_615.pdf)");*/
   //Printing crate graphs
   /*for (Int_t i = 0; i < 4; i++)
     ccrate[i]->Print("Pulse_Time_nps_722.pdf");
     ccrate[4]->Print("Pulse_Time_nps_722.pdf)");*/


   //Outputs offset values for each PMT
   cout << "Offsets to set pulse time to 0:" << endl;
   for (Int_t i = 0; i < nPMT; i++) {
     if (mean[i] == 0) offset[i] = 0;
     else offset[i] =  -1*mean[i];
     cout << setprecision(5);
     cout << offset[i] << ", ";
     if (i % 36 == 35) cout << endl;
   }

   //Output offsets relative to avg crate pulse time
   cout << "------------------------------" << endl;
   cout << "Offsets relative to avg crate pulse time:" << endl;
   for (Int_t i = 0; i < nPMT; i++) {
     if (mean[i] == 0) offset[i] = 0;
     else offset[i] = gcrate[i/240]->GetMean(2) - mean[i];

     if (i % 240 == 0) cout << "------------------------------" << endl << "Crate: " << i/240 + 1 << endl;
     cout << setprecision(3);
     cout << offset[i] << ", ";
     if (i % 36 == 35) cout << endl;
   }
   
   //Output offsets relative to avg crate pulse time in vme config file format
   cout << "------------------------------" << endl;
   cout << "VME Config file offsets:" << endl;
   for (Int_t i = 0; i < nPMT; i++) {
     if (mean[i] == 0) offset [i] = 0;
     else offset[i] = gcrate[i/240]->GetMean(2) - mean[i];

     if (i % 240 == 0) cout << "------------------------------" << endl << "Crate: " << i/240 + 1 << endl;
     cout << setprecision(3);
     vmeoffset[i] = Int_t(offset[i]/4) * 4;
     cout << vmeoffset[i] << "  ";
     if (i % 16 == 15) cout << endl;
   }
     
   
}


void TOffset::Prod(Int_t run, Int_t prevrun,  TChain *chain, bool multirun = 0)
{

  const Int_t nBlock = 1080;
  const Int_t nRow = 36;
  const Int_t nColumn = 30;
  Int_t blockX;
  Int_t blockY;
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
  //Double_t previousOffset[nBlock];
  Double_t changeOffset[nBlock];
  TCanvas *cFitStatus;
  TH2F *hFitStatus;
  TCanvas *cFitTime;
  TH2F *hFitTime;
  TCanvas *cChange;
  TH2F *hChange;
  //TGraph *gChange;
  TCanvas *cOffset;
  TH2F *hOffset;
  //TGraph *gOffset;
  TCanvas *cMaxval;
  TH2F *hMaxval;
  //TGraph *gMaxval;
  TCanvas *cBackground;
  TH2F *hBackground;
  //TGraph *gBackground;
  TCanvas *cPeakvBackground;
  TGraph *gPeakvBackground;
  TCanvas *cSNRatio;
  TH2F *hSNRatio;
  TCanvas *cChi2;
  TH2F *hChi2;
  TCanvas *cStddev;
  TH2F *hStddev;
  //TGraph *gStddev;
  Bool_t skipEdges = kFALSE;

  if(multirun) Init(chain);
  else {
    TString filename = Form("/cache/hallc/c-nps/analysis/pass1/replays/skim/nps_hms_skim_%i_1_-1.root", run);
    TFile *f = new TFile(filename);
    TTree *tree;
    f->GetObject("T",tree);
    Init(tree);
  }
  if (fChain == 0) return;

  Long64_t nentries = fChain->GetEntriesFast();
  //nentries = 100000;

  ofstream outFile;
  ofstream outFile2;
  ofstream outFile3;
  ifstream prevFile;


  gStyle->SetOptStat("ne");
  gStyle->SetOptFit(100);

  for (Int_t i = 0; i < nBlock; i++) {
    h[i] = new TH1F(Form("Block_%i", i), "", 160, 110, 190);
  }
  
  if (skipEdges) cout << "Skipping edge blocks" << endl;

  for (Long64_t jentry = 0; jentry < nentries; jentry++) {
    if ((jentry%10000)==0) cout << jentry << " out of " << nentries << " entries processed."<< endl;
    GetEntry(jentry);

    for (Int_t i = 0; i < nBlock; i++) {
      if (skipEdges) {
	if (i < 60 || i > 1019 || (i % 30) < 6 || (i % 30) > 27) continue;
      }
      if (NPS_cal_fly_goodAdcTdcDiffTime[i] > 1000) continue;
      if (NPS_cal_fly_e[i] > 1000 || NPS_cal_fly_e[i] < 0.2) continue;
      h[i]->Fill(NPS_cal_fly_goodAdcTdcDiffTime[i]);
    }

  }
  
  for (Int_t i = 0; i < nBlock; i++) {
    if (h[i]->GetEntries() < 1) {
      cout << "No events in histogram for block " << i << ", cannot not be drawn." << endl;
      /*stddev[i] = 0;
      background[i] = 0;
      maxval[i] = 0;*/
      //fitstatus[i] = 1;
      //continue;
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
    //cout << pulseTime[i] << endl;
    maxval[i] = h[i]->GetMaximum();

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
    
    fit1[i] = new TF1("fit1", "gaus(0)+[3]+[4]*(exp(-0.5*(pow((x-[5])/[6],2)))+exp(-0.5*(pow((x-[5]-2)/[6],2)))+exp(-0.5*(pow((x-[5]-4)/[6],2)))+exp(-0.5*(pow((x-[5]-6)/[6],2)))+exp(-0.5*(pow((x-[5]-8)/[6],2)))+exp(-0.5*(pow((x-[5]+2)/[6],2)))+exp(-0.5*(pow((x-[5]+4)/[6],2)))+exp(-0.5*(pow((x-[5]+6)/[6],2)))+exp(-0.5*(pow((x-[5]+8)/[6],2))))", pulseTime[i] - 9.0, pulseTime[i] + 9.0);
    fit1[i]->SetParameters(maxval[i] - background[i], 150., 2., background[i], bkgamp[i], 150., bkgstddev[i]);
    /*fit1[i]->SetParameter(0, maxval[i] - 20); //maxval is == to param0 + param3
    fit1[i]->SetParameter(1, 150);
    fit1[i]->SetParameter(2, 2);
    fit1[i]->SetParameter(3, 20);
    fit1[i]->SetParameter(4, maxval[i]/5.);
    fit1[i]->SetParameter(5, 150);
    fit1[i]->SetParameter(6, 0.5);*/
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
    fit2[i] = new TF1("fit2", "gaus(0)+[3]+[4]*(exp(-0.5*(pow((x-[5])/[6],2)))+exp(-0.5*(pow((x-[5]-2)/[6],2)))+exp(-0.5*(pow((x-[5]-4)/[6],2)))+exp(-0.5*(pow((x-[5]-6)/[6],2)))+exp(-0.5*(pow((x-[5]-8)/[6],2)))+exp(-0.5*(pow((x-[5]+2)/[6],2)))+exp(-0.5*(pow((x-[5]+4)/[6],2)))+exp(-0.5*(pow((x-[5]+6)/[6],2)))+exp(-0.5*(pow((x-[5]+8)/[6],2))))", pulseTime[i] - 9.0, pulseTime[i] + 9.0);
    fit2[i]->SetParameters(maxval[i] - background[i], mean[i], stddev[i], background[i], bkgamp[i], fit1[i]->GetParameter(5), bkgstddev[i]);
    /*fit2[i]->SetParameter(0, maxval[i] - background[i]);
    fit2[i]->SetParameter(1, mean[i]);
    fit2[i]->SetParameter(2, stddev[i]);
    fit2[i]->SetParameter(3, background[i]);
    fit2[i]->SetParameter(4, fit1[i]->GetParameter(4));
    fit2[i]->SetParameter(5, fit1[i]->GetParameter(5));
    fit2[i]->SetParameter(6, fit1[i]->GetParameter(6));*/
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

    if (stddev[i] > 10.) fitstatus[i] = 1;
    if (background[i] > 10000. || background[i] < -100.) fitstatus[i] = 1;
    if (fit2[i]->GetParameter(0) < maxval[i]/5.) fitstatus[i] = 1;
    if (abs(mean[i]-150.) > 10.0) fitstatus[i] = 1;
    if (fit2[i]->GetParameter(4) > fit2[i]->GetParameter(0)) fitstatus[i] = 1;
    if (maxval[i] < 30.) fitstatus[i] = 1;
    //cout << mean[i] << endl;

    if (currentDisplay == 0) {
      c[currentCanvas] = new TCanvas(Form("c%i",currentCanvas),Form("c%i",currentCanvas),1200,800);
      //cout << "Created canvas " << currentCanvas << endl;
      c[currentCanvas]->DivideSquare(nDisplay);
      //cout << "Divided canvas " << currentCanvas << endl;
    }
    
    c[currentCanvas]->cd(currentDisplay+1);
    h[i]->Draw();
    h[i]->GetXaxis()->SetTitle("Pulse time [ns]");
    h[i]->GetYaxis()->SetTitle("Counts");
    gPad->SetLogy();
    if(fitstatus[i]==1) h[i]->SetLineColor(kRed);
    if(fitstatus[i]==2) h[i]->SetLineColor(kGreen+2);
    //cout << "Drew histogram for block " << i << " on canvas c" << currentCanvas  << ", display " << currentDisplay << endl;
    /*h[i]->SetXTitle("AdcSampPulseTime (ns)");
    label[i] = new TLatex();
    label[i]->SetNDC();
    label[i]->SetTextSize(0.07);
    label[i]->DrawLatex(0.6, 0.8, h[i]->GetName());
    meanlabel[i] = new TLatex();
    meanlabel[i]->SetNDC();
    meanlabel[i]->SetTextSize(0.06);
    meanlabel[i]->SetTextColor(kBlue);
    meanlabel[i]->DrawLatex(0.6, 0.7, Form("Mean: %.2f", mean[i]));
    maxval[i] = h[i]->GetMaximum();*/
    /*meanline[i] = new TLine(mean[i], 0, mean[i], maxval[i]);
    meanline[i]->SetLineColor(kRed);
    meanline[i]->Draw();*/
    currentDisplay++;

    if (currentDisplay == nDisplay) {
      currentCanvas++;
      currentDisplay = 0;
    }

  }

  Double_t peterOffset[nBlock] = {1.37, 0.00, 0.00, 0.00, 1.59,-0.25, 1.50, 0.72, 0.94,-0.29,
				     -0.27, 1.01, 0.94,-0.62, 0.48, 0.73, 0.30, 0.03,-0.40,-0.19,
				     -1.01, 0.79, 0.68, 0.20,-0.30,-0.87,-2.09,-0.29,-0.63, 1.62,
				     0.00, 0.00, 0.00, 0.99, 1.20,-0.12, 0.27,-0.37, 0.88, 0.30,
				     0.59,-0.94,-0.37,-0.18, 0.23, 0.28, 0.06,-0.11,-0.31, 0.47,
				     -0.26,-1.40,-0.64, 0.79, 0.60,-0.63,-0.28,-0.71,-1.70,-0.07,
				     0.00, 0.00, 0.00, 1.59, 0.43, 0.17, 0.41, 1.44,-0.04,-0.03,
				     0.50, 0.42, 0.73, 0.53,-0.47, 0.21, 0.13,-1.36, 0.53,-0.36,
				     0.65,-1.00,-0.50,-0.10,-0.74,-0.72,-0.15,-1.05,-0.94,-1.15,
				     0.00, 0.00, 0.00, 2.14,-0.15, 2.32, 0.61, 0.81, 0.26, 0.20,
				     0.03, 0.77, 1.04, 0.87,-1.04,-0.56,-0.18,-0.22,-0.63,-0.03,
				     -0.65, 0.34,-0.27,-0.18,-0.54,-0.15,-0.71,-1.24,-0.94,-0.33,
				     0.00, 0.00, 0.00,-1.66,-0.90, 0.20,-0.57, 0.70,-0.11,-0.47,
				     0.25,-0.45, 0.08, 0.76,-0.00, 0.00,-1.86,-0.54,-0.55,-1.72,
				     -1.06,-0.93,-0.79,-0.39,-0.96,-1.97,-0.21,-1.63,-2.02, 0.14,
				     0.00, 0.00, 0.00,-1.09, 0.00, 0.44, 0.28, 1.09, 0.08,-0.19,
				     0.59, 0.13, 0.88, 0.34,-0.38, 0.72,-0.29, 0.80,-0.15,-0.81,
				     -0.94,-0.57,-0.09,-0.91,-1.06,-1.33,-0.15,-1.10,-1.56, 0.27,
				     1.99, 0.00,-1.59,-0.01, 0.48, 0.39, 0.20, 1.03, 0.43,-0.14,
				     -0.80,-0.61, 0.84, 1.02, 0.53,-0.38, 0.43, 0.16, 0.50,-0.88,
				     0.33,-0.09,-0.00,-0.94,-0.37,-1.12,-1.12,-1.13,-1.50, 0.50,
				     0.00, 0.00, 0.03,-0.00, 0.70, 1.97, 0.02, 0.86, 1.27,-0.26,
				     -0.02, 0.37, 0.21, 0.22, 0.42, 0.61,-0.47,-0.45, 1.07, 0.35,
				     -0.05, 2.58,-0.72,-0.39,-0.50,-1.57,-0.65,-1.17,-0.25, 1.01,
				     0.00, 0.00,-1.41, 1.17, 0.79, 1.68, 1.02, 1.09,-0.04,-0.19,
				     0.66,-0.39, 0.59, 1.25, 0.89,-0.39, 0.22, 0.25, 0.84,-0.96,
				     -0.80, 0.60, 0.53,-0.15, 0.42,-1.72,-1.14,-0.50,-1.80,-0.04,
				     0.00, 0.00, 4.03, 3.06, 1.01, 0.56, 0.80, 1.15, 0.73, 0.49,
				     0.30, 0.65,-0.01, 0.07,-0.23, 0.19,-0.46,-0.44,-0.28,-0.49,
				     -0.54,-0.48,-0.41, 0.33, 0.56,-0.34,-0.56,-1.46,-2.49,-0.14,
				     -0.44, 0.00, 2.03,-1.03, 0.97,-0.49,-0.30, 1.47, 0.06, 0.10,
				     -0.44,-0.52,-0.29,-0.16,-0.32, 0.36, 0.41,-0.10, 0.36,-1.11,
				     -0.32, 0.40,-0.22, 0.55, 0.47,-0.99, 0.98,-0.44,-0.53,-1.04,
				     -1.80, 1.32, 1.37,-1.60, 0.10, 0.74,-0.01, 0.55, 0.38,-0.28,
				     -0.38,-0.72, 0.46, 1.06, 0.68, 0.17, 0.07,-0.65,-0.52,-1.09,
				     -0.34,-0.52,-0.24,-0.88, 0.11,-1.67,-0.34,-1.19,-1.53, 0.62,
				     -0.01,-0.57, 0.39, 1.77, 0.13, 0.02,-0.76, 0.52, 1.56,-0.30,
				     -0.23,-0.87,-0.50,-0.52,-0.29, 0.88, 0.03,-0.41,-0.52,-0.85,
				     -0.74,-0.60,-1.15,-1.12,-0.62,-2.48,-0.46,-2.03,-2.81, 0.06,
				     0.43, 1.15, 1.62, 0.12,-0.53,-0.03, 0.16, 0.57,-0.63,-0.68,
				     0.05,-0.87,-0.42,-0.63,-0.79, 0.99,-0.29,-0.29,-0.38,-1.93,
				     -1.31, 0.25,-0.56,-0.86, 0.65,-0.58,-0.42,-0.38,-2.40, 0.00,
				     0.63,-0.00, 0.43, 0.82, 0.12, 0.95,-0.16, 1.29,-0.44,-0.27,
				     -0.24,-0.70, 0.57,-0.48,-0.96,-0.17, 0.68, 0.65, 1.10, 0.16,
				     -0.80,-0.49,-0.41,-0.71,-1.01,-1.92,-0.91,-0.10,-1.25, 0.38,
				     1.14, 0.64, 0.63, 1.28,-1.11, 0.58, 0.01, 0.28,-0.07, 0.35,
				     0.96,-0.13, 1.20,-0.44, 0.66, 1.69, 1.06, 0.68, 0.76,-0.32,
				     0.54, 0.40,-0.36,-0.03, 1.31,-0.29,-0.47,-1.36,-1.70,-0.29,
				     2.93, 1.13, 1.61, 0.68, 0.62, 1.04,-0.25, 1.23, 0.45, 0.11,
				     0.17,-0.06, 1.22,-0.16,-0.88,-0.49,-0.68, 0.37, 0.80,-0.40,
				     0.64, 0.04, 0.94,-0.35,-0.64,-1.28,-0.31,-1.43,-2.19, 1.61,
				     1.34,-0.09, 0.86, 0.33,-0.27, 1.04, 0.45, 0.12, 0.47,-0.37,
				     0.12,-0.01,-0.08,-0.85,-0.90,-0.04, 0.11, 0.39,-0.62,-0.12,
				     0.42,-0.74, 0.68,-0.29,-0.43,-1.52, 0.09,-0.55,-2.21,-1.10,
				     1.30, 0.59, 1.39, 0.85,-0.18, 1.24,-0.40, 0.77, 0.57,-0.94,
				     0.32,-0.48, 0.89, 0.25,-0.43,-0.58,-0.32,-0.96,-0.35,-0.11,
				     0.31,-0.28,-0.61,-0.22,-1.27,-1.13, 0.24, 0.99,-1.96,-0.16,
				     0.13,-2.11, 0.04,-0.21, 0.19, 0.52, 0.65, 0.37,-0.03,-0.85,
				     0.00,-0.66, 0.31,-0.12,-1.38,-0.25,-0.05, 0.05,-0.89,-2.06,
				     -1.24,-1.27,-1.07, 1.48,-1.41,-1.88, 0.37, 0.29,-1.73, 0.59,
				     -0.17,-1.86,-0.11,-0.43, 2.40,-0.18,-0.17, 0.19, 0.12,-0.29,
				     0.65,-0.20, 0.14,-0.77,-0.84, 0.61,-0.64,-0.29,-1.05,-1.39,
				     -0.56, 0.05,-1.06, 1.00,-0.29,-0.97,-1.25,-1.40,-2.62, 0.11,
				     1.29,-0.13, 3.45, 0.07,-0.69, 1.21,-0.11,-0.02,-0.41,-0.05,
				     0.40,-0.27, 0.86,-0.48,-0.07,-0.60,-0.16,-0.54,-0.95,-0.93,
				     -0.01,-0.48,-1.31,-1.21,-1.80,-1.59, 0.32,-0.97,-2.27, 0.72,
				     2.30,-0.19, 1.45,-0.06, 0.64, 0.91, 0.35, 0.86, 0.15,-0.27,
				     0.38,-0.74, 0.84, 0.54,-2.36,-0.05, 0.19,-1.02,-0.37, 0.23,
				     -0.64,-1.21, 0.51,-1.57,-1.25,-1.76,-1.04,-1.54,-1.84, 1.26,
				     -1.44, 0.00, 3.70,-0.36, 1.13, 0.84, 1.25, 0.25, 0.41,-0.66,
				     -0.17,-0.67,-0.52,-0.63, 0.83,-0.33, 0.44, 0.30, 0.23, 0.87,
				     -0.10, 0.18,-0.12,-0.38,-1.12,-0.73,-0.67,-1.40,-2.04, 0.61,
				     0.99, 0.00, 4.30, 1.88, 0.91, 1.69, 2.19, 1.94, 0.65, 0.84,
				     0.75,-0.09, 1.27, 0.37, 1.59, 0.81, 1.79, 1.26, 1.04, 0.18,
				     0.02, 1.08, 0.32, 0.52, 0.73,-1.83, 0.74, 1.02,-1.05, 1.94,
				     0.10, 0.00, 0.20, 0.06, 0.91, 0.99, 1.73, 1.31, 1.21, 0.91,
				     1.48,-0.69, 1.00, 0.04, 0.92, 0.53, 0.91, 1.39, 0.83, 0.02,
				     0.21,-2.69, 1.60,-0.18, 0.12,-0.30,-0.20, 0.08,-2.07, 0.89,
				     0.00, 0.00, 0.50, 2.30, 1.32, 1.56, 0.94, 1.21, 1.18, 0.47,
				     0.52, 0.07, 1.07, 0.56, 0.95, 0.12, 1.58,-0.39,-0.20,-0.29,
				     0.71,-0.38,-0.32, 0.63,-0.25,-0.25, 0.37, 0.43,-0.85, 1.68,
				     0.00, 0.00,-0.87, 1.00, 1.09, 0.23, 1.05, 0.70, 1.16, 0.32,
				     0.42,-0.82, 1.27, 0.86, 1.21,-0.42, 1.31,-0.36, 0.58,-0.22,
				     2.09, 1.03, 0.35, 0.45,-0.04,-1.15,-0.32, 0.04,-0.74,-0.14,
				     0.00, 0.00, 3.20, 0.30,-0.74, 0.61, 0.69, 0.56, 0.16, 0.20,
				     -0.04,-0.18, 0.60, 0.15, 0.39,-0.45, 0.93,-0.03,-0.69,-0.57,
				     0.81,-0.96, 0.24,-0.41,-0.99,-1.81,-2.03,-1.15,-1.34,-1.61,
				     0.00, 0.00,-4.05, 0.27,-1.55,-0.57,-0.59, 0.15,-0.47,-0.84,
				     0.57,-0.63, 1.10,-0.06, 1.12,-0.71, 0.65, 0.41,-0.13,-0.13,
				     -1.13,-1.15, 0.50, 1.65,-0.22,-0.29,-0.09, 0.19,-0.59,-0.23,
				     -0.50, 0.00, 0.00, 0.45,-0.69, 0.22, 0.04,-0.29, 0.39, 0.06,
				     -0.21, 1.09, 1.26,-0.18, 0.31, 0.53, 0.14, 0.55, 1.17, 1.03,
				     -2.07,-0.20,-0.68, 1.40, 0.74,-0.57,-0.10, 0.28,-0.12,-0.07,
				     0.00, 0.00, 0.00, 2.97,-0.33, 1.29,-1.31, 0.27, 0.81, 0.01,
				     0.42, 1.22, 0.34,-0.10, 0.57, 0.23, 0.77, 0.68, 0.30, 0.34,
				     0.79, 0.19, 0.07,-0.34, 0.57, 0.04, 0.09, 0.75,-0.25,-0.06,
				     0.00, 0.00, 0.00, 0.70, 1.42, 0.78, 0.61, 0.98, 1.47, 2.31,
				     0.49, 1.47, 0.15,-0.23, 1.32, 0.04,-0.22,-0.16, 0.32, 0.46,
				     0.43, 0.98, 1.22,-0.42,-0.26, 0.02,-0.08,-0.14,-0.80,-0.59,
				     0.00, 0.00, 0.00,-1.07, 1.12, 0.99, 0.98, 0.62, 0.94, 1.04,
				     0.70, 1.20,-0.46,-0.30, 0.04,-0.69, 0.06, 0.17, 0.56, 0.52,
				     0.82, 1.46,-0.35,-0.21, 0.34, 0.72,-1.34,-0.20,-0.52,-0.23,
				     0.00, 0.00, 3.53, 0.70,-0.13, 1.55, 0.67, 0.41, 0.30, 0.90,
				     1.47, 0.22,-1.56,-1.63, 0.60, 0.02, 0.13,-0.63,-0.08, 0.76,
				     -0.03,-0.12,-0.85, 0.72, 0.14, 0.08,-0.98, 0.23,-0.69, 0.30,
				     0.81, 0.00, 0.00, 2.22, 0.92, 0.42, 1.57,-0.21,-0.90, 0.88,
				     -0.84,-1.70,-1.59,-1.61,-1.60,-2.05, 0.04, 0.10, 0.88,-1.55,
				     0.52, 0.79,-0.49, 1.54,-1.80,-0.58,-1.79,-1.22,-0.93, 0.82};

  prevFile.open(Form("NPS_Offsets/raw/Offsets_%i_raw.txt", prevrun));

  Double_t previousOffset[nBlock];
  
  if(prevFile.is_open()) {
    for (Int_t i = 0; i < nBlock; i++) {
      prevFile >> previousOffset[i];
    }
    prevFile.close();
  }
  else cout << "Can't find previous offset file." << endl;
	   
  
  for (Int_t i = 0; i < nBlock; i++) {
    /*if (h[i]->GetEntries() < 1) {
      offset[i] = 0;
      changeOffset[i] = 0;
      continue;
      }*/
    if (fitstatus[i] == 1) {
      offset[i] = previousOffset[i];
      changeOffset[i] = offset[i] - peterOffset[i];
    }
    else {
      changeOffset[i] = 150. - mean[i];
      offset[i] = changeOffset[i] + peterOffset[i];
    }
    /*if (offset[i] < -10 || offset[i] > 10) {
      offset[i] = 0;
      changeOffset[i] = 0;
      }*/
  }

  cout << "Changes to previous offsets:" << endl;
  for (Int_t i = 0; i < nBlock; i++) {
    cout << fixed;
    cout << setprecision(2);
    cout << changeOffset[i] << ", ";
    if (i % 30 == 29) cout << endl;
  }

  cout << endl << "-----------------------------------------" << endl;
  cout << "-----------------------------------------" << endl;
  cout << "-----------------------------------------" << endl << endl;

  cout << "Overall offsets to set pulse time to 150:" << endl;
  for (Int_t i = 0; i < nBlock; i++) {
    cout << fixed;
    cout << setprecision(2);
    cout << offset[i] << ", ";
    if (i % 30 == 29) cout << endl;
   }

  /*cout << endl << "-----------------------------------------" << endl;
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

  outFile.open(Form("NPS_Offsets/raw/Offsets_%i_raw_test.txt", run), ios::out);
  outFile2.open(Form("NPS_Offsets/processed/Offsets_%i_check_test.txt", run), ios::out);
  outFile3.open(Form("NPS_Offsets/processed/Offsets_%i_test.txt", run), ios::out);

  for (Int_t i = 0; i < nBlock; i++) {
    outFile << setprecision(2) << fixed;
    outFile2 << setprecision(2) << fixed;
    outFile3 << setprecision(2) << fixed;
    if (i % 30 == 0 && i != 0) {
      outFile << endl;
      outFile2 << endl;
      outFile3 << endl;
    }
    outFile << offset[i] << " ";
    if (fitstatus[i] == 0) outFile2 << changeOffset[i] << ", ";
    else if (fitstatus[i] == 1) outFile2 << changeOffset[i] << "! ";
    else if (fitstatus[i] == 2) outFile2 << changeOffset[i] << "? ";
    outFile3 << changeOffset[i] << " "; 
  }

  outFile.close();
  outFile2.close();
  
  TH2F *hLabels = new TH2F("Block Labels", "Block Labels", 30, 0, 30, 36, 0, 36);
  
  hFitStatus = new TH2F("Fit Status", "Fit Status", 30, 0, 30, 36, 0, 36);
  hFitTime = new TH2F("Pulse Time", "Fitted Pulse Time", 30, 0, 30, 36, 0, 36);
  //gChange = new TGraph();
  hChange = new TH2F("Offset Change", "Change to Offset from Previous", 30, 0, 30, 36, 0, 36);
  //gOffset = new TGraph();
  hOffset = new TH2F("Offset", "Overall Offset", 30, 0, 30, 36, 0, 36);
  //gMaxval = new TGraph();
  hMaxval = new TH2F("Peak", "Peak Value from Data", 30, 0, 30, 36, 0, 36);
  //gBackground = new TGraph();
  hBackground = new TH2F("Bkg", "Average background from Data", 30, 0, 30, 36, 0, 36);
  gPeakvBackground = new TGraph();
  hSNRatio = new TH2F("S/N Ratio", "S/N Ratio (Peak Value/Avg of Background)", 30, 0, 30, 36, 0, 36);
  //gStddev = new TGraph();
  hChi2 = new TH2F("Chi2/NDF", "Chi2/NDF", 30, 0, 30, 36, 0, 36);
  hStddev = new TH2F("Std Dev", "Standard Deviation from Fit", 30, 0, 30, 36, 0, 36);
  for (Int_t i = 0; i < nBlock; i++) {
    blockX = i % 30;
    //cout << "block " << i << " x: " << blockX << endl;
    blockY = i / 30;
    //cout << "block " << i << " y: " << blockY << endl;
    hLabels->Fill(blockX, blockY, i);
    hOffset->Fill(blockX, blockY, offset[i]);
    hFitStatus->Fill(blockX, blockY, fitstatus[i]);
    if(fitstatus[i] != 1) {
      hFitTime->Fill(blockX, blockY, mean[i]);
      //gChange->SetPoint(i, i, changeOffset[i]);
      hChange->Fill(blockX, blockY, changeOffset[i]);
      //gOffset->SetPoint(i, i, offset[i]);
      //gMaxval->SetPoint(i, i, maxval[i]);
      hMaxval->Fill(blockX, blockY, maxval[i]);
      //gBackground->SetPoint(i, i, background[i]);
      hBackground->Fill(blockX, blockY, noise[i]);
      gPeakvBackground->SetPoint(i, noise[i], maxval[i]);
      hSNRatio->Fill(blockX, blockY, maxval[i]/noise[i]);
      //gStddev->SetPoint(i, i, stddev[i]);
      hChi2->Fill(blockX, blockY, chi2[i]/ndf[i]);
      hStddev->Fill(blockX, blockY, stddev[i]);
    }
  }

  cFitStatus = new TCanvas("cFitStatus","cFitStatus",1200,800);
  hFitStatus->SetStats(0);
  hFitStatus->Draw("colz");
  hFitStatus->GetXaxis()->SetLabelSize(0.02);
  hFitStatus->GetXaxis()->SetNdivisions(30);
  hFitStatus->GetXaxis()->SetTickLength(1);
  hFitStatus->GetYaxis()->SetLabelSize(0.02);
  hFitStatus->GetYaxis()->SetNdivisions(36);
  hFitStatus->GetYaxis()->SetTickLength(1);
  hFitStatus->SetMinimum(0);
  hFitStatus->SetMaximum(2);
  hLabels->Draw("text same");

  cFitTime = new TCanvas("cFitTime","cFitTime",1200,800);
  hFitTime->SetStats(0);
  hFitTime->Draw("colz");
  hFitTime->GetXaxis()->SetLabelSize(0.02);
  hFitTime->GetXaxis()->SetNdivisions(30);
  hFitTime->GetXaxis()->SetTickLength(1);
  hFitTime->GetYaxis()->SetLabelSize(0.02);
  hFitTime->GetYaxis()->SetNdivisions(36);
  hFitTime->GetYaxis()->SetTickLength(1);
  hFitTime->SetMinimum(145);
  hFitTime->SetMaximum(155);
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
  hChange->SetMinimum(-5);
  hChange->SetMaximum(5);
  hLabels->Draw("text same");

  /*gChange->Draw("AP");
  gChange->SetMarkerStyle(6);
  //gChange->SetMarkerSize(1);
  gChange->SetTitle("Changes to Offsets from Previous by Block;Block Number;Change in Offset (ns)");*/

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

  /*gOffset->Draw("AP");
  gOffset->SetMarkerStyle(6);
  //gOffset->SetMarkerSize(1);
  gOffset->SetTitle("Overall Offset by Block;Block Number;Offset (ns)");*/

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
  
  /*gMaxval->Draw("AP");
  gMaxval->SetMarkerStyle(6);
  gMaxval->SetTitle("Peak Value by Block (Raw);Block Number;Peak Value");*/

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

  /*gBackground->Draw("AP");
  gBackground->SetMarkerStyle(6);
  gBackground->SetTitle("Background Value by Block;Block Number;Background Value");*/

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
  
  /*gStddev->Draw("AP");
  gStddev->SetMarkerStyle(6);
  gStddev->SetTitle("Fit Standard Deviation by Block;Block Number;Fit Standard Deviation");*/

  //cout << "currentCanvas " << currentCanvas << endl;
  //cout << "currentDisplay " << currentDisplay << endl;

  cFitStatus->Print(Form("NPS_Offsets/Offsets_%i_test.pdf(",run));
  cOffset->Print(Form("NPS_Offsets/Offsets_%i_test.pdf",run));
  cChange->Print(Form("NPS_Offsets/Offsets_%i_test.pdf",run));
  cFitTime->Print(Form("NPS_Offsets/Offsets_%i_test.pdf",run));
  cMaxval->Print(Form("NPS_Offsets/Offsets_%i_test.pdf",run));
  cBackground->Print(Form("NPS_Offsets/Offsets_%i_test.pdf",run));
  cPeakvBackground->Print(Form("NPS_Offsets/Offsets_%i_test.pdf",run));
  cSNRatio->Print(Form("NPS_Offsets/Offsets_%i_test.pdf",run));
  cChi2->Print(Form("NPS_Offsets/Offsets_%i_test.pdf",run));
  cStddev->Print(Form("NPS_Offsets/Offsets_%i_test.pdf",run));
  if(currentDisplay==0){
    for (Int_t i = 0; i < currentCanvas-1; i++) {
      c[i]->Print(Form("NPS_Offsets/Offsets_%i_test.pdf",run));
    }
    c[currentCanvas-1]->Print(Form("NPS_Offsets/Offsets_%i_test.pdf)",run));
  }
 else {
   for (Int_t i = 0; i < currentCanvas; i++) {
     c[i]->Print(Form("NPS_Offsets/Offsets_%i_test.pdf",run));
   }
   c[currentCanvas]->Print(Form("NPS_Offsets/Offsets_%i_test.pdf)",run));
 }

}


void TOffset::MultirunProd(Int_t firstrun, Int_t comparerun)
{
  ifstream file;
  Int_t run;
  vector<Int_t> runlist;

  file.open(Form("Offsets_multirun_%i.txt",firstrun));

  while (file.is_open()) {
    file >> run;
    runlist.push_back(run);
    cout << "Added run " << run << " to run list." << endl;
    if(file.eof()) break;
  }
  runlist.pop_back();
  file.close();

  TChain * chT = new TChain("T","");
  TString runTree;
  
  for (vector<Int_t>::iterator runlistIt = runlist.begin(); runlistIt != runlist.end(); ++runlistIt){
    runTree = Form("/cache/hallc/c-nps/analysis/pass1/replays/skim/nps_hms_skim_%i_1_-1.root?#T", *runlistIt);
    chT->Add(runTree,0);
    cout << "Added run " << *runlistIt << " to TChain." << endl;
  }

  Prod(firstrun, comparerun, chT, 1);

}

void TOffset::ManyOffsets(Int_t firstCompare = 0)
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
    if(runlistIt != runlist.begin()) cout << "Running offset analysis for run " << *runlistIt << ", comparing to run " << *(runlistIt-1) << endl;
    else cout << "Running offset analysis for run " << *runlistIt << ", comparing to run " << firstCompare << endl;
    //if(runlistIt != runlist.begin()) Prod(*runlistIt, *(runlistIt-1));
    //else Prod(*runlistIt, firstCompare);
  }
  
}



void TOffset::OffsetsvTime(Int_t column = 15)
{
  const Int_t nColumn = 30;
  const Int_t nRow = 36;
  const Int_t nBlock = 1080;
  const Int_t nRowCrate = 8;
  ifstream runfile;
  Int_t run;
  vector<Int_t> runlist;

  runfile.open("OffsetsvTime_runlist.txt");
  while (runfile.is_open()) {
    runfile >> run;
    runlist.push_back(run);
    //cout << "Added run " << run << " to run list." << endl;
    if (runfile.eof()) break;
  }
  runlist.pop_back();
  runfile.close();

  TGraph *gOffsetvTime = new TGraph();
  TGraph *gShift = new TGraph();
  TGraph *gSparse1 = new TGraph();
  TGraph *gSparse2 = new TGraph();
  TGraph *gSparse3 = new TGraph();
  TGraph *gSparse4 = new TGraph();
  TGraph *gSparse5 = new TGraph();
  TMultiGraph *mg = new TMultiGraph();
  TGraph *gMean = new TGraph();
  TGraph *gSpread = new TGraph();
  TGraph *gCrate1 = new TGraph();
  TGraph *gCrate2 = new TGraph();
  TGraph *gCrate3 = new TGraph();
  TGraph *gCrate4 = new TGraph();
  TGraph *gCrate5 = new TGraph();
  TMultiGraph *mgCrate = new TMultiGraph();
  Int_t npoint = 0;
  Int_t npointsparse = 0;
  Int_t npointrun = 0;
  Int_t npointcrate1 = 0;
  Int_t npointcrate2 = 0;
  Int_t npointcrate3 = 0;
  Int_t npointcrate4 = 0;
  Int_t npointcrate5 = 0;

  
  for (vector<Int_t>::iterator runlistIt = runlist.begin(); runlistIt != runlist.end(); ++runlistIt) {
    ifstream offsetfile;
    offsetfile.open(Form("NPS_Offsets/raw/Offsets_%i_raw.txt", *runlistIt));
    
    string word;
    Double_t offsets[nRow];
    Int_t crate;
    Int_t row = 0;
    Double_t mean;
    Double_t spread;
    
  
    if (offsetfile.is_open()){
      for (Int_t i = 0; i < column; i++) {
	offsetfile >> word;
      }
      offsetfile >> offsets[row];
      row++;
    }
    while (offsetfile.is_open()){
      for (Int_t i = 0; i < nColumn-1; i++) {
	offsetfile >> word;
      }
      offsetfile >> offsets[row];
      row++;
      if (offsetfile.eof() || row == nRow) break;
    }

    mean = accumulate(offsets,offsets+nRow,0.)/Double_t(nRow);
    spread = *max_element(offsets,offsets+nRow) - *min_element(offsets,offsets+nRow);  
    gMean->SetPoint(npointrun, *runlistIt, mean);
    gSpread->SetPoint(npointrun, *runlistIt, spread);
    npointrun++;

    for (Int_t i = 0; i < nRow; i++){
      gOffsetvTime->SetPoint(npoint, *runlistIt, offsets[i]);
      gShift->SetPoint(npoint, *runlistIt, offsets[i]-mean);
      crate = i/nRowCrate + 1;
      if (crate == 1) {
	gCrate1->SetPoint(npoint, *runlistIt, offsets[i]);
	npointcrate1++;
      }
      if (crate == 2) {
	gCrate2->SetPoint(npoint, *runlistIt, offsets[i]);
	npointcrate2++;
      }
      if (crate == 3) {
	gCrate3->SetPoint(npoint, *runlistIt, offsets[i]);
	npointcrate3++;
      }
      if (crate == 4) {
	gCrate4->SetPoint(npoint, *runlistIt, offsets[i]);
	npointcrate4++;
      }
      if (crate == 5) {
	gCrate5->SetPoint(npoint, *runlistIt, offsets[i]);
	npointcrate5++;
      }
      if (i == 0) gSparse1->SetPoint(npointsparse, *runlistIt, offsets[i]);
      if (i == 9) gSparse2->SetPoint(npointsparse, *runlistIt, offsets[i]);
      if (i == 18) gSparse3->SetPoint(npointsparse, *runlistIt, offsets[i]);
      if (i == 27) gSparse4->SetPoint(npointsparse, *runlistIt, offsets[i]);
      if (i == 35) {
	gSparse5->SetPoint(npointsparse, *runlistIt, offsets[i]);
	npointsparse++;
      }
      npoint++;
    }

    offsetfile.close();

  }
  
  TCanvas *c1[nColumn];
  c1[column] = new TCanvas(Form("c1-%i",column),Form("c1-%i",column), 1200, 800);

  gOffsetvTime->Draw("AP");
  gOffsetvTime->SetMarkerStyle(8);
  gOffsetvTime->SetTitle(Form("Offsets vs Run Number, Column %i", column));
  gOffsetvTime->GetXaxis()->SetTitle("Run Number");
  gOffsetvTime->GetYaxis()->SetTitle("NPS Timing Offset [ns]");

  TCanvas *c1Crate[nColumn];
  c1Crate[column] = new TCanvas(Form("c1-%i-crate",column),Form("c1-%i-crate",column), 1200, 800);

  gCrate1->SetMarkerStyle(8);
  gCrate1->SetMarkerColor(1);

  gCrate2->SetMarkerStyle(8);
  gCrate2->SetMarkerColor(2);
  
  gCrate3->SetMarkerStyle(8);
  gCrate3->SetMarkerColor(3);

  gCrate4->SetMarkerStyle(8);
  gCrate4->SetMarkerColor(4);

  gCrate5->SetMarkerStyle(8);
  gCrate5->SetMarkerColor(6);

  mgCrate->Add(gCrate1);
  mgCrate->Add(gCrate2);
  mgCrate->Add(gCrate3);
  mgCrate->Add(gCrate4);
  mgCrate->Add(gCrate5);
  mgCrate->SetTitle(Form("Offsets vs Run Number by Crate, Column %i", column));
  mgCrate->GetXaxis()->SetTitle("Run Number");
  mgCrate->GetYaxis()->SetTitle("NPS Timing Offset [ns]");
  mgCrate->Draw("AP");

  TLegend *legCrate = new TLegend();
  legCrate->AddEntry(gCrate1, "Crate 1", "p");
  legCrate->AddEntry(gCrate2, "Crate 2", "p");
  legCrate->AddEntry(gCrate3, "Crate 3", "p");
  legCrate->AddEntry(gCrate4, "Crate 4", "p");
  legCrate->AddEntry(gCrate5, "Crate 5", "p");
  legCrate->Draw("Same");
  
  TCanvas *c2[nColumn];
  c2[column] = new TCanvas(Form("c2-%i",column),Form("c2-%i",column), 1200, 800);

  c2[column]->DivideSquare(4);
  c2[column]->cd(1);
  
  gShift->Draw("AP");
  gShift->SetMarkerStyle(8);
  gShift->SetTitle(Form("Offsets - Mean, Column %i", column));
  gShift->GetXaxis()->SetTitle("Run Number");
  gShift->GetYaxis()->SetTitle("NPS Timing Offset [ns]");
  
  c2[column]->cd(2); 
    
  gSparse1->SetMarkerStyle(8);
  gSparse1->SetMarkerColor(1);

  gSparse2->SetMarkerStyle(8);
  gSparse2->SetMarkerColor(2);
    
  gSparse3->Draw("AP");
  gSparse3->SetMarkerStyle(8);
  gSparse3->SetMarkerColor(3);
  
  gSparse4->SetMarkerStyle(8);
  gSparse4->SetMarkerColor(4);
  
  gSparse5->SetMarkerStyle(8);
  gSparse5->SetMarkerColor(6);

  mg->Add(gSparse1);
  mg->Add(gSparse2);
  mg->Add(gSparse3);
  mg->Add(gSparse4);
  mg->Add(gSparse5);
  mg->SetTitle(Form("Offsets vs Run Number, Column %i", column));
  mg->GetXaxis()->SetTitle("Run Number");
  mg->GetYaxis()->SetTitle("NPS Timing Offset [ns]");
  mg->Draw("AP");

  TLegend *leg = new TLegend();
  leg->AddEntry(gSparse1, "Row 0", "p");
  leg->AddEntry(gSparse2, "Row 9", "p");
  leg->AddEntry(gSparse3, "Row 18", "p");
  leg->AddEntry(gSparse4, "Row 27", "p");
  leg->AddEntry(gSparse5, "Row 35", "p");
  leg->Draw("Same");

  c2[column]->cd(3);

  gMean->Draw("AP");
  gMean->SetMarkerStyle(8);
  gMean->SetTitle(Form("Mean, Column %i", column));
  gMean->GetXaxis()->SetTitle("Run Number");
  gMean->GetYaxis()->SetTitle("NPS Timing Offset [ns]");

  c2[column]->cd(4);

  gSpread->Draw("AP");
  gSpread->SetMarkerStyle(8);
  gSpread->SetTitle(Form("Spread, Column %i", column));
  gSpread->GetXaxis()->SetTitle("Run Number");
  gSpread->GetYaxis()->SetTitle("NPS Timing Offset [ns]");
  
}


void TOffset::AllOffsetsvTime()
{
  const Int_t nColumn = 30;
  for (Int_t i = 0; i < nColumn; i++){
    OffsetsvTime(i);
  }
  
}

void TOffset::wfOffsets()
{
  ifstream file;
  Int_t run;
  vector<Int_t> runlist;

  file.open("wfclust_runlist.txt");

  while (file.is_open()) {
    file >> run;
    runlist.push_back(run);
    cout << "Added run " << run << " to run list." << endl;
    if(file.eof()) break;
  }
  runlist.pop_back();
  file.close();

  TChain *chWF = new TChain("WF","");
  TString runTree;
  Int_t nfiles;
  
  for (vector<Int_t>::iterator runlistIt = runlist.begin(); runlistIt != runlist.end(); ++runlistIt){
    //runTree = Form("/volatile/hallc/nps/kerver/ROOTfiles/WF/redo_Kin36_2/nps_production_%i_*_4_wf.root?#WF", *runlistIt);
    runTree = Form("/volatile/hallc/nps/wassim/ROOTfiles/Waveform/ALL_KIN_5samp/nps_wf_production_%i_0.root?#T", *runlistIt);
    nfiles = chWF->Add(runTree,0);
    cout << "Added " << nfiles << " files from run " << *runlistIt << " to TChain." << endl;
  }
  
  const Int_t nBlocks = 1080;
  const Int_t nRow = 36;
  const Int_t nColumn = 30;
  const Int_t maxPulses = 12;
  Int_t blockX;
  Int_t blockY;
  const Int_t nDisplay = 16; //number of histograms to display on one page
  Int_t currentDisplay = 0;
  const Int_t nCanvas = nBlocks/nDisplay + 1;
  Int_t currentCanvas = 0;
  TCanvas *c[nCanvas];
  TH1F *h[nBlocks];
  Int_t maxbin[nBlocks];
  Double_t pulseTime[nBlocks];
  Double_t maxval[nBlocks];
  TF1 *fitb1[nBlocks];
  TF1 *fitb2[nBlocks];
  TF1 *fit1[nBlocks];
  TF1 *fit2[nBlocks];
  Double_t bkgamp[nBlocks];
  Double_t bkgmean[nBlocks];
  Double_t bkgstddev[nBlocks];
  Double_t mean[nBlocks];
  Double_t stddev[nBlocks];
  Double_t background[nBlocks];
  Double_t noise[nBlocks];
  Double_t chi2[nBlocks];
  Double_t ndf[nBlocks];
  Int_t fitstatus[nBlocks] = {0}; //0->fit succeeded, 1->fit failed, 2->low stats
  TLine *meanline[nBlocks];
  Double_t offset[nBlocks];
  //Double_t previousOffset[nBlocks];
  Double_t changeOffset[nBlocks];
  TCanvas *cFitStatus;
  TH2F *hFitStatus;
  TCanvas *cFitTime;
  TH2F *hFitTime;
  TCanvas *cChange;
  TH2F *hChange;
  //TGraph *gChange;
  TCanvas *cOffset;
  TH2F *hOffset;
  //TGraph *gOffset;
  TCanvas *cMaxval;
  TH2F *hMaxval;
  //TGraph *gMaxval;
  TCanvas *cBackground;
  TH2F *hBackground;
  //TGraph *gBackground;
  TCanvas *cPeakvBackground;
  TGraph *gPeakvBackground;
  TCanvas *cSNRatio;
  TH2F *hSNRatio;
  TCanvas *cChi2;
  TH2F *hChi2;
  TCanvas *cStddev;
  TH2F *hStddev;
  //TGraph *gStddev;
  Bool_t skipEdges = kFALSE;

  Double_t wfampl[nBlocks][maxPulses];
  Double_t wftime[nBlocks][maxPulses];
  Double_t amplwf[nBlocks];
  Double_t timewf[nBlocks];

  //ROOT::VecOps::RVec<double> *wfampl;
  //ROOT::VecOps::RVec<double> *wftime;
  //vector<double> *amplwf;
  //vector<double> *timewf;
  //vector<int> *wfnpulse;

  TBranch *b_wfampl;
  TBranch *b_wftime;
  TBranch *b_amplwf;
  TBranch *b_timewf;
  //TBranch *b_wfnpulse;

  chWF->SetBranchAddress("wfampl",&wfampl,&b_wfampl);
  chWF->SetBranchAddress("wftime",&wftime,&b_wftime);
  chWF->SetBranchAddress("amplwf",&amplwf,&b_amplwf);
  chWF->SetBranchAddress("timewf",&timewf,&b_timewf);
  //chWF->SetBranchAddress("wfnpulse",&wfnpulse,&b_wfnpulse);

  Long64_t nentries = chWF->GetEntries();
  //nentries = 100000;

  ofstream outFile;
  /*ofstream outFile2;
  ofstream outFile3;
  ifstream prevFile;*/


  gStyle->SetOptStat("ne");
  gStyle->SetOptFit(0);

  for (Int_t i = 0; i < nBlocks; i++) {
    h[i] = new TH1F(Form("Block_%i", i), "", 100, -100, 100);
  }
  
  if (skipEdges) cout << "Skipping edge blocks" << endl;

  for (Long64_t jentry = 0; jentry < nentries; jentry++) {
    if ((jentry%10000)==0) cout << jentry << " out of " << nentries << " entries processed."<< endl;
    chWF->GetEntry(jentry);
    //cout << "entry: " << jentry << endl;

    for (Int_t i = 0; i < nBlocks; i++) {
  
      if (skipEdges) {
	if (i < 60 || i > 1019 || (i % 30) < 6 || (i % 30) > 27) continue;
	}
      if(timewf[i] < -100. || timewf[i] > 100.) continue;
      if(amplwf[i] <= 10.) continue;
      h[i]->Fill(timewf[i]);
      /*for (Int_t j = 0; j < maxPulses; j++) {
	if (wftime[i][j] < -200 || wftime[i][j] > 200) continue;
	if (wfampl[i][j] <= 10.) continue;
	h[i]->Fill(wftime[i][j]);
	}*/
    }

  }
  
  for (Int_t i = 0; i < nBlocks; i++) {
    if (h[i]->GetEntries() < 1) {
      cout << "No events in histogram for block " << i << ", cannot not be drawn." << endl;
      /*stddev[i] = 0;
      background[i] = 0;
      maxval[i] = 0;*/
      //fitstatus[i] = 1;
      //continue;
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
    //cout << pulseTime[i] << endl;
    maxval[i] = h[i]->GetMaximum();

    //no threshold: [0]*(exp(-0.5*(pow((x-[1])/[2],2)))+exp(-0.5*(pow((x-[1]-28)/[2],2))))+[3]+[4]*(exp(-0.5*pow((x-[1]-16)/[5],2)))
    //threshold: gaus(0) + [3]
    fit1[i] = new TF1("fit1", "gaus(0)+[3]", -100., 100.);
    fit1[i]->SetParameters(maxval[i], 0., 5., 1.);
    fit1[i]->SetParLimits(0, 0., maxval[i]);
    fit1[i]->SetParLimits(1, -10., 10.);
    fit1[i]->SetParLimits(2, 0., 10.);
    fit1[i]->SetParLimits(3, 0., maxval[i]/8.);
    //fit1[i]->SetParLimits(5, 0., 20.);
    //fit1[i]->SetParLimits(6, 0., maxval[i]/5.);
    h[i]->Fit("fit1", "RQ0B");
    mean[i] = fit1[i]->GetParameter(1);
    stddev[i] = fit1[i]->GetParameter(2);
    background[i] = fit1[i]->GetParameter(3);
    
    //no threshold: [0]*(exp(-0.5*(pow((x-[1])/[2],2)))+exp(-0.5*(pow((x-[1]-28)/[2],2))))+[3]+[4]*(exp(-0.5*pow((x-[1]-16)/[5],2)))
    //threshold: gaus(0) + [3]
    fit2[i] = new TF1("fit2", "gaus(0)+[3]", mean[i] - 20.0, mean[i] + 20.0);
    fit2[i]->SetParameters(maxval[i] - background[i], mean[i], stddev[i], background[i]);
    fit2[i]->SetParLimits(0, 0., maxval[i]);
    fit2[i]->SetParLimits(1, -10., 10.);
    fit2[i]->SetParLimits(2, 0., 10.);
    fit2[i]->SetParLimits(3, 0., maxval[i]/8.);
    //fit2[i]->SetParLimits(5, 0., 20.);
    //fit2[i]->SetParLimits(6, 0., maxval[i]/5.);
    h[i]->Fit("fit2", "RQB");
    
    mean[i] = fit2[i]->GetParameter(1);
    stddev[i] = fit2[i]->GetParameter(2);
    background[i] = fit2[i]->GetParameter(3);
    noise[i] = background[i];
    chi2[i] = fit2[i]->GetChisquare();
    ndf[i] = fit2[i]->GetNDF();

    /*if (h[i]->GetEntries() < nentries/1080. || maxval[i] < 100) {
      fitstatus[i] = 2;
      cout << "Block " << i << " has low statistics!" << endl;
      }*/

    if (fit2[i]->GetParameter(0) < 0.) fitstatus[i] = 1;
    if (mean[i] > 10. || mean[i] < -10.) fitstatus[i] = 1;
    if (stddev[i] > 10.) fitstatus[i] = 1;
    if (background[i] > maxval[i]/2. || background[i] < 0.) fitstatus[i] = 1;
    if (maxval[i] < 10) fitstatus[i] = 1;
    //cout << mean[i] << endl;

    if (currentDisplay == 0) {
      c[currentCanvas] = new TCanvas(Form("c%i",currentCanvas),Form("c%i",currentCanvas),1200,800);
      //cout << "Created canvas " << currentCanvas << endl;
      c[currentCanvas]->DivideSquare(nDisplay);
      //cout << "Divided canvas " << currentCanvas << endl;
    }
    
    c[currentCanvas]->cd(currentDisplay+1);
    h[i]->Draw();
    h[i]->GetXaxis()->SetTitle("Pulse time [ns]");
    h[i]->GetYaxis()->SetTitle("Counts");
    //gPad->SetLogy();
    if(fitstatus[i]==1) h[i]->SetLineColor(kRed);
    //if(fitstatus[i]==2) h[i]->SetLineColor(kGreen+2);
    //cout << "Drew histogram for block " << i << " on canvas c" << currentCanvas  << ", display " << currentDisplay << endl;
    /*h[i]->SetXTitle("AdcSampPulseTime (ns)");
    label[i] = new TLatex();
    label[i]->SetNDC();
    label[i]->SetTextSize(0.07);
    label[i]->DrawLatex(0.6, 0.8, h[i]->GetName());
    meanlabel[i] = new TLatex();
    meanlabel[i]->SetNDC();
    meanlabel[i]->SetTextSize(0.06);
    meanlabel[i]->SetTextColor(kBlue);
    meanlabel[i]->DrawLatex(0.6, 0.7, Form("Mean: %.2f", mean[i]));
    maxval[i] = h[i]->GetMaximum();*/
    /*meanline[i] = new TLine(mean[i], 0, mean[i], maxval[i]);
    meanline[i]->SetLineColor(kRed);
    meanline[i]->Draw();*/
    currentDisplay++;

    if (currentDisplay == nDisplay) {
      currentCanvas++;
      currentDisplay = 0;
    }

  }
  
  for (Int_t i = 0; i < nBlocks; i++) {
    if (fitstatus[i] != 0) offset[i] = 0.;
    else offset[i] = -mean[i];
  }

  cout << "Offsets to set pulse time to 0:" << endl;
  for (Int_t i = 0; i < nBlocks; i++) {
    cout << fixed;
    cout << setprecision(2);
    cout << offset[i] << ", ";
    if (i % 30 == 29) cout << endl;
   }

  outFile.open("NPS_Offsets/wfOffsets_test.txt", ios::out);

  for (Int_t i = 0; i < nBlocks; i++) {
    outFile << setprecision(2) << fixed;
    if (i % 30 == 0 && i != 0) outFile << endl;
    outFile << offset[i] << " ";
  }

  outFile.close();
  
  TH2F *hLabels = new TH2F("Block Labels", "Block Labels", 30, 0, 30, 36, 0, 36);
  
  hFitStatus = new TH2F("Fit Status", "Fit Status", 30, 0, 30, 36, 0, 36);
  hFitTime = new TH2F("Pulse Time", "Fitted Pulse Time", 30, 0, 30, 36, 0, 36);
  hChange = new TH2F("Offset Change", "Change to Offset from Previous", 30, 0, 30, 36, 0, 36);
  hOffset = new TH2F("Offset", "Overall Offset", 30, 0, 30, 36, 0, 36);
  hMaxval = new TH2F("Peak", "Peak Value from Data", 30, 0, 30, 36, 0, 36);
  hBackground = new TH2F("Bkg", "Average background from Data", 30, 0, 30, 36, 0, 36);
  gPeakvBackground = new TGraph();
  hSNRatio = new TH2F("S/N Ratio", "S/N Ratio (Peak Value/Avg of Background)", 30, 0, 30, 36, 0, 36);
  hChi2 = new TH2F("Chi2/NDF", "Chi2/NDF", 30, 0, 30, 36, 0, 36);
  hStddev = new TH2F("Std Dev", "Standard Deviation from Fit", 30, 0, 30, 36, 0, 36);
  for (Int_t i = 0; i < nBlocks; i++) {
    blockX = i % 30;
    //cout << "block " << i << " x: " << blockX << endl;
    blockY = i / 30;
    //cout << "block " << i << " y: " << blockY << endl;
    hLabels->Fill(blockX, blockY, i);
    hOffset->Fill(blockX, blockY, offset[i]);
    hFitStatus->Fill(blockX, blockY, fitstatus[i]);
    if(fitstatus[i] != 1) {
      hFitTime->Fill(blockX, blockY, mean[i]);
      hMaxval->Fill(blockX, blockY, maxval[i]);
      hBackground->Fill(blockX, blockY, noise[i]);
      gPeakvBackground->SetPoint(i, noise[i], maxval[i]);
      hSNRatio->Fill(blockX, blockY, maxval[i]/noise[i]);
      hChi2->Fill(blockX, blockY, chi2[i]/ndf[i]);
      hStddev->Fill(blockX, blockY, stddev[i]);
    }
  }

  cFitStatus = new TCanvas("cFitStatus","cFitStatus",1200,800);
  hFitStatus->SetStats(0);
  hFitStatus->Draw("colz");
  hFitStatus->GetXaxis()->SetLabelSize(0.02);
  hFitStatus->GetXaxis()->SetNdivisions(30);
  hFitStatus->GetXaxis()->SetTickLength(1);
  hFitStatus->GetYaxis()->SetLabelSize(0.02);
  hFitStatus->GetYaxis()->SetNdivisions(36);
  hFitStatus->GetYaxis()->SetTickLength(1);
  hFitStatus->SetMinimum(0);
  hFitStatus->SetMaximum(2);
  hLabels->Draw("text same");

  cFitTime = new TCanvas("cFitTime","cFitTime",1200,800);
  hFitTime->SetStats(0);
  hFitTime->Draw("colz");
  hFitTime->GetXaxis()->SetLabelSize(0.02);
  hFitTime->GetXaxis()->SetNdivisions(30);
  hFitTime->GetXaxis()->SetTickLength(1);
  hFitTime->GetYaxis()->SetLabelSize(0.02);
  hFitTime->GetYaxis()->SetNdivisions(36);
  hFitTime->GetYaxis()->SetTickLength(1);
  hFitTime->SetMinimum(145);
  hFitTime->SetMaximum(155);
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

  //cout << "currentCanvas " << currentCanvas << endl;
  //cout << "currentDisplay " << currentDisplay << endl;

  cFitStatus->Print("NPS_Offsets/wfOffsets_test.pdf(");
  cOffset->Print("NPS_Offsets/wfOffsets_test.pdf");
  cFitTime->Print("NPS_Offsets/wfOffsets_test.pdf");
  cMaxval->Print("NPS_Offsets/wfOffsets_test.pdf");
  cBackground->Print("NPS_Offsets/wfOffsets_test.pdf");
  cPeakvBackground->Print("NPS_Offsets/wfOffsets_test.pdf");
  cSNRatio->Print("NPS_Offsets/wfOffsets_test.pdf");
  cChi2->Print("NPS_Offsets/wfOffsets_test.pdf");
  cStddev->Print("NPS_Offsets/wfOffsets_test.pdf");
  if(currentDisplay==0){
    for (Int_t i = 0; i < currentCanvas-1; i++) {
      c[i]->Print("NPS_Offsets/wfOffsets_test.pdf");
    }
    c[currentCanvas-1]->Print("NPS_Offsets/wfOffsets_test.pdf)");
  }
 else {
   for (Int_t i = 0; i < currentCanvas; i++) {
     c[i]->Print("NPS_Offsets/wfOffsets_test.pdf");
   }
   c[currentCanvas]->Print("NPS_Offsets/wfOffsets_test.pdf)");
 }

}


void TOffset::TimeClustering(bool useOffsets = 0)
{

  ifstream file;
  Int_t run;
  vector<Int_t> runlist;

  file.open("wfclust_runlist.txt");

  while (file.is_open()) {
    file >> run;
    runlist.push_back(run);
    cout << "Added run " << run << " to run list." << endl;
    if(file.eof()) break;
  }
  runlist.pop_back();
  file.close();

  TChain *chT = new TChain("T","");
  TString runTree;
  
  for (vector<Int_t>::iterator runlistIt = runlist.begin(); runlistIt != runlist.end(); ++runlistIt){
      runTree = Form("/volatile/hallc/nps/wassim/ROOTfiles/Waveform/ALL_KIN_5samp/nps_wf_production_%i_0.root?#T", *runlistIt);
      chT->Add(runTree,0);
      cout << "Added run " << *runlistIt << " to TChain." << endl;
      }

  /*TString filename = "/volatile/hallc/nps/wassim/ROOTfiles/Waveform/ALL_KIN_5samp/nps_wf_production_3013_0.root";
    TFile *f = new TFile(filename);
    TTree *tree;
    f->GetObject("T",tree);*/
  
  //adapted (and simplified) from clustering algorithm in NPSlib/src/THcNPSCalorimeter.cxx
  const Int_t nRows = 36;
  const Int_t nColumns = 30;
  const Int_t nBlocks = 1080;
  const Int_t maxPulses = 12;

  ifstream offsetfile;
  Double_t offset[nBlocks] = {0.};

  if(useOffsets){
    offsetfile.open("NPS_Offsets/wfOffsets_test.txt");
    //offsetfile.open("NPS_Offsets/wfOffsets_ps4.txt");
    //offsetfile.open("NPS_Offsets/raw/Offsets_4456_raw.txt");
    //offsetfile.open("NPS_Offsets/processed/Offsets_4456.txt");

    for (Int_t i = 0; i < nBlocks; i++){
      offsetfile >> offset[i];
    }
    offsetfile.close();
  }

  Double_t wfampl[nBlocks][maxPulses];
  Double_t wftime[nBlocks][maxPulses];
  Double_t amplwf[nBlocks];
  Double_t timewf[nBlocks];
  Double_t ener[nBlocks];
  Double_t corr_time_HMS;

  TBranch *b_wfampl;
  TBranch *b_wftime;
  TBranch *b_amplwf;
  TBranch *b_timewf;
  TBranch *b_ener;
  TBranch *b_corr_time_HMS;

  chT->SetBranchAddress("wfampl",&wfampl,&b_wfampl);
  chT->SetBranchAddress("wftime",&wftime,&b_wftime);
  chT->SetBranchAddress("amplwf",&amplwf,&b_amplwf);
  chT->SetBranchAddress("timewf",&timewf,&b_timewf);
  chT->SetBranchAddress("ener",&ener,&b_ener);
  chT->SetBranchAddress("corr_time_HMS",&corr_time_HMS,&b_corr_time_HMS);

  TH1D *hClusT = new TH1D("hClusT","hClusT",200,-50,50);

  Long64_t nentries = chT->GetEntriesFast();
  
  for (Long64_t jentry = 0; jentry < nentries; jentry++) {
    if ((jentry%1000)==0) cout << jentry << " out of " << nentries << " entries processed."<< endl;
    chT->GetEntry(jentry);
    //reset event loop variables
    Int_t nBlocksHit = 0;
    vector<Double_t> blk_pulseAmp(nBlocks, -1);
    vector<Double_t> blk_pulseTime(nBlocks, -500);
    vector<Int_t> good_blk_id;
    vector<Double_t> good_blk_pulseAmp;
    Int_t nClusters = 0;
    Int_t blk_hit_idx[nBlocks];
    vector<vector<Int_t>> cluster_list_blk;
    vector<vector<Double_t>> cluster_list_amp;
    vector<vector<Double_t>> cluster_list_t;

    for(Int_t i = 0; i < nBlocks; i++){
      blk_hit_idx[i]=-1;
    }
    good_blk_id.clear();
    good_blk_pulseAmp.clear();
    cluster_list_blk.clear();
    cluster_list_amp.clear();
    cluster_list_t.clear();

    for (Int_t i = 0; i < nBlocks; i++) {
      blk_pulseAmp[i] = amplwf[i];
      blk_pulseTime[i] = timewf[i] + offset[i];
      //blk_pulseAmp[i] = wfampl[i][0];
      //blk_pulseTime[i] = wftime[i][0] + offset[i]/* - corr_time_HMS*/;
      //if (amplwf[i]>0.001)  cout << amplwf[i] << "\t"  << timewf[i] << endl;

      if(blk_pulseAmp[i] > 10.){
	good_blk_id.push_back(i);
	good_blk_pulseAmp.push_back(amplwf[i]);
	//good_blk_pulseAmp.push_back(wfampl[i][0]);
	blk_hit_idx[i] = nBlocksHit;
	nBlocksHit++;
      }
      
      //if (NPS_cal_fly_goodAdcTdcDiffTime[i] > 1000) continue;
      //if (NPS_cal_fly_e[i] > 1000 || NPS_cal_fly_e[i] < 0.2) continue;
      //h[i]->Fill(NPS_cal_fly_goodAdcTdcDiffTime[i]);
    }

    //cout << nBlocksHit << " blocks hit in event " << jentry << endl;


    Bool_t virus[nBlocksHit], virustmp[nBlocksHit], ill[nBlocksHit];

    for(Int_t i = 0; i < nBlocksHit; i++){
      ill[i] = false;
      virus[i] = true;
      virustmp[i] = true;

      //check neighbor blocks. i -> current block, j -> neighbors of i.
      for(Int_t j = 0; j < 8; j++){
	Int_t blk_id_delta;
	if(j==0) {
	  blk_id_delta = 29;
	  if (good_blk_id[i]%30 == 0 || good_blk_id[i] > 1049) continue;
	}
	if(j==1) {
	  blk_id_delta = 30;
	  if (good_blk_id[i] > 1049) continue;
	}
	if(j==2) {
	  blk_id_delta = 31;
	  if (good_blk_id[i]%30 == 29 || good_blk_id[i] > 1049) continue;
	}
	if(j==3) {
	  blk_id_delta = -1;
	  if (good_blk_id[i]%30 == 0) continue;
	}
	if(j==4) {
	  blk_id_delta = 1;
	  if (good_blk_id[i]%30 == 29) continue;
	}
	if(j==5) {
	  blk_id_delta = -31;
	  if (good_blk_id[i]%30 == 0 || good_blk_id[i] < 30) continue;
	}
	if(j==6) {
	  blk_id_delta = -30;
	  if (good_blk_id[i] < 30) continue;
	}
	if(j==7) {
	  blk_id_delta = -29;
	  if (good_blk_id[i]%30 == 29 || good_blk_id[i] < 30) continue;
	}
	if (blk_hit_idx[ good_blk_id[i]+blk_id_delta ] != -1) {
	  if (blk_pulseAmp [ good_blk_id[i]+blk_id_delta ] > good_blk_pulseAmp[i]) {
	    virus[i] = false;
	    virustmp[i] = false;
	  }	  
	}
      } //end loop over neighbors j

      if (virus[i]==true) nClusters++;
    }// end loop over nBlocksHit

    //arrays for contamination phase
    Float_t pAmp[nBlocks], pAmptmp[nBlocks], pAmpnei[8];
    Float_t pAmpvirus[nClusters];
    Int_t nVirus = 0;

    //identify viruses
    for(Int_t i=0; i<nBlocksHit; i++){
      if(virus[i]==true){
	pAmpvirus[nVirus] = good_blk_pulseAmp[i];
	nVirus++;
      }
    }

    //assign default values for all blocks
    for(Int_t i=0; i<nBlocks; i++){
      pAmp[i] = 0.;
      pAmptmp[i] = -1.;
    }
    
    for(Int_t i=0; i<nBlocksHit; i++){
      pAmp[ good_blk_id[i] ] = good_blk_pulseAmp[i];
      if(virus[i]) {
	ill[i] = true;
	pAmptmp[ good_blk_id[i] ] = good_blk_pulseAmp[i];
      }
    }

    Int_t safe=0, nbfine=1, virus_blk=-2;
    while(nbfine > 0 && safe < 15){
      safe++;
      for(Int_t i=0; i<nBlocksHit; i++){
	if(!ill[i]){
	  Float_t max=0.;
	  Int_t nei[8];

	  for(Int_t j=0; j<8; j++){
	    nei[j] = -1;
	    Int_t blk_id_delta;
	    if(j==0) {
	      blk_id_delta = 29;
	      if (good_blk_id[i]%30 == 0 || good_blk_id[i] > 1049) continue;
	    }
	    if(j==1) {
	      blk_id_delta = 30;
	      if (good_blk_id[i] > 1049) continue;
	    }
	    if(j==2) {
	      blk_id_delta = 31;
	      if (good_blk_id[i]%30 == 29 || good_blk_id[i] > 1049) continue;
	    }
	    if(j==3) {
	      blk_id_delta = -1;
	      if (good_blk_id[i]%30 == 0) continue;
	    }
	    if(j==4) {
	      blk_id_delta = 1;
	      if (good_blk_id[i]%30 == 29) continue;
	    }
	    if(j==5) {
	      blk_id_delta = -31;
	      if (good_blk_id[i]%30 == 0 || good_blk_id[i] < 30) continue;
	    }
	    if(j==6) {
	      blk_id_delta = -30;
	      if (good_blk_id[i] < 30) continue;
	    }
	    if(j==7) {
	      blk_id_delta = -29;
	      if (good_blk_id[i]%30 == 29 || good_blk_id[i] < 30) continue;
	    }
	    if(blk_hit_idx[ good_blk_id[i]+blk_id_delta ] != -1 && (blk_pulseTime[ good_blk_id[i]+blk_id_delta ] - blk_pulseTime[ good_blk_id[i] ]) > -5.0 && (blk_pulseTime[ good_blk_id[i]+blk_id_delta ] - blk_pulseTime[ good_blk_id[i] ]) < 5.0) {
	      pAmpnei[j] = pAmp[ good_blk_id[i]+blk_id_delta ];
	    }
	    else pAmpnei[j] = 0.;
	    nei[j] = blk_hit_idx[ good_blk_id[i]+blk_id_delta ];
	  }//end loop over neighbor blocks

	  //get neighbor block with highest pAmp
	  for(Int_t j=0; j<8; j++){
	    if(pAmpnei[j]>=max){
	      max = pAmpnei[j];
	      virus_blk = nei[j];
	    }
	  }

	  //Set temp pAmp to highest pAmp of neighbors
	  pAmptmp[ good_blk_id[i] ] = max;
	  //check if the corresponding neighbor block was previously tagged as a virus. If it was tag the ith block as contaminated/ill
	  if(virus[virus_blk]){
	    ill[i] = true;
	    virustmp[i] = true;
	  }
	  
	}//end (!ill[i]) check
      }//end loop over hit blocks

      //update arrays for next iteration
      for(Int_t i=0; i<nBlocks; i++){
	if(i<nBlocksHit) virus[i] = virustmp[i]; //update virus flags
	if(pAmptmp[i]!=-1) pAmp[i] = pAmptmp[i]; //update pulse Amps
      }

      //Test for remaining ill blocks
      nbfine=0;
      //If a block is not ill, continue interation until all blocks contaminated
      for(Int_t i=0; i<nBlocksHit; i++){
	if(!ill[i]) nbfine++;
      }
    }//end interative contamination loop

    //for(Int_t i=0; i<nBlocksHit; i++){
    //Using list of blocks with hits
    vector<Int_t> HitSet = good_blk_id;
    while (HitSet.size() != 0){
      vector<Int_t> cluster_blk;
      vector<Double_t> cluster_amp;
      vector<Double_t> cluster_t;

      cluster_blk.clear();
      cluster_amp.clear();
      cluster_t.clear();

      vector<Int_t>::iterator it = HitSet.end(); //get last block in hit list
      cluster_blk.push_back(*(--it)); //add it to list of cluster blocks
      cluster_amp.push_back( blk_pulseAmp[*it] ); //ditto for pulse amp 
      cluster_t.push_back( blk_pulseTime[*it] );  //and time
      HitSet.erase(it); //remove it from list of hit blocks (to keep track of which hits have been added to cluster)

      bool clustered = true;

      while (clustered) {
	clustered = false;

	//Iterate over unclustered hits
	for (vector<Int_t>::iterator i=HitSet.begin(); i!=HitSet.end(); ++i) {
	  //Iterate over clustered hits
	  for (vector<Int_t>::iterator j=cluster_blk.begin(); j!=cluster_blk.end(); ++j) {
	    if(pAmp[*i] == pAmp[*j] && (blk_pulseTime[*i] - blk_pulseTime[*j]) > -5.0 && (blk_pulseTime[*i] - blk_pulseTime[*j]) < 5.0){
	      cluster_blk.push_back(*i); //if hit i neighbors a hit in cluster
	      cluster_amp.push_back( blk_pulseAmp[*i] );
	      cluster_t.push_back( blk_pulseTime[*i] );
	      HitSet.erase(i);        //and hits are within time window, move
	      clustered = true;       //hit into cluster
	      //cout << "Cluster pair found!" << endl;
	    }
	    if (clustered) break;
	    
	  } //j (clustered hits) loop
	  if (clustered) break;
	  
	}//i (unclustered hits) loop
      }// while clustered

      //cout << "Cluster complete!" << endl;

      cluster_list_blk.push_back(cluster_blk);
      cluster_list_amp.push_back(cluster_amp);
      cluster_list_t.push_back(cluster_t);

    }// while (HitSet.size()!=0)

    //Int_t nClust = cluster_list_blk.size();

    //calculate cluster times for all clusters in event
    //nominally energy-weighted average. Energy calibration has not been done, so pulse amplitude is serving as analogue for energy. Not accurate but it's what I have right now 5/11/25
    //Loop over clusters
    for (vector<vector<Int_t>>::iterator it = cluster_list_blk.begin(); it != cluster_list_blk.end(); ++it) {
      vector<Int_t> cluster = *it;
      Double_t ClusE = 0.;
      Double_t ClusT = 0.;
      //Loop over hits in clusters
      for (vector<Int_t>::iterator itt = cluster.begin(); itt != cluster.end(); ++itt) {
	//ClusE += ener[*itt];
	//ClusT += ener[*itt] * blk_pulseTime[*itt];
	ClusE += blk_pulseAmp[*itt];
	ClusT += blk_pulseAmp[*itt] * blk_pulseTime[*itt];
      }
      if(ClusE > 0.) ClusT = ClusT/ClusE;
      else ClusT = -500.;

      //cout << "Cluster energy: " << ClusE << "\tCluster time: " << ClusT << endl;
      
      hClusT->Fill(ClusT);
    } //cluster loop
    
  } //event loop

  TCanvas *c = new TCanvas();
  hClusT->Draw();

  Double_t maxbin = hClusT->GetMaximumBin();
  Double_t mean = hClusT->GetXaxis()->GetBinCenter(maxbin);
  Double_t maxval = hClusT->GetMaximum();
  
  TF1 *fit1 = new TF1("fit1", "gaus(0)+[3]", mean-20., mean+20.);
  fit1->SetParameters(maxval, mean, 5., hClusT->GetEntries()/100.);
  fit1->SetParLimits(0, 0., maxval);
  fit1->SetParLimits(1, -10., 10.);
  fit1->SetParLimits(2, 0., 10.);
  fit1->SetParLimits(3, 0., maxval/2.);
  hClusT->Fit("fit1","RQ0B");


  mean = fit1->GetParameter(1);
  Double_t stddev = fit1->GetParameter(2);
  Double_t background = fit1->GetParameter(3);

  TF1 *fit2 = new TF1("fit2", "gaus(0)+[3]", mean-5*stddev, mean+5*stddev);
  fit2->SetParameters(maxval-background, mean, stddev, background);
  fit2->SetParLimits(0, 0., maxval);
  fit2->SetParLimits(1, -10., 10.);
  fit2->SetParLimits(2, 0., 10.);
  fit2->SetParLimits(3, 0., maxval/2.);
  hClusT->Fit("fit2", "RB");

  gStyle->SetOptStat("ne");
  gStyle->SetOptFit(1);

}

void TOffset::Diff()
{
  const Int_t nBlocks = 1080;
  ifstream file1;
  ifstream file2;
  ifstream file3;
  Double_t offset1[nBlocks] = {0.};
  Double_t offset2[nBlocks] = {0.};
  Double_t offset3[nBlocks] = {0.};
  

  file2.open("NPS_Offsets/wfOffsets_3728.txt");
  file1.open("NPS_Offsets/processed/Offsets_3728.txt");
  //file1.open("diff4253.txt");
  //file2.open("diff3519.txt");
  file3.open("diff3020.txt");

  for (Int_t i = 0; i < nBlocks; i++){
    file1 >> offset1[i];
    file2 >> offset2[i];
    file3 >> offset3[i];
  }
  
  file1.close();
  file2.close();
  file3.close();

  TH1F *hDiff1 = new TH1F ("hDiff1","File1-File2", 160, -10, 10);
  TH1F *hDiff2 = new TH1F ("hDiff2","File1-File3", 160, -10, 10);
  //TH2F *hDiff2 = new TH2F ("","", 160, -10, 10, 160, -10, 10);
  Double_t diff1;
  Double_t diff2;
  ofstream outFile;
  
  outFile.open("diff.txt", ios::out);

  
  for (Int_t i = 0; i< nBlocks; i++){
    diff1 = offset1[i]-offset2[i];
    if(diff1>5.0) cout << "Block " << i << " diff1 " << diff1 << " ns" << endl;
    hDiff1->Fill(diff1);
    diff2 = offset1[i]-offset3[i];
    if(diff2>5.0) cout << "Block " << i << " diff2 " << diff2 << " ns" << endl;
    hDiff2->Fill(diff2);
    //hDiff2->Fill(offset2[i],offset3[i]);
    outFile << setprecision(2) << fixed;
    if (i % 30 == 0 && i != 0) outFile << endl;
    outFile << diff1 << " ";
  }

  outFile.close();
  
  TCanvas *c1 = new TCanvas();
  hDiff1->Draw();

  TCanvas *c2 = new TCanvas();
  hDiff2->Draw();

  /*Double_t PMT[1080];
  Double_t run352[1080] = {0, 0, 0, 0, 0, -5.5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -225.84, 0, -224.22, -225.43, -226.83, -226.19, -229.18, -226.15, -226.89, 0, 0, 0, 0, 0, 0, 0, 
0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -225.02, -227.08, 0, -224.93, -225.78, -227, -226.56, -226.39, -227.47, -227.37, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 
0, 0, 0, 0, 0, 0, 0, 0, -224.66, -226.85, -225.84, -227.5, 0, -226.86, -226.32, -226.71, -226.96, -228.95, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 
0, 0, -226.49, -224.78, -225.83, -225.58, -226.63, -225.81, -226.94, -226.94, -226.55, -227.22, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -226.61, -226.46, -226.63, -226.1, 
-226.65, -227.72, -226.23, -226.84, -227.34, -227.03, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -226.07, -225.63, -225.85, -226.49, -226.62, -227.25, -225.71, -225.96, -226.6, -226.5, 
0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -224.85, -225.58, -225.65, -226.35, -226.07, -226.38, -226.59, -225.97, -227.38, -226.75, 0, 0, 0, 0, 0, 0, 
0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -225.08, -222.41, -226.1, -225.99, -226.55, -226.61, -225.64, -226.23, -226.13, -226.08, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 
0, 0, 0, 0, 0, 0, 0, 0, -220.77, -219.69, -220.65, -220.92, -220.51, -221.82, 0, -220.96, -221.98, -221.7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 
0, 0, -220.87, 0, -221.2, -220.65, -220.35, -220.83, -220.68, -221.71, -222.77, -221.66, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -220.4, 0, -220.38, -220.51, 
-221.26, -221.61, -219.8, -220.76, -220.85, -222.7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -220.58, -220.94, -220.57, -222.13, -220.73, -222.11, -220.87, -222.05, -222.33, -221.57, 
0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -221.14, -220.43, -221.26, -222.14, -221.14, -222.66, -220.6, -222.61, -222.97, -221.73, 0, 0, 0, 0, 0, 0, 
0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -221.88, -219.05, -220.94, -221.76, -219.67, -220.29, -220.65, -220.52, -222.08, -221.53, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 
0, 0, 0, 0, 0, 0, 0, 0, -221.01, -219.38, -220.62, -221.25, -221.38, -220.51, -222, -220.6, -221.29, -221.31, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 
0, 0, -219.67, -218.42, -220.13, -220.75, -218.53, -219.48, -220.6, -221.24, -221.84, -221.68, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -218.35, -218.66, -217.95, -219.72, 
-220.35, -219.96, -220.05, -224.11, -221.64, -219.25, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -219.76, -219.56, -218.3, -219.42, -219.86, -220.11, -220.05, -219.7, -221.41, -221.39, 
0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -219.35, -219.41, -219.36, -218.9, -220.1, -220.12, -219.7, -217.99, -220.7, -220.34, 0, 0, 0, 0, 0, 0, 
0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -220.28, -220.07, -219.73, -216.98, -220.42, -220.83, -219.57, -218.89, -220.71, -219.86, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 
0, 0, 0, 0, 0, 0, 0, 0, -219.55, -219.04, -219.97, -218.39, -222.1, -219.85, -220.64, -219.98, -221.41, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 
0, 0, -218.91, -219.57, -220.53, -219.9, -220.63, -220.32, -218.79, -219.82, -220.74, -218.7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -218.95, -220.15, -218.06, -219.82, 
-220.37, -220.26, -220.51, -220.01, -220.56, -219.34, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -218.53, -218.08, -218.79, -217.84, -219.88, -218.91, -220.47, -219.52, -220.69, -218.9, 
0, 0, 0, 0, -212.26, -210.9, -211.24, -210.71, -211.54, -215.69, -212.45, -211.95, -212.86, -211.07, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -211.32, -214.61, 
-212.74, -211.41, -211.16, -212.59, -212.38, -211.14, -213.89, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -211.07, -212.7, -212.42, -211.44, -210.3, -211.72, -213.02, -211.54, 
-212.66, -211.04, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -212.34, -212.21, -211.18, -210.9, -211.3, -212.45, -212.64, -211.92, -212.27, -212.39, 0, 0, 0, 0, 
0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -213.09, -211.14, -211.75, -211.43, -213.39, -215.09, -212.01, -212.42, -213.45, 0, 0, 0, 0, 0, 0, 0, 0, 0, -136.87, 
0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -212.64, -212.5, -211.8, 0, -211.48, -211.78, -212.37, -211.85, -212.4, -212.58, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 
0, 0, 0, 0, -213.03, -211.91, -212.01, -209.52, -211.25, -210.98, -212.23, -211.7, -211.24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -210.58, -211.77, 
-210.58, -211.12, -210.41, -211.24, -212.17, -210.97, -211.14, -212.7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -209.71, -210.1, 0, -210.32, 0, -210.82, -210.89, -211.16, 
-211.17, -212.61, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -210.46, -209.59, -210.36, -210, -210.32, -209.97, -211.82, -211.61, -210.64, -213.08, 0, 0, 0, 0, 
0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -210.11, -209.88, -211.09, -209, -209.85, -210.77, -211.46, -211.05, -211.29, -212.43, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 
0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

  Double_t run318[1080] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -226.07, -229.21, -226.68, -227.92, 0, 0, 0, 0, 0, 0, 0, 
0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -226.82, -226.78, -226.93, -228.58, -226.46, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 
0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -226.87, -226.57, -226.91, -227.88, -226.82, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 
0, 0, 0, 0, 0, 0, 0, -225.78, -227.43, -227.16, -228.11, -226.5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 
0, -227.49, -226.35, -227.2, -227.95, -226.16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -227.17, -225.91, -226.49, -227.74, -226.09, 
0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -226.31, -226.78, -226.74, -228.27, -225.76, 0, 0, 0, 0, 0, 0, 
0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -226.64, -226.11, -227.32, -226.73, -225.84, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 
0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -221.83, 0, -221.89, -222.4, -221.14, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 
0, 0, 0, 0, 0, 0, 0, -220.67, -221.33, -222.45, -222.99, -221.19, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 
0, -221.64, -220.44, -221.14, -221.09, -222.05, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -222.17, -221.85, -222.3, -222.58, -220.88, 
0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -222.79, -221.86, -222.87, -223.36, -221.02, 0, 0, 0, 0, 0, 0, 
0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -220.78, -221.42, -220.78, -222.42, -220.83, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 
0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -221.14, -222.17, -220.92, -221.88, -220.21, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 
0, 0, 0, 0, 0, 0, 0, -220.2, -220.97, -221.17, -222.49, -221.14, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 
0, -220.39, -220.07, -223.61, -222.19, -218.61, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -220.5, -219.65, -219.45, -221.87, -221.64, 
0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -220.67, -219.65, -218.32, -221.14, -220.29, 0, 0, 0, 0, 0, 0, 
0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -221.34, -218.92, -218.87, -221.28, -219.26, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 
0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -220.2, -220.23, -220.07, -222.27, -219.69, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 
0, 0, 0, 0, 0, 0, 0, -220.69, -218.7, -220.08, -221.09, -218.54, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 
0, -220.62, -220.53, -220.24, -220.59, -218.7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -218.71, -220.56, -219.79, -220.44, -218.69, 
-212.71, 0, -217.76, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 
0, 0, 0, 0, 0, -211.44, 0, 0, -212.74, -210.33, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -211.91, 
-212.37, -211.94, -214.06, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -211.9, -212.68, -211.57, -213.03, -210.63, 0, 0, 
0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -212.47, -212.62, -212.39, -212.66, -212.15, 0, 0, 0, 0, 0, 0, 0, 0, 
0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -214.16, -212.48, -212.82, -212.41, -212.63, -213.6, 0, 0, 0, 0, 0, 0, 0, 0, 0, -223, 0, 0, 0, 0, 
0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -211.91, -212.08, -212.23, -212.74, -212.81, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 
0, 0, 0, 0, 0, -211.01, -212.55, -211.62, -211.73, -212.77, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -210.86, 
-212.3, -210.86, -212.38, -212.38, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -210.87, -211.96, -211.17, -212.53, -212.37, 0, 0, 
0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -210.16, -212.13, -210.78, -211.68, -212.61, 0, 0, 0, 0, 0, 0, 0, 0, 
0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -210.5, -211.72, -210.44, -212.99, -212.49, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,};

  Double_t diff[1080];

  for (Int_t i = 0; i < 1080; i++) {
    diff[i] = run352[i]-run318[i];
    PMT[i] = i;
  }
  
  TGraph *gr = new TGraph (1080, PMT, diff);
  gr->Draw("AP");
  gr->SetMarkerStyle(kFullCircle);
  gr->SetMarkerSize(1);*/

}


void TOffset::Timewalk()
{
  //Plotting the timewalk for PMT 25


  Long64_t nentries = fChain->GetEntriesFast();
  //nentries = 1000;
  TGraph *gr = new TGraph();
  Int_t npoint = 0;

  for (Long64_t jentry = 0; jentry < nentries; jentry++) {
     if ((jentry%1000)==0) cout << jentry << " out of " << nentries << " entries processed."<< endl;
     GetEntry(jentry);
     for (Int_t j = 0; j < Ndata_NPS_cal_fly_adcCounter; j++) {
       if (Int_t(NPS_cal_fly_adcCounter[j]) == 25) {
	 gr->SetPoint(npoint, NPS_cal_fly_adcSampPulseTime[j], NPS_cal_fly_adcSampPulseAmp[j]);
	 npoint++;
       }
     }
  }
  
  gr->Draw("AP");
  gr->SetMarkerStyle(kFullCircle);
  gr->SetMarkerSize(1);
  gr->SetTitle("Time Walk PMT 25;adcSampPulseTime;adcSampPulseAmp");


}
