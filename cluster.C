#define cluster_cxx
#include "cluster.h"
#include <TH2.h>
#include <TStyle.h>
#include <TCanvas.h>

void cluster::Loop()
{
//   In a ROOT session, you can do:
//      root> .L cluster.C
//      root> cluster t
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

   Long64_t nentries = fChain->GetEntriesFast();
   //Run 1753 - 2564480 events, runs up to 461000
   //Run 1744 - 2303420 events, runs up to 674000
   //Runs 1910,1921 - using 50k
   nentries = 50000;
   
   const Int_t nPMT = 1080;
   Double_t eCut = 0.5;
   Double_t sizeCut = 1.0;
   Int_t eventClusters;
   Double_t clusHitDiffT;
   TCanvas *cClusHitDiffT;
   TH1F *hClusHitDiffT;
   TH1F *hClusHitDiffTECut;
   TH1F *hClusHitDiffTSizeCut;
   vector<Double_t> vClusHitDiffT;
   Double_t maxDiffT;
   Double_t minDiffT;
   Double_t clusTSpread;
   TCanvas *cClusTSpread;
   TH1F *hClusTSpread;
   TH1F *hClusTSpreadECut;
   TH1F *hClusTSpreadSizeCut;
   TCanvas *cPulseTime;
   TH1F *hPulseTime;
   TH1F *hPulseTimeECut;
   TCanvas *cClusSpreadvSize;
   TH2F *hClusSpreadvSize;
   TCanvas *cClusSpreadvSizeCut;
   TH2F *hClusSpreadvSizeCut;
   TCanvas *cClusSpreadvSizeLowE;
   TH2F *hClusSpreadvSizeLowE;
   TCanvas *cClusSpreadvSizeHighE;
   TH2F *hClusSpreadvSizeHighE;

   //Long64_t nbytes = 0, nb = 0;
   

   hClusHitDiffT = new TH1F("", "Cluster Hit Difference Time", 200, -100, 100);
   hClusHitDiffTECut = new TH1F("", "Cluster Hit Difference Time", 200, -100, 100);
   hClusHitDiffTSizeCut = new TH1F("", "Cluster Hit Difference Time, ClusSize>1", 200, -100, 100);
   hClusTSpread = new TH1F("", "Cluster Time Spread", 200, 0, 100);
   hClusTSpreadECut = new TH1F("", "Cluster Time Spread", 200, 0, 100);
   hClusTSpreadSizeCut = new TH1F("", "Cluster Time Spread, ClusSize>1", 200, 0, 100);
   hPulseTime = new TH1F("", "Hit Pulse Time", 220, 0, 440);
   hPulseTimeECut = new TH1F("", "Hit Pulse Time", 220, 0, 440);
   hClusSpreadvSize = new TH2F("", "Cluster Spread v Cluster Size", 19, 1, 20, 200, 0, 100);
   hClusSpreadvSizeCut = new TH2F("", "Cluster Spread v Cluster Size, ClusSize>1", 19, 1, 20, 200, 0, 100);
   hClusSpreadvSizeLowE = new TH2F("", "Cluster Spread v Size, ClusE<0.5", 19, 1, 20, 220, 0, 440);
   hClusSpreadvSizeHighE = new TH2F("", "Cluster Spread v Size, ClusE>0.5", 19, 1, 20, 220, 0, 440);


   for (Long64_t jentry=0; jentry<nentries;jentry++) {

     if (jentry%1000 == 0) cout << jentry << " out of " << nentries << " events processed." << endl;

      Long64_t ientry = LoadTree(jentry);
      if (ientry < 0) break;
      GetEntry(ientry);

      //eventClusters = Int_t(*max_element(NPS_cal_fly_block_clusterID, NPS_cal_fly_block_clusterID+nPMT)) + 1;
      eventClusters = Ndata_NPS_cal_clusT;
      //cout << endl << "Event: " << ientry << ", # of clusters: " << eventClusters << endl;

      //i is event cluster index
      //j is event hit index
      for (Int_t i = 0; i < eventClusters; i++) {
	//cout << endl << "Cluster number: " << i << ", Cluster size: " << NPS_cal_clusSize[i] << ", Cluster time: " << NPS_cal_clusT[i] << endl;
      Int_t read[1080] = {0};

        for (Int_t j = 0; j < Ndata_NPS_cal_fly_adcCounter; j++) {
	  //cout << "Hit number: " << j << ", Hit cluster ID: " << NPS_cal_fly_block_clusterID[ Int_t(NPS_cal_fly_adcCounter[j]) ] << endl;
	  if (NPS_cal_fly_block_clusterID[ Int_t(NPS_cal_fly_adcCounter[j]) ] == i && NPS_cal_fly_adcSampPulseTime[j] > 110 && NPS_cal_fly_adcSampPulseTime[j] < 190) {
	    //cout << "Cluster match found! PMT number: " << Int_t(NPS_cal_fly_adcCounter[j]) << ", Hit pulse time: " << NPS_cal_fly_adcSampPulseTime[j] << ", Cluster time: " << NPS_cal_clusT[i] << endl;
	    read[ Int_t(NPS_cal_fly_adcCounter[j]) ] += 1;
	    if(read[ Int_t(NPS_cal_fly_adcCounter[j]) ] == 1) {
	      //cout << "Hit number: " << j << ", cluster ID: " << NPS_cal_fly_block_clusterID[ Int_t(NPS_cal_fly_adcCounter[j]) ] << ", pulse time: " << NPS_cal_fly_adcSampPulseTime[j] << ", GOOD pulse time: " << NPS_cal_fly_goodAdcPulseTime[j] << endl;
	    clusHitDiffT = NPS_cal_fly_adcSampPulseTime[j] - NPS_cal_clusT[i];
	    //cout << "Difference between hit pulse time and cluster time: " << clusHitDiffT << endl;
	    hClusHitDiffT->Fill(clusHitDiffT);
	    if(NPS_cal_clusSize[i] > sizeCut) hClusHitDiffTSizeCut->Fill(clusHitDiffT);
	    if(NPS_cal_clusE[i] > eCut) hClusHitDiffTECut->Fill(clusHitDiffT);
	    hPulseTime->Fill(NPS_cal_fly_adcSampPulseTime[j]);
	    if(NPS_cal_clusE[i] > eCut) hPulseTimeECut->Fill(NPS_cal_fly_adcSampPulseTime[j]);
	    vClusHitDiffT.push_back(clusHitDiffT);
	    //if(clusHitDiffT > 50) cout << "LARGE HIT TIME DIFFERENCE!" << endl << "Event: " << ientry << ", Hit time difference: " << clusHitDiffT <<  ", Cluster number: " << i << ", Hit number: " << j << ", PMT number: " << Int_t(NPS_cal_fly_adcCounter[j]) << ", Hit cluster ID: " << NPS_cal_fly_block_clusterID[ Int_t(NPS_cal_fly_adcCounter[j]) ] << ", Hit pulse time: " << NPS_cal_fly_adcSampPulseTime[j] << ", Good hit pulse time: " << NPS_cal_fly_goodAdcPulseTime[j] << ", Cluster time: " << NPS_cal_clusT[i] << endl; 
	    }
	  }
	}
	maxDiffT = *max_element(vClusHitDiffT.begin(), vClusHitDiffT.end());
	minDiffT = *min_element(vClusHitDiffT.begin(), vClusHitDiffT.end());
	clusTSpread = maxDiffT - minDiffT;
	//cout << "Max time diff: " << maxDiffT << ", Min time diff: " << minDiffT << ", Cluster time spread: " << clusTSpread << endl;
	hClusTSpread->Fill(clusTSpread);
	if(NPS_cal_clusSize[i] > sizeCut) hClusTSpreadSizeCut->Fill(clusTSpread);
	if(NPS_cal_clusE[i] > eCut) hClusTSpreadECut->Fill(clusTSpread);
        hClusSpreadvSize->Fill(NPS_cal_clusSize[i], clusTSpread);
	if(NPS_cal_clusSize[i] > sizeCut) hClusSpreadvSizeCut->Fill(NPS_cal_clusSize[i], clusTSpread);
	if(NPS_cal_clusE[i] < eCut) hClusSpreadvSizeLowE->Fill(NPS_cal_clusSize[i], clusTSpread);
	if(NPS_cal_clusE[i] > eCut) hClusSpreadvSizeHighE->Fill(NPS_cal_clusSize[i], clusTSpread);
	if(clusTSpread > 50) cout << "LARGE CLUSTER SPREAD!" << endl << "Event: " << ientry << ", Cluster spread: " << clusTSpread << ", Cluster number: " << i << ", Cluster time: " << NPS_cal_clusT[i] << ", Max diff time: " << maxDiffT << ", Min diff time: " << minDiffT << ", Cluster size: " << NPS_cal_clusSize[i] << endl;
	/*cout << "Time differences for event " << ientry << ", cluster " << i << ":" << endl;
	for (vector<Double_t>::iterator k = vClusHitDiffT.begin(); k != vClusHitDiffT.end(); ++k) cout << *k << ", ";
	cout << endl;*/
	vClusHitDiffT.clear();
	//cout << "Cluster difference times cleared!" << endl;
      }

      //nb = fChain->GetEntry(jentry);   nbytes += nb;
      // if (Cut(ientry) < 0) continue;
   }

   //cClusHitDiffT = new TCanvas();
   //hClusHitDiffT->Draw();
      cClusHitDiffT = new TCanvas();
      hClusHitDiffT->Draw();
      hClusHitDiffTECut->SetLineColor(kRed);
      hClusHitDiffTECut->SetFillColor(kRed);
      //hClusHitDiffTECut->Draw("same");
      hClusHitDiffTSizeCut->SetLineColor(kRed);
      hClusHitDiffTSizeCut->SetFillColor(kRed);
      //hClusHitDiffTSizeCut->Draw("same");
      gPad->SetLogy();

      //cClusTSpread = new TCanvas();
      //hClusTSpread->Draw();
      cClusTSpread = new TCanvas();
      hClusTSpread->Draw();
      hClusTSpreadECut->SetLineColor(kRed);
      hClusTSpreadECut->SetFillColor(kRed);
      //hClusTSpreadECut->Draw("same");
      hClusTSpreadSizeCut->SetLineColor(kRed);
      hClusTSpreadSizeCut->SetFillColor(kRed);
      //hClusTSpreadSizeCut->Draw("same");
      gPad->SetLogy();

      cPulseTime = new TCanvas();
      hPulseTime->Draw();
      hPulseTimeECut->SetLineColor(kRed);
      hPulseTimeECut->SetFillColor(kRed);
      //hPulseTimeECut->Draw("same");
      gPad->SetLogy();
      
      cClusSpreadvSize = new TCanvas();
      hClusSpreadvSize->Draw("colz");
      gPad->SetLogz();

      cClusSpreadvSizeCut = new TCanvas();
      hClusSpreadvSizeCut->Draw("colz");
      gPad->SetLogz();

      /*cClusSpreadvSizeLowE = new TCanvas();
      hClusSpreadvSizeLowE->Draw("colz");
      gPad->SetLogz();

      cClusSpreadvSizeHighE = new TCanvas();
      hClusSpreadvSizeHighE->Draw("colz");
      gPad->SetLogz();*/
      
      /*cClusHitDiffT->Print("1921_Cluster_Spread_Fixed.pdf(");
      cClusTSpread->Print("1921_Cluster_Spread_Fixed.pdf");
      cClusSpreadvSize->Print("1921_Cluster_Spread_Fixed.pdf");
      cClusSpreadvSizeCut->Print("1921_Cluster_Spread_Fixed.pdf");
      cPulseTime->Print("1921_Cluster_Spread_Fixed.pdf)");*/
      
}

void cluster::LoopGood()
{
   if (fChain == 0) return;

   Long64_t nentries = fChain->GetEntriesFast();
   //1000000 for 2260
   nentries = 50000;

   Int_t eventClusters;
   Double_t clusHitDiffT;
   TCanvas *cClusHitDiffT;
   TCanvas *cClusHitDiffT2;
   TH1F *hClusHitDiffT;
   TH1F *hClusHitDiffT2;
   vector<Double_t> vClusHitDiffT;
   Double_t maxDiffT;
   Double_t minDiffT;
   Double_t clusTSpread;
   TCanvas *cClusTSpread;
   TCanvas *cClusTSpread2;
   TH1F *hClusTSpread;
   TH1F *hClusTSpread2;
   TCanvas *cGoodPulseTime;
   TH1F *hGoodPulseTime;
   TCanvas *cClusSpreadvSize;
   TCanvas *cClusSpreadvSize2;
   TH2F *hClusSpreadvSize;
   TH2F *hClusSpreadvSize2;
   Double_t sizeCut = 1.0;

   hClusHitDiffT = new TH1F("", "Cluster Hit Difference Time", 200, -100, 100);
   hClusHitDiffT2 = new TH1F("", "Cluster Hit Difference Time, ClusSize>1", 200, -100, 100);
   hClusTSpread = new TH1F("", "Cluster Time Spread", 200, 0, 100);
   hClusTSpread2 = new TH1F("", "Cluster Time Spread, ClusSize>1", 200, 0, 100);
   hGoodPulseTime = new TH1F("", "Hit Pulse Time", 220, 0, 440);
   hClusSpreadvSize = new TH2F("", "Cluster Spread v Cluster Size", 19, 1, 20, 200, 0, 100);
   hClusSpreadvSize2 = new TH2F("", "Cluster Spread v Cluster Size, ClusSize>1", 18, 2, 20, 200, 0, 100);

   for (Long64_t jentry=0; jentry<nentries;jentry++) {

     if (jentry%1000 == 0) cout << jentry << " out of " << nentries << " events processed." << endl;

      Long64_t ientry = LoadTree(jentry);
      if (ientry < 0) break;
      GetEntry(ientry);

      eventClusters = NPS_cal_nclust;

      for (Int_t i = 0; i < eventClusters; i++) {

	for (Int_t j = 0; j < Ndata_NPS_cal_fly_goodAdcTdcDiffTime; j++) {

	  if (NPS_cal_fly_block_clusterID[j] == i && NPS_cal_fly_goodAdcTdcDiffTime[j]<1000) {
	    clusHitDiffT = NPS_cal_fly_goodAdcTdcDiffTime[j] - NPS_cal_clusT[i];
	    hClusHitDiffT->Fill(clusHitDiffT);
	    if (NPS_cal_clusSize[i] > sizeCut) hClusHitDiffT2->Fill(clusHitDiffT);
	    hGoodPulseTime->Fill(NPS_cal_fly_goodAdcTdcDiffTime[j]);
	    vClusHitDiffT.push_back(clusHitDiffT);
	  }
	    
	}

	maxDiffT = *max_element(vClusHitDiffT.begin(), vClusHitDiffT.end());
	minDiffT = *min_element(vClusHitDiffT.begin(), vClusHitDiffT.end());
	clusTSpread = maxDiffT - minDiffT;
	hClusTSpread->Fill(clusTSpread);
	if (NPS_cal_clusSize[i] > sizeCut) hClusTSpread2->Fill(clusTSpread);
        hClusSpreadvSize->Fill(NPS_cal_clusSize[i], clusTSpread);
	if (NPS_cal_clusSize[i] > sizeCut) hClusSpreadvSize2->Fill(NPS_cal_clusSize[i], clusTSpread);
	vClusHitDiffT.clear();

      }

   }

   cClusHitDiffT = new TCanvas();
   hClusHitDiffT->Draw();
   gPad->SetLogy();

   cClusHitDiffT2 = new TCanvas();
   hClusHitDiffT2->Draw();
   gPad->SetLogy();

   cClusTSpread = new TCanvas();
   hClusTSpread->Draw();
   gPad->SetLogy();

   cClusTSpread2 = new TCanvas();
   hClusTSpread2->Draw();
   gPad->SetLogy();

   cClusSpreadvSize = new TCanvas();
   hClusSpreadvSize->Draw("colz");
   gPad->SetLogz();
   
   cClusSpreadvSize2 = new TCanvas();
   hClusSpreadvSize2->Draw("colz");
   gPad->SetLogz();

   cGoodPulseTime = new TCanvas();
   hGoodPulseTime->Draw();
   gPad->SetLogy();

   /*cClusHitDiffT->Print("1921_Cluster_Spread_Cut=1ns.pdf(");
   cClusTSpread->Print("1921_Cluster_Spread_Cut=1ns.pdf");
   cClusSpreadvSize->Print("1921_Cluster_Spread_Cut=1ns.pdf");
   cClusSpreadvSize2->Print("1921_Cluster_Spread_Cut=1ns.pdf");
   cGoodPulseTime->Print("1921_Cluster_Spread_Cut=1ns.pdf)");*/

}

void cluster::Pair() 
{
   if (fChain == 0) return;

   Long64_t nentries = fChain->GetEntriesFast();
   //3620000 for run 2396
   nentries = 3620000;

   TCanvas *cClTimeComp;
   TH2F *hClTimeComp;
   Double_t coinTime = 150;
   Bool_t TimeCut0;
   Bool_t TimeCut1;

   hClTimeComp = new TH2F("", "", 500, -12.5, 12.5, 500, -12.5, 12.5);

   for (Long64_t jentry=0; jentry<nentries;jentry++) {

     if (jentry%1000 == 0) cout << jentry << " out of " << nentries << " events processed." << endl;

      Long64_t ientry = LoadTree(jentry);
      if (ientry < 0) break;
      GetEntry(ientry);

      TimeCut0 = (NPS_cal_clusT[0]-coinTime > -12.5 && NPS_cal_clusT[0]-coinTime < 12.5);
      TimeCut1 = (NPS_cal_clusT[1]-coinTime > -12.5 && NPS_cal_clusT[1]-coinTime < 12.5);

      if (NPS_cal_nclust == 2 && TimeCut0 && TimeCut1) {
	hClTimeComp->Fill(NPS_cal_clusT[0]-coinTime, NPS_cal_clusT[1]-coinTime);
      }

   }

   cClTimeComp = new TCanvas();
   hClTimeComp->Draw("colz");

}







void cluster::DIS(string kintgt "x60_2_LH2")
{
  if (fChain == 0) return;

  const Int_t kinSelect = 19;
  //0 -> test     1 -> beam current test     2 -> x60_2 LH2     3 -> x60_2 LD2     4-7 -> x60_4 LH2 1-4     8-13 -> x60_4 LD2 1-6    14 -> x60_4 Dummy     15 -> x60_3 LH2     16 -> x60_3 LD2     17 -> x36_5 LH2     18 -> x36_5 LD2     19 -> x50_3 LH2     20 -> x50_3 LD2     21 -> x50_2 LH2     22 -> x50_2 LD2
  //etc.

  const Int_t nkin = 23;
  const Int_t maxnruns = 30;
  Int_t nruns = 0;
  Int_t nruns_ps4 = 0;
  Long64_t nentries[maxnruns] = {0};
  Long64_t scal_entries[maxnruns] = {0};
  UInt_t fEvtNum;
  UInt_t prev_fEvtNum;
  TString rootFile;
  TString runTree;
  TString runScalerTree;
  string kinematic[nkin] = {"test", "beam_current_test", "x60_2_LH2", "x60_2_LD2", "x60_4_LH2_1", "x60_4_LH2_2", "x60_4_LH2_3", "x60_4_LH2_4", "x60_4_LD2_1", "x60_4_LD2_2", "x60_4_LD2_3", "x60_4_LD2_4", "x60_4_LD2_5", "x60_4_LD2_6", "x60_4_Dummy", "x60_3_LH2", "x60_3_LD2", "x36_5_LH2", "x36_5_LD2", "x50_3_LH2", "x50_3_LD2", "x50_2_LH2", "x50_2_LD2"};
  Int_t runNumber[maxnruns] = {0};

    //x60_2 LH2
    //{3409, 3454, 3455, 3564, 3592, 3625, 3662,/* 3508,*/   //ps4=0
    //3407, 3452, 3563, 3507}; //ps3=0

    //x60_2 LD2
    //{3400, 3474, 3523, 3556, 3602, 3635,   //ps4=0
    //3399, 3473, 3522, 3555};   //ps3=0

    //x60_2' LH2
    //{3427, 3531, 3609, 3642, //ps4=0
    //3530, //ps3=0
    //3425, 3483}; //ps3=2
  
    //x60_2' LD2
    //{3442, 3499, 3546, 3578, 3619, 3654, //ps4=0
    //3441, 3498, 3544, 3577}; //ps3=0

    //x50_2' LH2
    //{3788, 3840}; //ps4=0

    //x50_2' LD2
  //{3804, 3856}; //ps4=0

  //x50_2'' LH2
  //{3814, 3862}; //ps4=0

  //x50_2'' LD2
  //{3828, //ps4=0
    //3879}; //ps4=2
  //Also run 3878, but it's only 5 minutes, so not really worth including

    //x60_3a LH2
    //{4059, 4110, 4150, 4187};   //ps4=0


  Double_t charge[maxnruns] = {0};

    //x60_2 LH2
    //{43.14, 16.15, 22.24, 48.14, 44.25, 45.97, 44.61,/*, 40.64*/   //ps4=0
    //40.8, 34.57, 32.38, 26.82}; //ps3=0

    //x60_2 LD2
    //{24.12, 22.22, 21.96, 21.47, 21.44, 23.32,  //ps4=0
    //18.44, 17.84, 15.99, 23.15}; //ps3=0

    //x60_2' LH2
    //{45.24, 45.49, 43.85, 43.3, //ps4=0
    //32.19, //ps3=0
    //35.46, 34.7}; //ps3=2

    //x60_2' LD2
    //{12.96, 22.68, 23.57, 22.13, 19.43, 22.78, //ps4=0
    //20.81, 20.05, 17.79, 21.49}; //ps3=0

    //x50_2' LH2
    //{23.68, 21.62}; //ps4=0

    //x50_2' LD2
    //{8.55, 10.97}; //ps4=0

  //x50_2'' LH2
  //  {19.28, 18.84}; //ps4=0

  //x50_2'' LD2
  //  {12.94, //ps4=0
  //11.6}; //ps4=2

    //x60_3a LH2
    //{23.37, 22.25, 22.07, 22.55}; //ps4=0

  Int_t trigger[maxnruns] = {0};
  Int_t ps[maxnruns] = {-1};

    //x60_2 LH2
    //{0, 0, 0, 0, 0, 0, 0,/* 0,*/ //ps4=0
    //0, 0, 0, 0}; //ps3=0

    //x60_2 LD2
    //{0, 0, 0, 0, 0, 0, // ps4=0
    //0, 0, 0, 0}; //ps3=0

    //x60_2' LH2
    //{0, 0, 0, 0, //ps4=0
    //0, //ps3=0
    //2, 2}; //ps3=2

    //x60_2' LD2
    //{0, 0, 0, 0, 0, 0, //ps4=0
    //0, 0, 0, 0}; //ps3=0

    //x50_2' LH2
    //{0, 0}; //ps4=0

    //x50_2' LD2
  //{0, 0}; //ps4=0

  //x50_2'' LH2
  //{0, 0}; //ps4=0

  //x50_2'' LD2
  //{0, //ps4=0
    //  2}; //ps4=2

  Int_t psMult[maxnruns] = {0};
  TChain * chT[maxnruns]; //chain for data trees T
  TChain * chTSH[maxnruns]; //chain for scaler trees TSH
  Int_t lastScalerRead[maxnruns] = {0};
  Int_t scalerErrorCount[maxnruns] = {0};
  Long64_t genEDTMevt[maxnruns] = {0};
  Long64_t prevEDTMevt[maxnruns] = {0};
  Long64_t accEDTMevt[maxnruns] = {0};
  Double_t LT[maxnruns] = {0};
  Double_t DISevt[maxnruns] = {0};
  Double_t nNoCerCut[maxnruns] = {0};
  Double_t nNoDeltaCut[maxnruns] = {0};
  Double_t nNoCalCut[maxnruns] = {0};
  Double_t nNoCalTrackCut[maxnruns] = {0};
  Double_t CerCutEffect[maxnruns];
  Double_t DeltaCutEffect[maxnruns];
  Double_t CalCutEffect[maxnruns];
  Double_t CalTrackCutEffect[maxnruns];
  Double_t expectedGoodElectron[maxnruns] = {0};
  Double_t actualGoodElectron[maxnruns] = {0};
  Double_t trackingEfficiency[maxnruns] = {0};
  Double_t normDISevt[maxnruns] = {0};
  Double_t sigmaNormDISevt[maxnruns] = {0};
  TCanvas *cDISevt;
  TGraphErrors *gDISevt_ps3;
  TGraphErrors *gDISevt_ps4;
  TMultiGraph *mgDISevt;
  Double_t avg_all;
  TLine *lavg;
  TF1 *fit1;
  Bool_t cerCut;
  Bool_t deltaCut;
  Bool_t calCut;
  Bool_t calTrackCut;
  Bool_t thetaCut;
  Bool_t phiCut;
  Bool_t zReactCut;


  gDISevt_ps4 = new TGraphErrors();
  gDISevt_ps3 = new TGraphErrors();
  mgDISevt = new TMultiGraph();
 
  fstream runList;
  //string line;

  runList.open(Form("runlists/DIS/%s.txt", kintgt.c_str()));
  cout << "Run list for " << kinematic[kinSelect] << " opened." << endl;

  for(Int_t i = 0; i < maxnruns; i++) {
    
    /*getline(runList, line);
      if(line[0] == '#') continue;*/
    runList >> runNumber[i] >> charge[i] >> trigger[i] >> ps[i];
    if (runNumber[i] != 0) nruns++;
    if (trigger[i] == 4) nruns_ps4++;

    if (runList.eof()) break;
  }

  cout << "Run list data loaded." << endl;

  runList.close();
  
  cout << "Run list closed." << endl;
  cout << "Number of runs: " << nruns << endl;
  cout << "Number of ps4 runs: " << nruns_ps4 << endl;

  //Start run loop

  for (Int_t i = 0; i < nruns; i++) {

    rootFile = Form("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim%i_1_-1.root_2nd", runNumber[i]);

    if (gSystem->AccessPathName(rootFile)!=0) {
      rootFile = Form("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim%i_1_-1.root", runNumber[i]);
    }

    TFile *f[i] = new TFile(rootFile);
    f[i]->Print();
    TTree *scalTree=(TTree*)f[i]->Get("TSH");
    
    //Loop through scaler trees for each run at kinematic/target setting
    //chTSH[i] = new TChain("TSH", "");
    
    //runScalerTree = Form("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_%i*.root/TSH", runNumber[i]);
    //chTSH[i]->Add(runScalerTree, 0);

    cout << "Loaded scaler tree for run " << i+1 << endl;
    cluster::ScalInit(scalTree);
    cout << "Scaler tree for run " << i+1 << " initialized" << endl;
    
    scal_entries[i] = fChain->GetEntriesFast();
    //scal_entries[i] = 100;
    cout << "Scaler entries in run " << i+1 << ": " << scal_entries[i] << endl;

    psMult[i] = Int_t(TMath::Power(2, ps[i]-1)) + 1;

    //cout << "Ignoring end-of-run scaler readouts" << endl;

    for (Long64_t jentry=0; jentry<scal_entries[i]; jentry++) {
      //Loop through scaler events in each run
      if (jentry%1000 == 0)
	cout << jentry << " out of " << scal_entries[i] << " events in run " << i+1 << " of " << nruns <<" processed." << endl;

      Long64_t ientry = LoadTree(jentry);
      if (ientry < 0) break;
      GetEntry(jentry);
      
      //if (H_EDTM_scaler > 500000) continue;
      if (H_EDTM_scaler - prevEDTMevt[i] < 10000) {
	genEDTMevt[i] += (H_EDTM_scaler - prevEDTMevt[i]);
      }

      else {
	scalerErrorCount[i]++;
	cout << "Discrepancy in scaler counts detected. Difference from previous EDTM scaler readout is " << genEDTMevt[i] - prevEDTMevt[i] << ". Number of scaler errors: " << scalerErrorCount[i] << "." << endl;
      }

      lastScalerRead[i] = Scal_evNum; 
      //if (Int_t(Scal_evNum)%13000 == 0) cout << "evt num " << lastScalerRead[i] << " - EDTM events: " << genEDTMevt[i] << endl;
      
      prevEDTMevt[i] = H_EDTM_scaler;
    } //End scaler event loop

    cout << genEDTMevt[i] << " EDTM scalers in run " << i+1 << ". Estimated " << 80*scalerErrorCount[i] << " EDTM scalers lost due to scaler errors." << endl;
    
    TTree *evtTree=(TTree*)f[i]->Get("T");


    /*} //End scaler tree loop

  //Start data tree loop

  for (Int_t i = 0; i < nruns; i++) {*/
    //Loop through data trees for runs at kinematic/target setting
    //chT[i] = new TChain("T", "");

    //runTree = Form("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_%i*.root?#T", runNumber[i]);
    //chT[i]->Add(runTree, 0);
    
    //x60_2 LH2 ps4=0
    /*if (i == 0) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3409*.root/T", 0);
    if (i == 1) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3454*.root/T", 0);
    if (i == 2) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3455*.root/T", 0);
    if (i == 3) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3564*.root/T", 0);
    if (i == 4) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3592*.root/T", 0);
    if (i == 5) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3625*.root/T", 0);
    if (i == 6) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3662*.root/T", 0);
    //if (i == 7) chT[i]->Add("3508/T, 0");

    //x60_2 LH2 ps3=0
    if (i == 7) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3407*.root/T", 0);
    if (i == 8) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3452*.root/T", 0);
    if (i == 9) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3563*.root/T", 0);
    if (i == 10) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3507*.root/T", 0);*/

    //----------------------//

    //x60_2 LD2 ps4=0
    /*if (i == 0) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3400*.root/T", 0);
    if (i == 1) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3474*.root/T", 0);
    if (i == 2) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3523*.root/T", 0);
    if (i == 3) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3556*.root/T", 0);
    if (i == 4) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3602*.root/T", 0);
    if (i == 5) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3635*.root/T", 0);

    //x60_2 LD2 ps3=0
    if (i == 6) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3399*.root/T", 0);
    if (i == 7) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3473*.root/T", 0);
    if (i == 8) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3522*.root/T", 0);
    if (i == 9) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3555*.root/T", 0);*/

    //----------------------//

    //x60_2' LH2 ps4=0
    /*if (i == 0) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3427*.root/T", 0);
    if (i == 1) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3531*.root/T", 0);
    if (i == 2) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3609*.root/T", 0);
    if (i == 3) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3642*.root/T", 0);

    //x60_2' LH2 ps3=0
    if (i == 4) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3530*.root/T", 0);

    //x60_2' LH2 ps3=2
    if (i == 5) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3425*.root/T", 0);
    if (i == 6) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3483*.root/T", 0);*/

    //----------------------//

    //x60_2' LD2 ps4=0
    /*if (i == 0) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3442*.root/T", 0);
    if (i == 1) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3499*.root/T", 0);
    if (i == 2) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3546*.root/T", 0);
    if (i == 3) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3578*.root/T", 0);
    if (i == 4) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3619*.root/T", 0);
    if (i == 5) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3654*.root/T", 0);

    //x60_2' LD2 ps3=0
    if (i == 6) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3441*.root/T", 0);
    if (i == 7) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3498*.root/T", 0);
    if (i == 8) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3544*.root/T", 0);
    if (i == 9) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3577*.root/T", 0);*/
    
    //----------------------//

    //x50_2' LH2 ps4=0
    /*if (i == 0) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3788*.root/T", 0);
      if (i == 1) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3840*.root/T", 0);*/

    //---------------------//

    //x50_2' LD2 ps4=0
    /*if (i == 0) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3804*.root/T", 0);
      if (i == 1) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3856*.root/T", 0);*/

    //--------------------//
    
    //x50_2'' LH2 ps4=0
    /*if (i == 0) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3814*.root/T", 0);
      if (i == 1) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3862*.root/T", 0);*/

    //--------------------//

    //x50_2'' LD2 ps4=0
    /*if (i == 0) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3828*.root/T", 0);

    //x50_2'' LD2 ps4=2
    if (i == 1) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3879*.root/T", 0);*/

    //-------------------//

    //x60_3a LH2 ps4=0
    /*if (i == 0) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_4059*.root/T", 0);
    if (i == 1) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_4110*.root/T", 0);
    if (i == 2) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_4150*.root/T", 0);
    if (i == 3) chT[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_4187*.root/T", 0);*/

    cout << "Loaded data tree for run " << i+1 << endl;
    cluster::Init(evtTree);
    cout << "Data tree for run " << i+1 << " initialized" << endl;
    
    nentries[i] = fChain->GetEntriesFast();
    if (nentries[i] < 1) {
      cout << "No entries found in run " << runNumber[i] << endl;
      break;
    }
    //nentries[i] = 10000;
    cout << "Entries in run " << i+1 << ": " << nentries[i] << endl;

    //psMult[i] = Int_t(TMath::Power(2, ps[i]-1)) + 1;
    //Already done in scaler loop

    for (Long64_t jentry=0; jentry<nentries[i]; jentry++) {
      //Loop through events in each run
      if (jentry%10000 == 0)
	cout << jentry << " out of " << nentries[i] << " events in run " << i+1 << " of " << nruns <<" processed." << endl;

      Long64_t ientry = LoadTree(jentry);
      if (ientry < 0) break;
      GetEntry(jentry);

      //Define cuts
      //These could maybe be moved out of the event loop? Unsure
      cerCut = H_cer_npeSum > 0.7;
      deltaCut = abs(H_gtr_dp) <= 8.;
      calCut = H_cal_etotnorm > 0.6;
      calTrackCut = H_cal_etottracknorm > 0.6;
      //Using gtr for theta and phi cuts for now. Might be better to use angles from primary kinematics but not sure. zReact cut requires gtr so hopefully this makes sense.
      thetaCut = abs(H_gtr_th) < 0.08;
      phiCut = abs(H_gtr_ph) < 0.04;
      zReactCut = H_gtr_index > -1 && abs(H_react_z) < 4.;
      
      
      fEvtNum = fEvtHdr_fEvtNum;
      if (fEvtNum == prev_fEvtNum) {
	cout << "Event " << fEvtNum << " double-read!!!" << endl;
	cout << "Skipping double-read event." << endl;
	continue;
      }

      //count accepted EDTM and remove from analysis
      if (T_hms_hEDTM_tdcTimeRaw > 0. && jentry <= lastScalerRead[i]) {
	accEDTMevt[i]++;
	continue;
      }
      
      //if (jentry % 13000 == 0) cout << "Event # " << jentry << ", EDTM event count: " << accEDTMevt[i] << endl;

      //HMS cuts on NPE from Cerenkov, delta, etotnorm and etottracknorm
      //Cut on zreact
      //Find # of events which pass all cuts except cut of interest
      //Divide # of events which pass all cuts by this ^ value to find effect of cut of interest
      //e.g. DISevt/nNoCerCut shows effectiveness of Cerenkov cut
      //Passes cuts -> record electron in HMS
      if (deltaCut && calCut && calTrackCut) nNoCerCut[i]++;
      if (cerCut && calCut && calTrackCut) nNoDeltaCut[i]++;
      if (cerCut && deltaCut && calTrackCut) nNoCalCut[i]++;
      if (cerCut && deltaCut && calCut) nNoCalTrackCut[i]++;
      if (cerCut && deltaCut && calCut && calTrackCut && thetaCut && phiCut && zReactCut) DISevt[i]++;
      //DC tracking efficiency calculations
      if (H_hod_goodscinhit == 1. && H_hod_betanotrack > 0.85 && H_hod_betanotrack < 1. && calCut && cerCut) {
	expectedGoodElectron[i]++;
	if (H_dc_ntrack > 0.) actualGoodElectron[i]++;
      }

      prev_fEvtNum = fEvtHdr_fEvtNum;

    } // end event loop

    //Calculate quantities for each run

    LT[i] = Double_t(psMult[i] * accEDTMevt[i]) / genEDTMevt[i];
    CerCutEffect[i] = DISevt[i]/nNoCerCut[i];
    DeltaCutEffect[i] = DISevt[i]/nNoDeltaCut[i];
    CalCutEffect[i] = DISevt[i]/nNoCalCut[i];
    CalTrackCutEffect[i] = DISevt[i]/nNoCalTrackCut[i];
    trackingEfficiency[i] = actualGoodElectron[i] / expectedGoodElectron[i];
    normDISevt[i] = Double_t(DISevt[i] * psMult[i]) / (trackingEfficiency[i] * charge[i] * LT[i]);
    sigmaNormDISevt[i] = normDISevt[i] * TMath::Sqrt(1/DISevt[i] + 1/actualGoodElectron[i] + 1/expectedGoodElectron[i]);

    if (i < nruns_ps4) {
      gDISevt_ps4->SetPoint(i, runNumber[i], normDISevt[i]);
      gDISevt_ps4->SetPointError(i, 0, sigmaNormDISevt[i]);
    }
    
  } // end run loop

  //avg_all = (gDISevt_ps4->GetMean(2) * nruns_ps4 + gDISevt_ps3->GetMean(2) * (nruns-nruns_ps4)) / nruns;  //Average over all runs, ps3 and ps4
  //Right now, the ps3 have too high of a yield, so we're excluding them from the average. Average is just ps4 runs
  fit1 = new TF1("fit1", "pol0");
  //fit1->SetParameter(0, 20000.); //highly dependent on kinematic, target
  gDISevt_ps4->Fit("fit1");
  avg_all = fit1->GetParameter(0);

  for (Int_t i = 0; i < nruns; i++) {
    if (i < nruns_ps4) {
      gDISevt_ps4->SetPoint(i, runNumber[i], normDISevt[i] / avg_all);
      gDISevt_ps4->SetPointError(i, 0, sigmaNormDISevt[i] / avg_all);
    }
    
    else { 
      gDISevt_ps3->SetPoint(i - nruns_ps4, runNumber[i], normDISevt[i] / avg_all);
      gDISevt_ps3->SetPointError(i - nruns_ps4, 0, sigmaNormDISevt[i] / avg_all);
    }

    cout << "Run " << i+1  << " of " << nruns << ":" << endl;
    cout << "Run number: " << runNumber[i] << endl;
    cout << "Trigger: hTRIG" << trigger[i] << endl;
    cout << "Prescale: " << ps[i] << endl;
    cout << "Prescale mult: " << psMult[i] << endl;
    cout << "Charge: " << charge[i] << endl;
    cout << "EDTM scalers generated: " << genEDTMevt[i] << endl;
    cout << "EDTM scalers generated, compensating for scaler errors: " << genEDTMevt[i] + (80*scalerErrorCount[i]) << endl;
    cout << "Accepted EDTM events: " << accEDTMevt[i] << endl;
    cout << "Livetime: " << LT[i] << endl;
    cout << "Livetime, compensating for scaler errors: " << Double_t(psMult[i] * accEDTMevt[i]) / (genEDTMevt[i] + (80*scalerErrorCount[i])) << endl;
    cout << "Total events: " << nentries[i] << endl;
    cout << "DISevt: " << DISevt[i] << endl;
    cout << "# evt passing w/o Cer cut: " << nNoCerCut[i] << endl;
    cout << "Cer cut effect: " << (1-CerCutEffect[i]) * 100 << "% of events removed" << endl;
    cout << "# evt passing w/o Delta cut: " << nNoDeltaCut[i] << endl;
    cout << "Delta cut effect: " << (1-DeltaCutEffect[i]) * 100 << "% of events removed" << endl;
    cout << "# evt passing w/o Cal cut: " << nNoCalCut[i] << endl;
    cout << "Cal cut effect: " << (1-CalCutEffect[i]) * 100 << "% of events removed" << endl;
    cout << "# evt passing w/o Cal cut w/ track: " << nNoCalTrackCut[i] << endl;
    cout << "Cal cut w/ track effect: " << (1-CalTrackCutEffect[i]) * 100 << "% of events removed" << endl;
    cout << "expected e- w/ track: " << expectedGoodElectron[i] << endl;
    cout << "actual e- w/ track: " << actualGoodElectron[i] << endl;
    cout << "DC tracking efficiency: " << trackingEfficiency[i] << endl;
    cout << "Normalized DISevt: " << normDISevt[i] << endl;
    cout << endl << endl;
  }

  cDISevt = new TCanvas();
  gDISevt_ps4->SetMarkerStyle(20);
  gDISevt_ps4->SetMarkerSize(1);
  gDISevt_ps3->SetMarkerStyle(24);
  gDISevt_ps3->SetMarkerSize(1);
  //gDISevt_ps3->SetMarkerColor(kBlue);
  //gDISevt_ps3->SetLineColor(kBlue);
  mgDISevt->Add(gDISevt_ps4);
  mgDISevt->Add(gDISevt_ps3);
  mgDISevt->SetTitle(Form("Electron Yield %s;Run Number;Events/average of ps4 runs", kinematic[kinSelect].c_str()));
  mgDISevt->Draw("AP");
  mgDISevt->GetYaxis()->SetTitleOffset(1.45);
  gPad->SetGridy();
  lavg = new TLine(mgDISevt->GetXaxis()->GetBinLowEdge(mgDISevt->GetXaxis()->GetFirst()), 1, mgDISevt->GetXaxis()->GetBinUpEdge(mgDISevt->GetXaxis()->GetLast()), 1);
  //lavg = new TLine(*min_element(runNumber, runNumber+nruns), 1, *max_element(runNumber, runNumber+nruns), 1);
  lavg->Draw();
  /*lplus = new TLine(*min_element(runNumber, runNumber+nruns), 1.01*avg_all, *max_element(runNumber, runNumber+nruns), 1.01*avg_all);
  lplus->Draw();
  lplus->SetLineColor(kRed);
  lminus = new TLine(*min_element(runNumber, runNumber+nruns), 0.99*avg_all, *max_element(runNumber, runNumber+nruns), 0.99*avg_all);
  lminus->Draw();
  lminus->SetLineColor(kRed);*/
  TLegend *leg = new TLegend(0.75, 0.8, 0.9, 0.9);
  leg->AddEntry(gDISevt_ps4, "ps4 runs", "pe");
  leg->AddEntry(gDISevt_ps3, "ps3 runs", "pe");
  //leg->AddEntry(lavg, "Average yield", "l");
  //leg->AddEntry(lplus, "Average +-1%", "l");
  leg->Draw();

  //Write output and summary files

  ofstream output;
  ofstream summary;
  
  output.open(Form("runlists/DIS/yields/%s_yield.txt", kinematic[kinSelect].c_str()));

  cout << "Opened output file " << Form("%s_yield.txt", kinematic[kinSelect].c_str()) << endl;

  for (Int_t i = 0; i < nruns; i++) {
    output << runNumber[i] << "\t" << normDISevt[i] << "\t" << sigmaNormDISevt[i] << "\t" << normDISevt[i] / avg_all << "\t" << sigmaNormDISevt[i] / avg_all << "\t" << trigger[i] << endl;   
  }

  /*
    for (Int_t i = 0; i < gDISevt_ps4->GetN(); i++) {
    output << gDISevt_ps4->GetPointX(i) << "\t" << gDISevt_ps4->GetPointY(i) << "\t" << gDISevt_ps4->getErrorY(i) << "\t4" << endl;
}
    for (Int_t i = 0; i < gDISevt_ps3->GetN(); i++) {
    output << gDISevt_ps3->GetPointX(i) << "\t" << gDISevt_ps3->GetPointY(i) << "\t" << gDISevt_ps3->GetErrorY(i) << "\t3" << endl;
    }*/

  output << Form("Avg yield for %s (ps4 runs only): ", kinematic[kinSelect].c_str()) << avg_all << endl;

  output.close();

  cout << "Data written to output file and file closed." << endl;

  summary.open(Form("runlists/DIS/summaries/%s_summary.txt", kinematic[kinSelect].c_str()));

  cout << "Opened summary file " << Form("%s_summary.txt", kinematic[kinSelect].c_str()) << endl;

  summary << "Cut effects are in terms of portion of events removed by that cut" << endl;
  summary << "Run number\t% of avg evt\tError\tTrig\tps\tCharge\tLivetime\tTot evt\tDIS yield\tCer cut effect\tDelta cut effect\tCal cut effect\tCaltr cut effect\tDC tr eff\tNorm DIS yield" << endl;
  
  for (Int_t i = 0; i < gDISevt_ps4->GetN(); i++) {
    summary << gDISevt_ps4->GetPointX(i) << "\t" << gDISevt_ps4->GetPointY(i) << "\t" << gDISevt_ps4->GetErrorY(i) << "\t" << trigger[i] << "\t" << ps[i] << "\t" << charge[i] << "\t" << LT[i] << "\t" << nentries[i] << "\t" << DISevt[i] << "\t" << 1-CerCutEffect[i] << "\t" << 1-DeltaCutEffect[i] << "\t" << 1-CalCutEffect[i] << "\t" << 1-CalTrackCutEffect[i] << "\t" << trackingEfficiency[i] << "\t" << normDISevt[i] << endl;
  }

  for (Int_t i = 0; i < gDISevt_ps3->GetN(); i++) {
    Int_t i_ps3 = i + nruns_ps4;
    summary << gDISevt_ps3->GetPointX(i) << "\t" << gDISevt_ps3->GetPointY(i) << "\t" << gDISevt_ps3->GetErrorY(i) << "\t" << trigger[i_ps3] << "\t" << ps[i_ps3] << "\t" << charge[i_ps3] << "\t" << LT[i_ps3] << "\t" << nentries[i_ps3] << "\t" << DISevt[i_ps3] << "\t" << 1-CerCutEffect[i_ps3] << "\t" << 1-DeltaCutEffect[i_ps3] << "\t" << 1-CalCutEffect[i_ps3] << "\t" << 1-CalTrackCutEffect[i_ps3] << "\t" << trackingEfficiency[i_ps3] << "\t" << normDISevt[i_ps3] << endl;
  }

  summary << Form("Avg yield for %s (ps4 runs only): ", kinematic[kinSelect].c_str()) << avg_all << endl;

  summary.close();

  cout << "Data written to summary file and file closed." << endl;

}

 //Scaler loop

  /* for (Int_t i = 0; i < nruns; i++) {
    chTSH[i] = new TChain("TSH","");

    //x60_2 LH2 ps4=0
    if (i == 0) chTSH[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3409*.root/TSH", 0);
    if (i == 1) chTSH[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3454*.root/TSH", 0);
    if (i == 2) chTSH[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3455*.root/TSH", 0);
    if (i == 3) chTSH[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3564*.root/TSH", 0);
    if (i == 4) chTSH[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3592*.root/TSH", 0);
    if (i == 5) chTSH[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3625*.root/TSH", 0);
    if (i == 6) chTSH[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3662*.root/TSH", 0);
    //if (i == 7) chTSH[i]->Add("3508/T, 0");

    //x60_2 LH2 ps3=0
    if (i == 0) chTSH[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3407*.root/TSH", 0);
    if (i == 1) chTSH[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3452*.root/TSH", 0);
    if (i == 2) chTSH[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3563*.root/TSH", 0);

    //x60_2 LD2 ps4=0
    if (i == 0) chTSH[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3400*.root/TSH", 0);
    if (i == 1) chTSH[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3474*.root/TSH", 0);
    if (i == 2) chTSH[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3523*.root/TSH", 0);
    if (i == 3) chTSH[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3556*.root/TSH", 0);
    if (i == 4) chTSH[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3635*.root/TSH", 0);
    if (i == 5) chTSH[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3602*.root/TSH", 0);

    //x60_2 LD2 ps3=0
    if (i == 0) chTSH[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3399*.root/TSH", 0);
    if (i == 1) chTSH[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3473*.root/TSH", 0);
    if (i == 2) chTSH[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3522*.root/TSH", 0);
    //if (i == 3) chTSH[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_3555*.root/TSH", 0);

    //x60_3a LH2 ps4=0
    if (i == 0) chTSH[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_4059*.root/TSH", 0);
    if (i == 1) chTSH[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_4110*.root/TSH", 0);
    if (i == 2) chTSH[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_4150*.root/TSH", 0);
    if (i == 3) chTSH[i]->Add("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_4187*.root/TSH", 0);

    cout << "Loaded sclaer tree for run " << i+1 << endl;
    Double_t Scal_evNum;
    chTSH[i]->SetBranchAddress("evNumber", &Scal_evNum);
    Double_t Scal_BCM4A_charge;
    chTSH[i]->SetBranchAddress("H.BCM4A.scalerCharge", &Scal_BCM4A_charge);
    Double_t Scal_BCM4A_current;
    chTSH[i]->SetBranchAddress("H.BCM4A.scalerCurrent", &Scal_BCM4A_current);
    Double_t Scal_BCM4C_charge;
    chTSH[i]->SetBranchAddress("H.BCM4C.scalerCharge", &Scal_BCM4C_charge);
    Double_t Scal_BCM4C_current;
    chTSH[i]->SetBranchAddress("H.BCM4C.scalerCurrent", &Scal_BCM4C_current);
    Double_t Scal_BCM1_current;
    chTSH[i]->SetBranchAddress("H.BCM1.scalerCharge", &Scal_BCM1_charge);
    Double_t Scal_BCM1_current;
    chTSH[i]->SetBranchAddress("H.BCM1.scalerCurrent", &Scal_BCM1_current);
    Double_t Scal_BCM2_charge;
    chTSH[i]->SetBranchAddress("H.BCM2.scalerCharge", &Scal_BCM2_charge);
    Double_t Scal_BCM2_current;
    chTSH[i]->SetBranchAddress("H.BCM2.scalerCurrent", &Scal_BCM2_current);

    Double_t Scal_time;
    chTSH[i]->SetBranchAddress("H.1MHz.scalerTime", &Scal_time);
    Double_t hS1X_scaler;
    chTSH[i]->SetBranchAddress("H.S1X.scaler", &S1X_scaler);  //HMS S1X
    Double_t hTRIG1_scaler;
    chTSH[i]->SetBranchAddress("H.hTRIG1.scaler", &hTRIG1_scaler); //HMS 3/4?
    Double_t hTRIG3_scaler;
    chTSH[i]->SetBranchAddress("H.hTRIG3.scaler", &hTRIG3_scaler); //HMS EL-CLEAN?
    Double_t hTRIG4_scaler;
    chTSH[i]->SetBranchAddress("H.hTRIG4.scaler", &hTRIG4_scaler); //HMS EL-REAL
    Double_t hEDTM_scaler;
    chTSH[i]->SetBranchAddress("H.EDTM.scaler", &HEDTM_scaler); //HMS EDTM
    cout << "Scaler tree for run " << i+1 << " initialized" << endl;
    
    
    scal_entries = chTSH[i]->GetEntriesFast();
    //nentries[i] = 50000;
    cout << "Entries in run " << i+1 << ": " << nentries[i] << endl;

    }*/

void cluster::GraphDIS(Int_t targetSelect = 0) 
{

  //const Int_t targetSelect = 0; //0 -> LH2     1 -> LD2     2 -> Dummy
  string target[3] = {"LH2", "LD2", "Dummy"};
  const Int_t maxnruns = 5000;
  Int_t nruns = 0;
  Int_t runNumber[maxnruns] = {0};
  Double_t normDISevt[maxnruns] = {0};
  Double_t sigmaNormDISevt[maxnruns] = {0};
  Double_t relNormDISevt[maxnruns] = {0};
  Double_t sigmaRelNormDISevt[maxnruns] = {0};
  Int_t trigger[maxnruns] = {0};
  Int_t ps4npoint = 0;
  Int_t ps3npoint = 0;
  TCanvas *cDISevt;
  TGraphErrors *gDISevt_ps4;
  TGraphErrors *gDISevt_ps3;
  TMultiGraph *mgDISevt;
  TCanvas *cRelDISevt;
  TGraphErrors *gRelDISevt_ps4;
  TGraphErrors *gRelDISevt_ps3;
  TMultiGraph *mgRelDISevt;
  TLine *lavg;
  const Int_t nkin = 6;
  TLine *lKin[nkin];
  TLine *lRelKin[nkin];
  Int_t kinEndRun[nkin] = {3667, 3988, 4568, 4215, 4045, 3882};


  fstream runList;

  runList.open(Form("runlists/DIS/%s_all.txt", target[targetSelect].c_str()));

  for(Int_t i = 0; i < maxnruns; i++) {

    runList >> runNumber[i] >> normDISevt[i] >> sigmaNormDISevt[i] >> relNormDISevt[i] >> sigmaRelNormDISevt[i] >> trigger[i];
    if (runNumber[i] != 0) nruns++;

    if (runList.eof()) break;
  }

  cout << "Run list data loaded." << endl;

  runList.close();

  gDISevt_ps4 = new TGraphErrors();
  gDISevt_ps3 = new TGraphErrors();
  mgDISevt = new TMultiGraph();
  gRelDISevt_ps4 = new TGraphErrors();
  gRelDISevt_ps3 = new TGraphErrors();
  mgRelDISevt = new TMultiGraph();

  for (Int_t i = 0; i < nruns; i++) {
    if (trigger[i] == 4) {
      gDISevt_ps4->SetPoint(ps4npoint, runNumber[i], normDISevt[i]);
      gDISevt_ps4->SetPointError(ps4npoint, 0, sigmaNormDISevt[i]);
      gRelDISevt_ps4->SetPoint(ps4npoint, runNumber[i], relNormDISevt[i]);
      gRelDISevt_ps4->SetPointError(ps4npoint, 0, sigmaRelNormDISevt[i]);
      ps4npoint++;
    }

    else if (trigger[i] == 3) {
      gDISevt_ps3->SetPoint(ps3npoint, runNumber[i], normDISevt[i]);
      gDISevt_ps3->SetPointError(ps3npoint, 0, sigmaNormDISevt[i]);
      gRelDISevt_ps3->SetPoint(ps3npoint, runNumber[i], relNormDISevt[i]);
      gRelDISevt_ps3->SetPointError(ps3npoint, 0, sigmaRelNormDISevt[i]);
      ps3npoint++;
    }
  }

  cDISevt = new TCanvas();
  gDISevt_ps4->SetMarkerStyle(20);
  gDISevt_ps4->SetMarkerSize(2);
  gDISevt_ps3->SetMarkerStyle(24);
  gDISevt_ps3->SetMarkerSize(2);
  mgDISevt->Add(gDISevt_ps4);
  mgDISevt->Add(gDISevt_ps3);
  mgDISevt->SetTitle(Form("Electron Yield: %s;Run Number;Charge Normalized Events [1/mC]", target[targetSelect].c_str()));
  mgDISevt->Draw("AP");
  mgDISevt->GetYaxis()->SetTitleOffset(1.45);
  gPad->SetGridy();
  //gPad->SetLogy();
  for (Int_t i = 0; i < nkin; i++) {
    lKin[i] = new TLine(kinEndRun[i]+0.5, mgDISevt->GetYaxis()->GetBinLowEdge(mgDISevt->GetYaxis()->GetFirst()), kinEndRun[i]+0.5, mgDISevt->GetYaxis()->GetBinUpEdge(mgDISevt->GetYaxis()->GetLast()));
    lKin[i]->Draw();
    lKin[i]->SetLineStyle(2);
  }
  TLegend *leg = new TLegend(0.75, 0.8, 0.9, 0.9);
  leg->AddEntry(gDISevt_ps4, "ps4 runs", "pe");
  leg->AddEntry(gDISevt_ps3, "ps3 runs", "pe");
  leg->Draw();

  cRelDISevt = new TCanvas();
  gRelDISevt_ps4->SetMarkerStyle(20);
  gRelDISevt_ps4->SetMarkerSize(2);
  gRelDISevt_ps3->SetMarkerStyle(24);
  gRelDISevt_ps3->SetMarkerSize(2);
  mgRelDISevt->Add(gRelDISevt_ps4);
  mgRelDISevt->Add(gRelDISevt_ps3);
  mgRelDISevt->SetTitle(Form("Relative Electron Yield: %s;Run Number;ps4 Events/Kinematic Average", target[targetSelect].c_str()));
  mgRelDISevt->Draw("AP");
  gPad->SetGridy();
  lavg = new TLine(mgRelDISevt->GetXaxis()->GetBinLowEdge(mgRelDISevt->GetXaxis()->GetFirst()), 1, mgRelDISevt->GetXaxis()->GetBinUpEdge(mgRelDISevt->GetXaxis()->GetLast()), 1);
  lavg->Draw();
  for (Int_t i = 0; i < nkin; i++) {
    lRelKin[i] = new TLine(kinEndRun[i]+0.5, mgRelDISevt->GetYaxis()->GetBinLowEdge(mgRelDISevt->GetYaxis()->GetFirst()), kinEndRun[i]+0.5, mgRelDISevt->GetYaxis()->GetBinUpEdge(mgRelDISevt->GetYaxis()->GetLast()));
    lRelKin[i]->Draw();
    lRelKin[i]->SetLineStyle(2);
  }
  TLegend *legRel = new TLegend(0.75, 0.8, 0.9, 0.9);
  legRel->AddEntry(gRelDISevt_ps4, "ps4 runs", "pe");
  legRel->AddEntry(gRelDISevt_ps3, "ps3 runs", "pe");
  legRel->Draw();
  

}


void cluster::Current()
{
  //Set up for LD2 right now. Can be cleaned up A LOT. 
  const Int_t maxnruns = 1000;
  Int_t nruns = 0;
  Int_t runNumber[maxnruns] = {0};
  Double_t charge[maxnruns] = {0};
  Int_t trigger[maxnruns] = {0};
  Int_t ps[maxnruns] = {0};
  Int_t psMult[maxnruns] = {0};
  Double_t current[maxnruns] = {0};
  Long64_t accEDTMevt[maxnruns] = {0};
  TChain * chT[maxnruns];
  TChain * chTSH[maxnruns];
  TString runTree;
  TString runScalerTree;
  Long64_t nentries[maxnruns] = {0};
  Long64_t scal_entries[maxnruns] = {0};
  Double_t ps3scal[maxnruns] = {0};
  Double_t ps4scal[maxnruns] = {0};
  Double_t EL_CLEANscal[maxnruns] = {0};
  Double_t normNevt[maxnruns] = {0};
  Double_t normps3scal[maxnruns] = {0};
  Double_t normps4scal[maxnruns] = {0};
  Double_t normEL_CLEANscal[maxnruns] = {0};
  Double_t relNormNevt[maxnruns] = {0};
  Double_t relNormps3scal[maxnruns] = {0};
  Double_t relNormps4scal[maxnruns] = {0};
  Double_t relNormEL_CLEANscal[maxnruns] = {0};
  Double_t sigmaNormNevt[maxnruns] = {0};
  Double_t sigmaNormps3scal[maxnruns] = {0};
  Double_t sigmaNormps4scal[maxnruns] = {0};
  Double_t sigmaNormEL_CLEANscal[maxnruns] = {0};
  Double_t relSigmaNormNevt[maxnruns] = {0};
  Double_t relSigmaNormps3scal[maxnruns] = {0};
  Double_t relSigmaNormps4scal[maxnruns] = {0};
  Double_t relSigmaNormEL_CLEANscal[maxnruns] = {0};
  TCanvas *cYieldvCurrent;
  TCanvas *cps3YieldvCurrent;
  TCanvas *cps4YieldvCurrent;
  TCanvas *cEL_CLEANYieldvCurrent;
  TCanvas *cRelYieldvCurrent;
  TCanvas *cps3RelYieldvCurrent;
  TCanvas *cps4RelYieldvCurrent;
  TCanvas *cEL_CLEANRelYieldvCurrent;
  TCanvas *cYieldvRun;
  TCanvas *cps3YieldvRun;
  TCanvas *cps4YieldvRun;
  TCanvas *cEL_CLEANYieldvRun;
  TGraphErrors *gYieldvCurrent;
  TGraphErrors *gps3YieldvCurrent;
  TGraphErrors *gps4YieldvCurrent;
  TGraphErrors *gEL_CLEANYieldvCurrent;
  TGraphErrors *gRelYieldvCurrent;
  TGraphErrors *gps3RelYieldvCurrent;
  TGraphErrors *gps4RelYieldvCurrent;
  TGraphErrors *gEL_CLEANRelYieldvCurrent;
  TGraphErrors *gYieldvRun1;
  TGraphErrors *gps3YieldvRun1;
  TGraphErrors *gps4YieldvRun1;
  TGraphErrors *gEL_CLEANYieldvRun1;
  TGraphErrors *gYieldvRun2;
  TGraphErrors *gps3YieldvRun2;
  TGraphErrors *gps4YieldvRun2;
  TGraphErrors *gEL_CLEANYieldvRun2;
  TGraphErrors *gYieldvRun3;
  TGraphErrors *gps3YieldvRun3;
  TGraphErrors *gps4YieldvRun3;
  TGraphErrors *gEL_CLEANYieldvRun3;
  TGraphErrors *gYieldvRun4;
  TGraphErrors *gps3YieldvRun4;
  TGraphErrors *gps4YieldvRun4;
  TGraphErrors *gEL_CLEANYieldvRun4;
  TMultiGraph *mgYieldvRun;
  TMultiGraph *mgps3YieldvRun;
  TMultiGraph *mgps4YieldvRun;
  TMultiGraph *mgEL_CLEANYieldvRun;
  Int_t npoint0 = 0;
  Int_t ps3npoint0 = 0;
  Int_t ps4npoint0 = 0;
  Int_t EL_CLEANnpoint0 = 0;
  Int_t npoint1 = 0;
  Int_t ps3npoint1 = 0;
  Int_t ps4npoint1 = 0;
  Int_t EL_CLEANnpoint1 = 0;
  Int_t npoint2 = 0;
  Int_t ps3npoint2 = 0;
  Int_t ps4npoint2 = 0;
  Int_t EL_CLEANnpoint2 = 0;
  Int_t npoint3 = 0;
  Int_t ps3npoint3 = 0;
  Int_t ps4npoint3 = 0;
  Int_t EL_CLEANnpoint3 = 0;
  Int_t npoint4 = 0;
  Int_t ps3npoint4 = 0;
  Int_t ps4npoint4 = 0;
  Int_t EL_CLEANnpoint4 = 0;
  Double_t avg;
  Double_t ps3avg;
  Double_t ps4avg;
  Double_t EL_CLEANavg;
  TF1 *fit1;
  TF1 *ps3fit1;
  TF1 *ps4fit1;
  TF1 *EL_CLEANfit1;
  TF1 *fit2;
  TF1 *ps3fit2;
  TF1 *ps4fit2;
  TF1 *EL_CLEANfit2;

  gYieldvCurrent = new TGraphErrors();
  gps3YieldvCurrent = new TGraphErrors();
  gps4YieldvCurrent = new TGraphErrors();
  gEL_CLEANYieldvCurrent = new TGraphErrors();
  gRelYieldvCurrent = new TGraphErrors();
  gps3RelYieldvCurrent = new TGraphErrors();
  gps4RelYieldvCurrent = new TGraphErrors();
  gEL_CLEANRelYieldvCurrent = new TGraphErrors();
  gYieldvRun1 = new TGraphErrors();
  gps3YieldvRun1 = new TGraphErrors();
  gps4YieldvRun1 = new TGraphErrors();
  gEL_CLEANYieldvRun1 = new TGraphErrors();
  gYieldvRun2 = new TGraphErrors();
  gps3YieldvRun2 = new TGraphErrors();
  gps4YieldvRun2 = new TGraphErrors();
  gEL_CLEANYieldvRun2 = new TGraphErrors();
  gYieldvRun3 = new TGraphErrors();
  gps3YieldvRun3 = new TGraphErrors();
  gps4YieldvRun3 = new TGraphErrors();
  gEL_CLEANYieldvRun3 = new TGraphErrors();
  gYieldvRun4 = new TGraphErrors();
  gps3YieldvRun4 = new TGraphErrors();
  gps4YieldvRun4 = new TGraphErrors();
  gEL_CLEANYieldvRun4 = new TGraphErrors();
  mgYieldvRun = new TMultiGraph();
  mgps3YieldvRun = new TMultiGraph();
  mgps4YieldvRun = new TMultiGraph();
  mgEL_CLEANYieldvRun = new TMultiGraph();

  

  fstream runList;

  runList.open("runlists/yield_v_current_LH2.txt");

  for (Int_t i = 0; i < maxnruns; i++) {
    
    runList >> runNumber[i] >> charge[i] >> trigger[i] >> ps[i] >> current[i] >> accEDTMevt[i];
    if (runNumber[i] != 0) nruns++;

    if (runList.eof()) break;
  }

  for (Int_t i = 0; i < nruns; i++) {
    chT[i] = new TChain("T", "");
    chTSH[i] = new TChain("TSH", "");

    runTree = Form("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_%i*.root?#T", runNumber[i]);
    runScalerTree = Form("/cache/hallc/c-nps/analysis/online/replays/production/nps_hms_skim_%i*.root?#TSH", runNumber[i]);

    chT[i]->Add(runTree, 0);
    chTSH[i]->Add(runScalerTree, 0);

    cluster::Init(chTSH[i]);
    
    scal_entries[i] = fChain->GetEntriesFast();
    GetEntry(scal_entries[i]-1);
    ps3scal[i] = H_hTRIG3_scaler;
    if (ps3scal[i] > 100000000) ps3scal[i] = 0;
    ps4scal[i] = H_hTRIG4_scaler;
    if (ps4scal[i] > 100000000) ps4scal[i] = 0;
    EL_CLEANscal[i] = H_hEL_CLEAN_scaler;
    if (EL_CLEANscal[i] > 100000000) EL_CLEANscal[i] = 0;

    normps3scal[i] = ps3scal[i]/charge[i];
    sigmaNormps3scal[i] = TMath::Sqrt(ps3scal[i])/charge[i];
    normps4scal[i] = ps4scal[i]/charge[i];
    sigmaNormps4scal[i] = TMath::Sqrt(ps4scal[i])/charge[i];
    normEL_CLEANscal[i] = EL_CLEANscal[i]/charge[i];
    sigmaNormEL_CLEANscal[i] = TMath::Sqrt(EL_CLEANscal[i])/charge[i];
    
    
    //cout << "Loaded data tree for run " << i+1 << endl;
    cluster::Init(chT[i]);
    //cout << "Data tree for run " << i+1 << " initialized" << endl;
    
    nentries[i] = fChain->GetEntriesFast();
    psMult[i] = Int_t(TMath::Power(2, ps[i]-1)) + 1;

    normNevt[i] = (Double_t(psMult[i]*(nentries[i] /*- accEDTMevt[i]*/)))/charge[i];
    sigmaNormNevt[i] = (Double_t(psMult[i]*TMath::Sqrt(nentries[i] /*- accEDTMevt[i]*/)))/charge[i];

    cout << "Run " << runNumber[i] << "\tNorm ps4 Evts: " << normNevt[i] << "\tNorm ps3 Scal: " << normps3scal[i] << "\tNorm ps4 scal: " << normps4scal[i] <<"\tNorm EL_CLEAN scal: " << normEL_CLEANscal[i] << endl;

  }

  //Create and format ps3 scaler plots
  for (Int_t i = 0; i < nruns; i++) {

    if (ps3scal[i] == 0.) continue;

    gps3YieldvCurrent->SetPoint(ps3npoint0, current[i], normps3scal[i]);
    gps3YieldvCurrent->SetPointError(ps3npoint0, 0, sigmaNormps3scal[i]);
    ps3npoint0++;
  
    if(current[i] == 10.) {
      gps3YieldvRun1->SetPoint(ps3npoint1, runNumber[i], normps3scal[i]);
      //gps3YieldvRun1->setPointError(ps3npoint1, 0, sigmaNormps3scal[i]);
      ps3npoint1++;
    }
    if(current[i] == 20.) {
      gps3YieldvRun2->SetPoint(ps3npoint2, runNumber[i], normps3scal[i]);
      //gps3YieldvRun2->SetPointError(ps3npoint2, 0, sigmaNormps3scal[i]);
      ps3npoint2++;
    }
    if(current[i] == 30.) {
      gps3YieldvRun3->SetPoint(ps3npoint3, runNumber[i], normps3scal[i]);
      //gps3YieldvRun3->SetPointError(ps3npoint3, 0, sigmaNormps3scal[i]);
      ps3npoint3++;
    }
    if(current[i] == 40.) {
      gps3YieldvRun4->SetPoint(ps3npoint4, runNumber[i], normps3scal[i]);
      //gps3YieldvRun4->SetPointError(ps3npoint4, 0, sigmaNormps3scal[i]);
      ps3npoint4++;
    }
  }
  
  
  ps3avg = gps3YieldvCurrent->GetMean(2);
  ps3npoint0 = 0;

  for (Int_t i = 0; i < nruns ; i++) {

    if (ps3scal[i] == 0.) continue;     

    relNormps3scal[i] = normps3scal[i]/ps3avg;
    relSigmaNormps3scal[i] = sigmaNormps3scal[i]/ps3avg;
    gps3RelYieldvCurrent->SetPoint(ps3npoint0, current[i], relNormps3scal[i]);
    gps3RelYieldvCurrent->SetPointError(ps3npoint0, 0, relSigmaNormps3scal[i]);
    ps3npoint0++;
  }

    cps3YieldvCurrent = new TCanvas();
    gps3YieldvCurrent->Draw("AP");
    gps3YieldvCurrent->SetMarkerStyle(20);
    gps3YieldvCurrent->SetTitle("Normalized ps3 Scalers by Current: x60_4 LD2;Set Current [uA];Charge-Normalized ps3 Scalers [1/mC]");
    gps3YieldvCurrent->GetYaxis()->SetTitleOffset(1.45);
    
    ps3fit1 = new TF1("ps3fit1", "pol1", 10., 40.);
    ps3fit1->SetParameter(0, 26000.);
    ps3fit1->SetParameter(1, 0.);
    gps3YieldvCurrent->Fit("ps3fit1","R");
    gStyle->SetOptFit(1);
    
    cps3RelYieldvCurrent = new TCanvas();
    gps3RelYieldvCurrent->Draw("AP");
    gps3RelYieldvCurrent->SetMarkerStyle(20);
    gps3RelYieldvCurrent->SetTitle("Relative Normalized ps3 Scalers by Current: x60_4 LD2;Set Current [uA];Charge-Normalized ps3 Scalers [1/mC]");
    
    ps3fit2 = new TF1("ps3fit2", "pol1", 10., 40.);
    ps3fit2->SetParameter(0, 1.);
    ps3fit2->SetParameter(1, 0.);
    gps3RelYieldvCurrent->Fit("ps3fit2","R");
    gStyle->SetOptFit(1);
  
    cps3YieldvRun = new TCanvas();
    mgps3YieldvRun->Add(gps3YieldvRun1);
    mgps3YieldvRun->Add(gps3YieldvRun2);
    mgps3YieldvRun->Add(gps3YieldvRun3);
    mgps3YieldvRun->Add(gps3YieldvRun4);
    mgps3YieldvRun->Draw("AP");
    mgps3YieldvRun->SetTitle("Normalized ps3 Scalers by Run: x60_4 LD2;Run Number;Charge-Normalized ps3 Scalers [1/mC]");
    mgps3YieldvRun->GetYaxis()->SetTitleOffset(1.45);
    gps3YieldvRun1->SetMarkerStyle(20);
    gps3YieldvRun1->SetMarkerColor(1);
    gps3YieldvRun2->SetMarkerStyle(20);
    gps3YieldvRun2->SetMarkerColor(2);
    gps3YieldvRun3->SetMarkerStyle(20);
    gps3YieldvRun3->SetMarkerColor(3);
    gps3YieldvRun4->SetMarkerStyle(20);
    gps3YieldvRun4->SetMarkerColor(4);
  
    TLegend *ps3leg = new TLegend(0.8, 0.75, 0.9, 0.9);
    ps3leg->AddEntry(gps3YieldvRun1, "10 uA", "p");
    ps3leg->AddEntry(gps3YieldvRun2, "20 uA", "p");
    ps3leg->AddEntry(gps3YieldvRun3, "30 uA", "p");
    ps3leg->AddEntry(gps3YieldvRun4, "40 uA", "p");
    ps3leg->Draw();


    //Create and format ps4 scaler plots
    for (Int_t i = 0; i < nruns; i++) {

      if (ps4scal[i] == 0.) continue;
      
      gps4YieldvCurrent->SetPoint(ps4npoint0, current[i], normps4scal[i]);
      gps4YieldvCurrent->SetPointError(ps4npoint0, 0, sigmaNormps4scal[i]);
      ps4npoint0++;

      if(current[i] == 10.) {
	gps4YieldvRun1->SetPoint(ps4npoint1, runNumber[i], normps4scal[i]);
	//gps4YieldvRun1->setPointError(ps4npoint1, 0, sigmaNormps4scal[i]);
	ps4npoint1++;
      }
      if(current[i] == 20.) {
	gps4YieldvRun2->SetPoint(ps4npoint2, runNumber[i], normps4scal[i]);
	//gps4YieldvRun2->SetPointError(ps4npoint2, 0, sigmaNormps4scal[i]);
	ps4npoint2++;
      }
      if(current[i] == 30.) {
	gps4YieldvRun3->SetPoint(ps4npoint3, runNumber[i], normps4scal[i]);
	//gps4YieldvRun3->SetPointError(ps4npoint3, 0, sigmaNormps4scal[i]);
	ps4npoint3++;
      }
      if(current[i] == 40.) {
	gps4YieldvRun4->SetPoint(ps4npoint4, runNumber[i], normps4scal[i]);
	//gps4YieldvRun4->SetPointError(ps4npoint4, 0, sigmaNormps4scal[i]);
	ps4npoint4++;
      }
    }
  
  
    ps4avg = gps4YieldvCurrent->GetMean(2);
    ps4npoint0 = 0;

    for (Int_t i = 0; i < nruns ; i++) {

      if (ps4scal[i] == 0.) continue;

      relNormps4scal[i] = normps4scal[i]/ps4avg;
      relSigmaNormps4scal[i] = sigmaNormps4scal[i]/ps4avg;
      gps4RelYieldvCurrent->SetPoint(ps4npoint0, current[i], relNormps4scal[i]);
      gps4RelYieldvCurrent->SetPointError(ps4npoint0, 0, relSigmaNormps4scal[i]);
      ps4npoint0++;
    }

    cps4YieldvCurrent = new TCanvas();
    gps4YieldvCurrent->Draw("AP");
    gps4YieldvCurrent->SetMarkerStyle(20);
    gps4YieldvCurrent->SetTitle("Normalized ps4 Scalers by Current: x60_4 LD2;Set Current [uA];Charge-Normalized ps4 Scalers [1/mC]");
    gps4YieldvCurrent->GetYaxis()->SetTitleOffset(1.45);


    ps4fit1 = new TF1("ps4fit1", "pol1", 10., 40.);
    ps4fit1->SetParameter(0, 26000.);
    ps4fit1->SetParameter(1, 0.);
    gps4YieldvCurrent->Fit("ps4fit1","R");
    gStyle->SetOptFit(1);

    cps4RelYieldvCurrent = new TCanvas();
    gps4RelYieldvCurrent->Draw("AP");
    gps4RelYieldvCurrent->SetMarkerStyle(20);
    gps4RelYieldvCurrent->SetTitle("Relative Normalized ps4 Scalers by Current: x60_4 LD2;Set Current [uA];Charge-Normalized ps4 Scalers [1/mC]");
  
    ps4fit2 = new TF1("ps4fit2", "pol1", 10., 40.);
    ps4fit2->SetParameter(0, 1.);
    ps4fit2->SetParameter(1, 0.);
    gps4RelYieldvCurrent->Fit("ps4fit2","R");
    gStyle->SetOptFit(1);
  
    cps4YieldvRun = new TCanvas();
    mgps4YieldvRun->Add(gps4YieldvRun1);
    mgps4YieldvRun->Add(gps4YieldvRun2);
    mgps4YieldvRun->Add(gps4YieldvRun3);
    mgps4YieldvRun->Add(gps4YieldvRun4);
    mgps4YieldvRun->Draw("AP");
    mgps4YieldvRun->SetTitle("Normalized ps4 Scalers by Run: x60_4 LD2;Run Number;Charge-Normalized ps4 Scalers [1/mC]");
    mgps4YieldvRun->GetYaxis()->SetTitleOffset(1.45);
    gps4YieldvRun1->SetMarkerStyle(20);
    gps4YieldvRun1->SetMarkerColor(1);
    gps4YieldvRun2->SetMarkerStyle(20);
    gps4YieldvRun2->SetMarkerColor(2);
    gps4YieldvRun3->SetMarkerStyle(20);
    gps4YieldvRun3->SetMarkerColor(3);
    gps4YieldvRun4->SetMarkerStyle(20);
    gps4YieldvRun4->SetMarkerColor(4);
  
    TLegend *ps4leg = new TLegend(0.8, 0.75, 0.9, 0.9);
    ps4leg->AddEntry(gps4YieldvRun1, "10 uA", "p");
    ps4leg->AddEntry(gps4YieldvRun2, "20 uA", "p");
    ps4leg->AddEntry(gps4YieldvRun3, "30 uA", "p");
    ps4leg->AddEntry(gps4YieldvRun4, "40 uA", "p");
    ps4leg->Draw();

    
    //Create and format EL_CLEAN scaler plots
    for (Int_t i = 0; i < nruns; i++) {

      if (EL_CLEANscal[i] == 0.) continue;

      gEL_CLEANYieldvCurrent->SetPoint(EL_CLEANnpoint0, current[i], normEL_CLEANscal[i]);
      gEL_CLEANYieldvCurrent->SetPointError(EL_CLEANnpoint0, 0, sigmaNormEL_CLEANscal[i]);
      EL_CLEANnpoint0++;

      if(current[i] == 10.) {
	gEL_CLEANYieldvRun1->SetPoint(EL_CLEANnpoint1, runNumber[i], normEL_CLEANscal[i]);
	//gEL_CLEANYieldvRun1->setPointError(EL_CLEANnpoint1, 0, sigmaNormEL_CLEANscal[i]);
	EL_CLEANnpoint1++;
      }
      if(current[i] == 20.) {
	gEL_CLEANYieldvRun2->SetPoint(EL_CLEANnpoint2, runNumber[i], normEL_CLEANscal[i]);
	//gEL_CLEANYieldvRun2->SetPointError(EL_CLEANnpoint2, 0, sigmaNormEL_CLEANscal[i]);
	EL_CLEANnpoint2++;
      }
      if(current[i] == 30.) {
	gEL_CLEANYieldvRun3->SetPoint(EL_CLEANnpoint3, runNumber[i], normEL_CLEANscal[i]);
	//gEL_CLEANYieldvRun3->SetPointError(EL_CLEANnpoint3, 0, sigmaNormEL_CLEANscal[i]);
	EL_CLEANnpoint3++;
      }
      if(current[i] == 40.) {
	gEL_CLEANYieldvRun4->SetPoint(EL_CLEANnpoint4, runNumber[i], normEL_CLEANscal[i]);
	//gEL_CLEANYieldvRun4->SetPointError(EL_CLEANnpoint4, 0, sigmaNormEL_CLEANscal[i]);
	EL_CLEANnpoint4++;
      }
    }
  
  
    EL_CLEANavg = gEL_CLEANYieldvCurrent->GetMean(2);
    EL_CLEANnpoint0 = 0;

    for (Int_t i = 0; i < nruns ; i++) {
      
      if (EL_CLEANscal[i] == 0.) continue;

      relNormEL_CLEANscal[i] = normEL_CLEANscal[i]/EL_CLEANavg;
      relSigmaNormEL_CLEANscal[i] = sigmaNormEL_CLEANscal[i]/EL_CLEANavg;
      gEL_CLEANRelYieldvCurrent->SetPoint(EL_CLEANnpoint0, current[i], relNormEL_CLEANscal[i]);
      gEL_CLEANRelYieldvCurrent->SetPointError(EL_CLEANnpoint0, 0, relSigmaNormEL_CLEANscal[i]);
      EL_CLEANnpoint0++;
    }
    
    cEL_CLEANYieldvCurrent = new TCanvas();
    gEL_CLEANYieldvCurrent->Draw("AP");
    gEL_CLEANYieldvCurrent->SetMarkerStyle(20);
    gEL_CLEANYieldvCurrent->SetTitle("Normalized EL_CLEAN Scalers by Current: x60_4 LD2;Set Current [uA];Charge-Normalized EL_CLEAN Scalers [1/mC]");
    gEL_CLEANYieldvCurrent->GetYaxis()->SetTitleOffset(1.45);
    
    EL_CLEANfit1 = new TF1("EL_CLEANfit1", "pol1", 10., 40.);
    EL_CLEANfit1->SetParameter(0, 26000.);
    EL_CLEANfit1->SetParameter(1, 0.);
    gEL_CLEANYieldvCurrent->Fit("EL_CLEANfit1","R");
    gStyle->SetOptFit(1);
    
    cEL_CLEANRelYieldvCurrent = new TCanvas();
    gEL_CLEANRelYieldvCurrent->Draw("AP");
    gEL_CLEANRelYieldvCurrent->SetMarkerStyle(20);
    gEL_CLEANRelYieldvCurrent->SetTitle("Relative Normalized EL_CLEAN Scalers by Current: x60_4 LD2;Set Current [uA];Charge-Normalized EL_CLEAN Scalers [1/mC]");
    
    EL_CLEANfit2 = new TF1("EL_CLEANfit2", "pol1", 10., 40.);
    EL_CLEANfit2->SetParameter(0, 1.);
    EL_CLEANfit2->SetParameter(1, 0.);
    gEL_CLEANRelYieldvCurrent->Fit("EL_CLEANfit2","R");
    gStyle->SetOptFit(1);
    
    cEL_CLEANYieldvRun = new TCanvas();
    mgEL_CLEANYieldvRun->Add(gEL_CLEANYieldvRun1);
    mgEL_CLEANYieldvRun->Add(gEL_CLEANYieldvRun2);
    mgEL_CLEANYieldvRun->Add(gEL_CLEANYieldvRun3);
    mgEL_CLEANYieldvRun->Add(gEL_CLEANYieldvRun4);
    mgEL_CLEANYieldvRun->Draw("AP");
    mgEL_CLEANYieldvRun->SetTitle("Normalized EL_CLEAN Scalers by Run: x60_4 LD2;Run Number;Charge-Normalized EL_CLEAN Scalers [1/mC]");
    mgEL_CLEANYieldvRun->GetYaxis()->SetTitleOffset(1.45);
    gEL_CLEANYieldvRun1->SetMarkerStyle(20);
    gEL_CLEANYieldvRun1->SetMarkerColor(1);
    gEL_CLEANYieldvRun2->SetMarkerStyle(20);
    gEL_CLEANYieldvRun2->SetMarkerColor(2);
    gEL_CLEANYieldvRun3->SetMarkerStyle(20);
    gEL_CLEANYieldvRun3->SetMarkerColor(3);
    gEL_CLEANYieldvRun4->SetMarkerStyle(20);
    gEL_CLEANYieldvRun4->SetMarkerColor(4);
    
    TLegend *EL_CLEANleg = new TLegend(0.8, 0.75, 0.9, 0.9);
    EL_CLEANleg->AddEntry(gEL_CLEANYieldvRun1, "10 uA", "p");
    EL_CLEANleg->AddEntry(gEL_CLEANYieldvRun2, "20 uA", "p");
    EL_CLEANleg->AddEntry(gEL_CLEANYieldvRun3, "30 uA", "p");
    EL_CLEANleg->AddEntry(gEL_CLEANYieldvRun4, "40 uA", "p");
    EL_CLEANleg->Draw();
    
    
    //Create and format ps4 event plots
    for (Int_t i = 0; i < nruns; i++) {
      gYieldvCurrent->SetPoint(npoint0, current[i], normNevt[i]);
      gYieldvCurrent->SetPointError(npoint0, 0, sigmaNormNevt[i]);
      npoint0++;
      
      if(current[i] == 10.) {
	gYieldvRun1->SetPoint(npoint1, runNumber[i], normNevt[i]);
	//gYieldvRun1->setPointError(npoint1, 0, sigmaNormNevt[i]);
	npoint1++;
      }
      if(current[i] == 20.) {
	gYieldvRun2->SetPoint(npoint2, runNumber[i], normNevt[i]);
	//gYieldvRun2->SetPointError(npoint2, 0, sigmaNormNevt[i]);
	npoint2++;
      }
      if(current[i] == 30.) {
	gYieldvRun3->SetPoint(npoint3, runNumber[i], normNevt[i]);
	//gYieldvRun3->SetPointError(npoint3, 0, sigmaNormNevt[i]);
	npoint3++;
      }
      if(current[i] == 40.) {
	gYieldvRun4->SetPoint(npoint4, runNumber[i], normNevt[i]);
	//gYieldvRun4->SetPointError(npoint4, 0, sigmaNormNevt[i]);
	npoint4++;
      }
    }
  
  
    avg = gYieldvCurrent->GetMean(2);
    npoint0 = 0;
    
    for (Int_t i = 0; i < nruns ; i++) {
      relNormNevt[i] = normNevt[i]/avg;
      relSigmaNormNevt[i] = sigmaNormNevt[i]/avg;
      gRelYieldvCurrent->SetPoint(npoint0, current[i], relNormNevt[i]);
      gRelYieldvCurrent->SetPointError(npoint0, 0, relSigmaNormNevt[i]);
      npoint0++;
    }
    
    cYieldvCurrent = new TCanvas();
    gYieldvCurrent->Draw("AP");
    gYieldvCurrent->SetMarkerStyle(20);
    gYieldvCurrent->SetTitle("Normalized ps4 Events by Current: x60_4 LD2;Set Current [uA];Charge-Normalized ps4 Events [1/mC]");
    gYieldvCurrent->GetYaxis()->SetTitleOffset(1.45);

    fit1 = new TF1("fit1", "pol1", 10., 40.);
    fit1->SetParameter(0., 26000.);
    fit1->SetParameter(1., 0.);
    gYieldvCurrent->Fit("fit1","R");
    gStyle->SetOptFit(1);
    
    cRelYieldvCurrent = new TCanvas();
    gRelYieldvCurrent->Draw("AP");
    gRelYieldvCurrent->SetMarkerStyle(20);
    gRelYieldvCurrent->SetTitle("Relative Normalized ps4 Events by Current: x60_4 LD2;Set Current [uA];Charge-Normalized ps4 Events [1/mC]");
  
    fit2 = new TF1("fit2", "pol1", 10., 40.);
    fit2->SetParameter(0., 1.);
    fit2->SetParameter(1., 0.);
    gRelYieldvCurrent->Fit("fit2","R");
    gStyle->SetOptFit(1);
    
    cYieldvRun = new TCanvas();
    mgYieldvRun->Add(gYieldvRun1);
    mgYieldvRun->Add(gYieldvRun2);
    mgYieldvRun->Add(gYieldvRun3);
    mgYieldvRun->Add(gYieldvRun4);
    mgYieldvRun->Draw("AP");
    mgYieldvRun->SetTitle("Normalized ps4 Events by Run: x60_4 LD2;Run Number;Charge-Normalized ps4 Events [1/mC]");
    mgYieldvRun->GetYaxis()->SetTitleOffset(1.45);
    gYieldvRun1->SetMarkerStyle(20);
    gYieldvRun1->SetMarkerColor(1);
    gYieldvRun2->SetMarkerStyle(20);
    gYieldvRun2->SetMarkerColor(2);
    gYieldvRun3->SetMarkerStyle(20);
    gYieldvRun3->SetMarkerColor(3);
    gYieldvRun4->SetMarkerStyle(20);
    gYieldvRun4->SetMarkerColor(4);
    
    TLegend *leg = new TLegend(0.8, 0.75, 0.9, 0.9);
    leg->AddEntry(gYieldvRun1, "10 uA", "p");
    leg->AddEntry(gYieldvRun2, "20 uA", "p");
    leg->AddEntry(gYieldvRun3, "30 uA", "p");
    leg->AddEntry(gYieldvRun4, "40 uA", "p");
    leg->Draw();

}





void cluster::Eff()
{
  if (fChain == 0) return;

  //*1 -> Coin_sparse_low run
  //*2 -> Coin_sparse run
  //Hard-coded values: file paths, charge delivered during runs

  Long64_t nentries;
  Double_t maxClusE1;
  Double_t maxClusE2;
  Double_t charge1 = 9.71;
  Double_t charge2 = 8.13;
  Double_t ratio;
  Double_t error;
  TCanvas *cClusE1;
  TCanvas *cClusE2;
  TCanvas *cClusE;
  TCanvas *cRatio;
  TH1F *hClusE1;
  TH1F *hClusE2;
  TGraphErrors *gRatio;
  TTree *T1;
  TTree *T2;
  TLine *l1;
  TLine *thresh1;
  TLine *thresh2;

  //Loop one: coin_sparse_low file
  cout << "----------Loop 1 of 2----------" << endl;
  cout << "Opening file 1" << endl;
  TFile *low = TFile::Open("ROOTfiles/COIN/SKIM/nps_hms_skim_2836_1_-1.root");
  cout << "File 1 opened" << endl;
  T1 = (TTree*)low->Get("T");
  cluster::Init(T1);
  cout << "File 1 tree T initialized" << endl;

  nentries = fChain->GetEntriesFast();
  cout << "Entries in file 1: " << nentries << endl;
  //nentries = 1000;

  hClusE1 = new TH1F("", "Efficiency: Coin_sparse vs Coin_sparse_low (Kin_x60_3', LD2, no hcana time cuts)", 80, 0, 8);

  for (Long64_t jentry=0; jentry<nentries;jentry++) {

    if (jentry%1000 == 0) cout << jentry << " out of " << nentries << " events processed." << endl;

    Long64_t ientry = LoadTree(jentry);
    if (ientry < 0) break;
    GetEntry(ientry);

    if (NPS_cal_nclust < 1 || T_hms_hEDTM_tdcTimeRaw > 0) continue;
    maxClusE1 = *max_element(NPS_cal_clusE, NPS_cal_clusE+Ndata_NPS_cal_clusE);
    hClusE1->Fill(maxClusE1);

    /*cout << endl << "cluster energies: " << endl;
    for (Int_t i = 0; i < Ndata_NPS_cal_clusE; i++) {
      cout << NPS_cal_clusE[i] << ", ";
    }
    cout << endl;*/

    //cout << "event: " << ientry << ", filled " << maxClusE1 << endl;

    }

  hClusE1->Scale(1/charge1, "nosw2");




  //Loop two: coin_sparse file
  cout << "----------Loop 2 of 2----------" << endl;
  cout << "Opening file 2" << endl;
  TFile *sparse = TFile::Open("ROOTfiles/COIN/SKIM/nps_hms_skim_2832_0_1_-1.root");
  cout << "File 2 opened" << endl;
  T2 = (TTree*)sparse->Get("T");
  cluster::Init(T2);
  cout << "File 2 tree T initialized" << endl;

  nentries = fChain->GetEntriesFast();
  cout << "Entries in file 2: " << nentries << endl;
  //nentries = 1000;

  hClusE2 = new TH1F("", "", 80, 0, 8);

  for (Long64_t jentry=0; jentry<nentries;jentry++) {

    if (jentry%1000 == 0) cout << jentry << " out of " << nentries << " events processed." << endl;

    Long64_t ientry = LoadTree(jentry);
    if (ientry < 0) break;
    GetEntry(ientry);

    if (NPS_cal_nclust < 1 || T_hms_hEDTM_tdcTimeRaw > 0) continue;
    maxClusE2 = *max_element(NPS_cal_clusE, NPS_cal_clusE+Ndata_NPS_cal_clusE);
    hClusE2->Fill(maxClusE2);

    //cout << "event: " << ientry << ", filled " << maxClusE2 << endl;

  }

  hClusE2->Scale(1/charge2, "nosw2");

  gRatio = new TGraphErrors();
  
  for (Int_t i = 0; i < 80; i++) {
    //cout << "h1 bin " << i << " nevents: " << hClusE1->GetBinContent(i) << endl;
    //cout << "h2 bin " << i << " nevents: " << hClusE2->GetBinContent(i) << endl;
    ratio = (hClusE1->GetBinContent(i))/(hClusE2->GetBinContent(i));
    error = (ratio * TMath::Sqrt(1/(charge1*hClusE1->GetBinContent(i)) + 1/(charge2*hClusE2->GetBinContent(i))));
    //cout << "ratio: " << ratio << endl;
    //cout << "x: " << Double_t(i) * 8/80 << endl;
    if (hClusE1->GetBinContent(i) == 0 || hClusE2->GetBinContent(i) == 0) {
      ratio = 0;
      error = 0;
    }
    gRatio->SetPoint(i, Double_t(i) * 8/80, ratio);
    gRatio->SetPointError(i, 0, error);
  }

  /*cClusE1 = new TCanvas();
  hClusE1->Draw();
  
  cClusE2 = new TCanvas();
  hClusE2->Draw();*/

  cClusE = new TCanvas();
  gStyle->SetOptStat(0);
  hClusE1->Draw();
  hClusE1->GetXaxis()->SetTitle("Event Highest Cluster Energy (NPS.cal.clusE) [GeV]");
  hClusE1->GetYaxis()->SetTitle("Counts/Charge [1/mC]");
  hClusE2->Draw("same");
  hClusE2->SetLineColor(kRed);
  TLegend *leg = new TLegend();
  leg->AddEntry(hClusE1, "coin_sparse_low", "l");
  leg->AddEntry(hClusE2, "coin_sparse", "l");
  leg->Draw();
  /*thresh1 = new TLine(0.5, 0, 0.5, hClusE1->GetMaximum());
  thresh2 = new TLine(0.65, 0, 0.65, hClusE1->GetMaximum());
  thresh1->Draw();
  thresh2->Draw();
  thresh1->SetLineColor(kBlack);
  thresh2->SetLineColor(kBlack);*/
  

  cRatio = new TCanvas();
  gRatio->Draw("AP");
  gRatio->SetMarkerStyle(7);
  gRatio->SetTitle("Coin_sparse_low/Coin_sparse (Kin_x60_3', LD2, no hcana time cuts);Event Highest Cluster Energy (NPS.cal.clusE) [GeV];Proportion of Charge-Normalized Events");
  gRatio->GetXaxis()->SetRangeUser(0, 8);
  l1 = new TLine(0, 1, 8, 1);
  l1->Draw();
    

}


void cluster::CoinEff()
{
  if (fChain == 0) return;

  //*1 -> Coin_sparse_low run
  //*2 -> Coin_sparse run
  //Except min/maxTimeRand1/2. min/maxTimeRand1 -> Before coin time peak, min/maxTimeRand2 -> After coin time peak
  //Hard-coded values: file paths, charge delivered during runs

  Long64_t nentries;
  const Double_t minTimeRand1 = 123.;
  const Double_t maxTimeRand1 = 147.;
  const Double_t minTimeCoin = 147.;
  const Double_t maxTimeCoin = 153.;
  const Double_t minTimeRand2 = 153.;
  const Double_t maxTimeRand2 = 177.;
  const Double_t randCoinFactor = (maxTimeRand1 - minTimeRand1 + maxTimeRand2 - minTimeRand2)/(maxTimeCoin - minTimeCoin); // Total time taken for randoms/time taken for coincidence
  const Double_t minX = -19.44;
  const Double_t maxX = 28.08;
  const Double_t minY = -34.56;
  const Double_t maxY = 34.56;
  Double_t maxClusE1;
  Double_t maxClusE2;
  const Double_t charge1 = 52.47;
  const Double_t charge2 = 49.82;
  Double_t ratio;
  Double_t error;
  Double_t wavg;
  Int_t clusIndex1;
  Int_t clusIndex2;
  TCanvas *cClusE1;
  TCanvas *cClusE2;
  TCanvas *cClusERaw;
  TCanvas *cClusERandom;
  TCanvas *cClusE;
  TCanvas *cClusSize;
  TCanvas *cEvSize1;
  TCanvas *cEvSize2;
  TCanvas *cEvSizeDiff;
  TCanvas *cRatio1;
  TCanvas *cRatio2;
  TH1F *hClusE1CoinRaw;
  TH1F *hClusE1Rand;
  TH1F *hClusE1;
  TH1F *hClusE2CoinRaw;
  TH1F *hClusE2Rand;
  TH1F *hClusE2;
  TH1F *hClusSize1;
  TH1F *hClusSize2;
  TH2F *hEvSize1;
  TH2F *hEvSize2;
  TH2F *hEvSizeDiff;
  const Int_t nBins = 80;
  TGraphErrors *gRatio1;
  TGraphErrors *gRatio2;
  TF1 *fit1;
  TChain * ch1;
  TChain * ch2;
  TLine *l1;
  TLine *l2;
  TLatex *avgLabel;

  //Loop one: coin_sparse_low files
  cout << "----------Loop 1 of 2----------" << endl;

  ch1 = new TChain("T", "");

  cout << "Created Loop 1 chain" << endl;

  //x50_4, LH2, 12uA, coin_sparse_low run set. 86.47 mC total.
  /*cout << "Adding file 1" << endl;
  ch1->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2550_1_-1.root/T", 0); //14.69 mC
  cout << "Adding file 2" << endl;
  ch1->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2603_1_-1.root/T", 0); //14.11 mC
  cout << "Adding file 3" << endl;
  ch1->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2632_1_-1.root/T", 0); //13.92 mC
  cout << "Adding file 4" << endl;
  ch1->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2657_1_-1.root/T", 0); //14.2 mC
  cout << "Adding file 5" << endl;
  ch1->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2684_1_-1.root/T", 0); //14.08 mC
  cout << "Adding file 6" << endl;
  ch1->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2710_1_-1.root/T", 0); //15.47 mC*/

  //x50_4, LD2, 5uA, coin_sparse_low run set. 52.47 mC total.
  cout << "Adding file 1" << endl;
  ch1->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2452_1_-1.root/T", 0); //8.66 mC
  cout << "Adding file 2" << endl;
  ch1->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2478_1_-1.root/T", 0); //6.5 mC
  cout << "Adding file 3" << endl;
  ch1->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2534_1_-1.root/T", 0); //5.8 mC
  cout << "Adding file 4" << endl;
  ch1->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2588_1_-1.root/T", 0); //5.76 mC
  cout << "Adding file 5" << endl;
  ch1->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2621_1_-1.root/T", 0); //6.33 mC
  cout << "Adding file 6" << endl;
  ch1->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2645_1_-1.root/T", 0); //7.01 mC
  cout << "Adding file 7" << endl;
  ch1->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2670_1_-1.root/T", 0); //6.78 mC
  cout << "Adding file 8" << endl;
  ch1->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2726_0_1_-1.root/T", 0); //5.63 mC

  //x60_3', LH2, 12uA, coin_sparse_low run set. 43.44 mC total.
  /*cout << "Adding file 1" << endl;
  ch1->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2794_0_1_-1.root/T", 0); //15.69 mC
  cout << "Adding file 2" << endl;
  ch1->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2820_0_1_-1.root/T", 0); //14.05 mC
  cout << "Adding file 3" << endl;
  ch1->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2846_0_1_-1.root/T", 0); //13.7 mC*/

  //x60_3', LD2, 7uA, coin_sparse_low run set. 18.07 mC total.
  /*cout << "Adding file 1" << endl;
  ch1->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2805_0_1_-1.root/T", 0); //8.36 mC
  cout << "Adding file 2" << endl;
  ch1->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2836_1_-1.root/T", 0); //9.71 mC*/

  //x36_2'', LD2, 13uA, single photon run
  /*cout << "Adding file 1" << endl;
    ch1->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_3104_1_-1.root/T", 0); //28.5 mC*/

  //x36_2'', LD2, 7uA, single photon run
  /*cout << "Adding file 1" << endl;
    ch1->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_3105_1_-1.root/T", 0); //18.44 mC*/
 

  //load one file at a time
  /*cout << "Opening file 1" << endl;
  TFile low[file] = TFile::Open(fileList1[file]);
  cout << "File 1 opened" << endl;
  T1 = (TTree*)low->Get("T");*/
  

  cluster::Init(ch1);
  cout << "Loop 1 chain initialized" << endl;

  nentries = fChain->GetEntriesFast();
  cout << "Entries in Loop 1: " << nentries << endl;
  //nentries = 50000;

  //hClusE1CoinRaw = new TH1F("", "Efficiency: Coin_sparse_low vs Coin_sparse: Coin peak, raw (.....)", nBins, 0, 8);
  //hClusE1Rand = new TH1F("", "Efficiency: Coin_sparse_low vs Coin_sparse: Randoms (.....)", nBins, 0, 8);
  hClusE1 = new TH1F("", "Efficiency: Coin_sparse_low vs Coin_sparse (Kin_x50_4, LD2, 5uA)", nBins, 0, 8);
  //hClusSize1 = new TH1F("", "Cluster size: Coin_sparse_low vs Coin_sparse (......) Coin peak, raw, 2 GeV < ClusE < 4 GeV", 20, 0, 20);
  //hEvSize1 = new TH2F("", "Cluster Energy vs Cluster Size: Coin_sparse_low", 20, 0, 20, nBins, 0, 8);
  //hEvSizeDiff = new TH2F ("", "Cluster Energy vs Cluster Size: low-sparse", 20, 0, 20, nBins, 0, 8);

  for (Long64_t jentry=0; jentry<nentries;jentry++) {

    if (jentry%1000 == 0) 
      cout << jentry << " out of " << nentries << " events processed." << endl;

    Long64_t ientry = LoadTree(jentry);
    if (ientry < 0) break;
    GetEntry(jentry);

    if (NPS_cal_nclust < 1 || T_hms_hEDTM_tdcTimeRaw > 0) continue;

    maxClusE1 = *max_element(NPS_cal_clusE, NPS_cal_clusE+Ndata_NPS_cal_clusE);
    clusIndex1 = distance(NPS_cal_clusE, max_element(NPS_cal_clusE, NPS_cal_clusE+Ndata_NPS_cal_clusE));

    //Following if statements check:
    //-Is the cluster in the coincidence time peak (roughly 147 to 153ns)
    //-Is the cluster centered in the middle of the calorimeter. "Middle" meaning its center is not in the two outermost layers or columns. As of 11/18/23 columns 0-3 have been removed, so column 4 is effectively the edge on the low-x side. So, we don't want the cluster to be centered in columns 4, 5, 28, and 29, nor in rows 0, 1, 34, and 35. x-coordinate: The boundary between columns 5 and 6 is at -19.44cm, between columns 27 and 28 is at 28.08cm. y-coordinate: The boundary between rows 1 and 2 is at -33.48cm, between rows 33 and 34 is at 33.48cm. For the cluster to be centered outside the fiducial layers, the clusX must be >-19.44 and <28.08, and the clusY must be >-33.48 and <33.48.

    //Remove edge blocks
    if (NPS_cal_clusX[clusIndex1] > minX && NPS_cal_clusX[clusIndex1] < maxX && NPS_cal_clusY[clusIndex1] > minY && NPS_cal_clusY[clusIndex1] < maxY) {

      //Randoms - check both before and after peak
      /*if (NPS_cal_clusT[clusIndex1] > minTimeRand1 && NPS_cal_clusT[clusIndex1] < maxTimeRand1) {
	hClusE1Rand->Fill(maxClusE1);
	hClusE1->Fill(maxClusE1, -1/randCoinFactor);
      }

      if (NPS_cal_clusT[clusIndex1] > minTimeRand2 && NPS_cal_clusT[clusIndex1] < maxTimeRand2) {
	hClusE1Rand->Fill(maxClusE1);
	hClusE1->Fill(maxClusE1, -1/randCoinFactor);
	}*/

      //Events in coin peak
      if (NPS_cal_clusT[clusIndex1] > minTimeCoin && NPS_cal_clusT[clusIndex1] < maxTimeCoin) {
	//hClusE1CoinRaw->Fill(maxClusE1);
	hClusE1->Fill(maxClusE1);
	/*if (maxClusE1 > 2. && maxClusE1 < 4.) hClusSize1->Fill(NPS_cal_clusSize[clusIndex1]);
	hEvSize1->Fill(NPS_cal_clusSize[clusIndex1], maxClusE1);
	hEvSizeDiff->Fill(NPS_cal_clusSize[clusIndex1], maxClusE1, 1/charge1)*/;
	//cout << endl << endl << endl << "event: " << ientry << ", filled " << maxClusE1 << endl;
      }

    }

    /*cout << endl << "cluster energies: " << endl;
    for (Int_t i = 0; i < Ndata_NPS_cal_clusE; i++) {
      cout << NPS_cal_clusE[i] << ", ";
    }
    cout << endl;

    cout << endl << "cluster times: " << endl;
    for (Int_t i = 0; i < Ndata_NPS_cal_clusT; i++) {
      cout << NPS_cal_clusT[i] << ", ";
      }
    cout << endl;

    cout << endl << "cluster x positions: " << endl;
    for (Int_t i = 0; i < Ndata_NPS_cal_clusX; i++) {
      cout << NPS_cal_clusX[i] << ", ";
    }
    cout << endl;

    cout << endl << "cluster y positions: " << endl;
    for (Int_t i = 0; i < Ndata_NPS_cal_clusY; i++) {
      cout << NPS_cal_clusY[i] << ", ";
    }
    cout << endl;*/

  }

  //hClusE1CoinRaw->Scale(1/charge1, "nosw2");
  //hClusE1Random->Scale(1/charge1, "nosw2");
  hClusE1->Scale(1/charge1, "nosw2");
  //hClusSize1->Scale(1/charge1, "nosw2");



  //Repeat the above process for the coin_sparse file
  //Loop two: coin_sparse file
  cout << "----------Loop 2 of 2----------" << endl;

  ch2 = new TChain("T", "");

  cout << "Created Loop 2 chain" << endl;

  //x50_4, LH2, 12uA, coin_sparse run set. 83.94 mC total.
  /*cout << "Adding file 1" << endl; 
  ch2->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2548_0_1_-1.root/T", 0); //14.7 mC
  cout << "Adding file 2" << endl;
  ch2->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2600_0_1_-1.root/T", 0); //15.79 mC
  cout << "Adding file 3" << endl;
  ch2->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2629_0_1_-1.root/T", 0); //14.11 mC
  cout << "Adding file 4" << endl;
  ch2->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2653_0_1_-1.root/T", 0); //13.68 mC
  cout << "Adding file 5" << endl;
  ch2->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2681_0_1_-1.root/T", 0); //11.74 mC
  cout << "Adding file 6" << endl;
  ch2->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2706_0_1_-1.root/T", 0); //13.92 mC*/

  //x50_4, LD2, 5uA, coin_sparse run set. 49.82 mC total.
  cout << "Adding file 1" << endl; 
  ch2->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2449_0_1_-1.root/T", 0); //6.61 mC
  cout << "Adding file 2" << endl;
  ch2->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2476_0_1_-1.root/T", 0); //6.62 mC
  cout << "Adding file 3" << endl;
  ch2->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2531_0_1_-1.root/T", 0); //6.09 mC
  cout << "Adding file 4" << endl;
  ch2->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2584_0_1_-1.root/T", 0); //6.44 mC
  cout << "Adding file 5" << endl;
  ch2->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2615_0_1_-1.root/T", 0); //6.38 mC
  cout << "Adding file 6" << endl;
  ch2->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2641_0_1_-1.root/T", 0); //5.3 mC
  cout << "Adding file 7" << endl;
  ch2->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2666_0_1_-1.root/T", 0); //6.67 mC
  cout << "Adding file 8" << endl;
  ch2->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2723_0_1_-1.root/T", 0); //5.71 mC

  //x60_3', LH2, 12uA, coin_sparse run set. 42.19 mC total.
  /*cout << "Adding file 1" << endl;
  ch2->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2793_0_1_-1.root/T", 0); //15.28 mC
  cout << "Adding file 2" << endl;
  ch2->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2817_0_1_-1.root/T", 0); //13.13 mC
  cout << "Adding file 3" << endl;
  ch2->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2843_0_1_-1.root/T", 0); //13.78 mC*/
  
  //x60_3', LD2, 7uA, coin_sparse run set. 17.99 mC total.
  /*cout << "Adding file 1" << endl;
  ch2->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2801_0_1_-1.root/T", 0); //9.86 mC
  cout << "Adding file 2" << endl;
  ch2->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2832_0_1_-1.root/T", 0); //8.13 mC*/

  //x36_2'', LD2, 13uA, coin_sparse run (compare to single photon run)
  /*cout << "Adding file 1" << endl;
    ch2->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_3080_1_-1.root/T", 0); //35.59 mC*/

  //x36_2'', LD2, 7uA, coin_sparse run (compare to single photon run)
  /*cout << "Adding file 1" << endl;
    ch2->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_3096_1_-1.root/T", 0); //8.72 mC*/

  //x36_2'', LD2, 7uA, coin_sparse_low_run (compare to single photon run)
  /*cout << "Adding file 1" << endl;
    ch2->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_3101_1_-1.root/T", 0); //7.71 mC*/


  //single-file load
  /*cout << "Opening file 2" << endl;
  TFile *sparse = TFile::Open("ROOTfiles/COIN/SKIM/nps_hms_skim_2832_0_1_-1.root");
  cout << "File 2 opened" << endl;
  T2 = (TTree*)sparse->Get("T");*/


  cluster::Init(ch2);
  cout << "Loop 2 chain initialized" << endl;

  nentries = fChain->GetEntriesFast();
  cout << "Entries in Loop 2: " << nentries << endl;
  //nentries = 50000;

  hClusE2 = new TH1F("", "", nBins, 0, 8);
  //hClusSize2 = new TH1F("", "", 20, 0, 20);
  //hEvSize2 = new TH2F("", "Cluster Energy vs Cluster Size: Coin_sparse", 20, 0, 20, nBins, 0, 8);

  for (Long64_t jentry=0; jentry<nentries;jentry++) {

    if (jentry%1000 == 0) cout << jentry << " out of " << nentries << " events processed." << endl;

    Long64_t ientry = LoadTree(jentry);
    if (ientry < 0) break;
    GetEntry(jentry);

    if (NPS_cal_nclust < 1 || T_hms_hEDTM_tdcTimeRaw > 0) continue;

    maxClusE2 = *max_element(NPS_cal_clusE, NPS_cal_clusE+Ndata_NPS_cal_clusE);
    clusIndex2 = distance(NPS_cal_clusE, max_element(NPS_cal_clusE, NPS_cal_clusE+Ndata_NPS_cal_clusE));

    if (NPS_cal_clusT[clusIndex2] > minTimeCoin && NPS_cal_clusT[clusIndex2] < maxTimeCoin && NPS_cal_clusX[clusIndex2] > minX && NPS_cal_clusX[clusIndex2] < maxX && NPS_cal_clusY[clusIndex2] > minY && NPS_cal_clusY[clusIndex2] < maxY) {
      hClusE2->Fill(maxClusE2);
      //if (maxClusE2 > 2. && maxClusE2 < 4.) hClusSize2->Fill(NPS_cal_clusSize[clusIndex2]);
      //hEvSize2->Fill(NPS_cal_clusSize[clusIndex2], maxClusE2);
      //hEvSizeDiff->Fill(NPS_cal_clusSize[clusIndex2], maxClusE2, -1/charge2);
      //cout << "event: " << ientry << ", filled " << maxClusE2 << endl;
    }


  }

  hClusE2->Scale(1/charge2, "nosw2");
  //hClusSize2->Scale(1/charge2, "nosw2");

  gRatio1 = new TGraphErrors();
  gRatio2 = new TGraphErrors();

  for (Int_t i = 0; i < nBins; i++) {
    //cout << "h1 bin " << i << " nevents: " << hClusE1->GetBinContent(i) << endl;
    //cout << "h2 bin " << i << " nevents: " << hClusE2->GetBinContent(i) << endl;
    ratio = (hClusE1->GetBinContent(i))/(hClusE2->GetBinContent(i));
    error = (ratio * TMath::Sqrt(1/(charge1*hClusE1->GetBinContent(i)) + 1/(charge2*hClusE2->GetBinContent(i))));
    //cout << "ratio: " << ratio << endl;
    //cout << "x: " << Double_t(i) * 8/80 << endl;
    if (hClusE1->GetBinContent(i) == 0 || hClusE2->GetBinContent(i) == 0) {
      ratio = 0;
      error = 0;
    }
    gRatio1->SetPoint(i, Double_t(i) * 8/nBins, ratio);
    gRatio1->SetPointError(i, 0, error);
    gRatio2->SetPoint(i, Double_t(i) * 8/nBins, ratio);
    gRatio2->SetPointError(i, 0, error);
  }

  fit1 = new TF1("fit1", "pol0", 2.0, 4.0);
  fit1->SetParameter(0, 1);
  gRatio2->Fit("fit1","R");
  wavg = fit1->GetParameter(0);

  /*cClusE1 = new TCanvas();
  hClusE1->Draw();
  
  cClusE2 = new TCanvas();
  hClusE2->Draw();*/

  cClusE = new TCanvas();
  gStyle->SetOptStat(0);
  hClusE1->Draw();
  hClusE1->GetXaxis()->SetTitle("Event Highest Cluster Energy (NPS.cal.clusE) [GeV]");
  hClusE1->GetYaxis()->SetTitle("Counts/Charge [1/mC]");
  hClusE2->Draw("same");
  hClusE2->SetLineColor(kRed);
  TLegend *leg = new TLegend();
  leg->AddEntry(hClusE1, "coin_sparse_low", "l");
  leg->AddEntry(hClusE2, "coin_sparse", "l");
  leg->Draw();
  /*thresh1 = new TLine(0.5, 0, 0.5, hClusE1->GetMaximum());
  thresh2 = new TLine(0.65, 0, 0.65, hClusE1->GetMaximum());
  thresh1->Draw();
  thresh2->Draw();
  thresh1->SetLineColor(kBlack);
  thresh2->SetLineColor(kBlack);*/

  /*cClusSize = new TCanvas();
  gStyle->SetOptStat(0);
  hClusSize1->Draw();
  hClusSize1->GetXaxis()->SetTitle("Cluster Size of Highest-Energy Cluster");
  hClusSize1->GetYaxis()->SetTitle("Counts/Charge [1/mC]");
  hClusSize2->Draw("same");
  hClusSize2->SetLineColor(kRed);
  leg->Draw();*/
  
  /*cEvSize1 = new TCanvas();
  hEvSize1->Draw("colz");
  gPad->SetLogz();
  hEvSize1->GetYaxis()->SetTitle("Event Highest Cluster Energy (NPS.cal.clusE) [GeV]");
  hEvSize1->GetXaxis()->SetTitle("Cluster Size");

  cEvSize2 = new TCanvas();
  hEvSize2->Draw("colz");
  gPad->SetLogz();
  hEvSize2->GetYaxis()->SetTitle("Event Highest Cluster Energy (NPS.cal.clusE) [GeV]");
  hEvSize2->GetXaxis()->SetTitle("Cluster Size");

  cEvSizeDiff = new TCanvas();
  hEvSizeDiff->Draw("colz1");
  hEvSizeDiff->GetYaxis()->SetTitle("Event Highest Cluster Energy (NPS.cal.clusE) [GeV]");
  hEvSizeDiff->GetXaxis()->SetTitle("Cluster Size");*/ 

  /*cRatio1 = new TCanvas();
  gRatio1->Draw("AP");
  gRatio1->SetMarkerStyle(7);
  gRatio1->SetTitle("1 Photon/Coin_sparse (Kin_x36_2'', LD2, 7uA);Event Highest Cluster Energy (NPS.cal.clusE) [GeV];Proportion of Charge-Normalized Events");
  gRatio1->GetXaxis()->SetRangeUser(0, 8);
  l1 = new TLine(0, 1, 8, 1);
  l1->Draw();*/

  cRatio2 = new TCanvas();
  gRatio2->Draw("AP");
  gStyle->SetOptFit(1);
  gRatio2->SetMarkerStyle(7);
  gRatio2->SetTitle("1 Photon/Coin_sparse (Kin_x50_4, LD2, 5uA);Event Highest Cluster Energy (NPS.cal.clusE) [GeV];Proportion of Charge-Normalized Events");
  gRatio2->GetXaxis()->SetRangeUser(1, 5);
  gRatio2->GetYaxis()->SetRangeUser(0.5, 1.5);
  l2 = new TLine(1, 1, 5, 1);
  l2->Draw();
  avgLabel = new TLatex();
  avgLabel->SetNDC();
  avgLabel->SetTextSize(0.05);
  avgLabel->DrawLatex(0.2, 0.8, Form("Avg ratio: %.3f", wavg));

}



void cluster::VtpEff() 
{

  //*1 -> Coin_sparse_low run
  //*2 -> Coin_sparse run
  //Hard-coded values: file paths, charge delivered during runs

  if (!fChain) return;

  Long64_t nentries;
  Double_t maxClusE1;
  Double_t maxClusE2;
  Double_t charge1 = 9.71;
  Double_t charge2 = 8.13;
  Double_t ratio;
  Double_t error;
  TCanvas *cClusE1;
  TCanvas *cClusE2;
  TCanvas *cClusE;
  TCanvas *cRatio;
  TH1F *hClusE1;
  TH1F *hClusE2;
  TGraphErrors *gRatio;
  TTree *T1;
  TTree *T2;
  TLine *l1;
  TLine *thresh1;
  TLine *thresh2;

  //Loop one: coin_sparse_low file
  cout << "----------Loop 1 of 2----------" << endl;
  cout << "Opening file 1" << endl;
  TFile *low = TFile::Open("ROOTfiles/COIN/SKIM/nps_hms_skim_2836_1_-1.root");
  cout << "File 1 opened" << endl;
  T1 = (TTree*)low->Get("T");
  cluster::Init(T1);
  cout << "File 1 tree T initialized" << endl;

  nentries = fChain->GetEntriesFast();
  cout << "Entries in file 1: " << nentries << endl;
  //nentries = 10000;

  hClusE1 = new TH1F("", "VTP Efficiency: Coin_sparse vs Coin_sparse_low (Kin_x60_3', LD2, no hcana time cuts)", 80, 0, 8000);

  for (Long64_t jentry=0; jentry<nentries;jentry++) {

    if (jentry%1000 == 0) cout << jentry << " out of " << nentries << " events processed." << endl;

    Long64_t ientry = LoadTree(jentry);
    if (ientry < 0) break;
    GetEntry(ientry);

    if (Ndata_NPS_cal_vtpClusE < 1 || T_hms_hEDTM_tdcTimeRaw > 0) continue;
    maxClusE1 = *max_element(NPS_cal_vtpClusE, NPS_cal_vtpClusE+Ndata_NPS_cal_vtpClusE);
    hClusE1->Fill(maxClusE1);
    
    
    //cout << "event: " << ientry << ", filled " << maxClusE1 << endl;

    }

  hClusE1->Scale(1/charge1, "nosw2");




  //Loop two: coin_sparse file
  cout << "----------Loop 2 of 2----------" << endl;
  cout << "Opening file 2" << endl;
  TFile *sparse = TFile::Open("ROOTfiles/COIN/SKIM/nps_hms_skim_2832_0_1_-1.root");
  cout << "File 2 opened" << endl;
  T2 = (TTree*)sparse->Get("T");
  cluster::Init(T2);
  cout << "File 2 tree T initialized" << endl;

  nentries = fChain->GetEntriesFast();
  cout << "Entries in file 2: " << nentries << endl;
  //nentries = 10000;

  hClusE2 = new TH1F("", "", 80, 0, 8000);

  for (Long64_t jentry=0; jentry<nentries;jentry++) {

    if (jentry%1000 == 0) cout << jentry << " out of " << nentries << " events processed." << endl;

    Long64_t ientry = LoadTree(jentry);
    if (ientry < 0) break;
    GetEntry(ientry);

    if (Ndata_NPS_cal_vtpClusE < 1 || T_hms_hEDTM_tdcTimeRaw > 0) continue;
    maxClusE2 = *max_element(NPS_cal_vtpClusE, NPS_cal_vtpClusE+Ndata_NPS_cal_vtpClusE);
    hClusE2->Fill(maxClusE2);

    //cout << "event: " << ientry << ", filled " << maxClusE2 << endl;

  }

  hClusE2->Scale(1/charge2, "nosw2");

  gRatio = new TGraphErrors();
  
  for (Int_t i = 0; i < 80; i++) {
    //cout << "h1 bin " << i << " nevents: " << hClusE1->GetBinContent(i) << endl;
    //cout << "h2 bin " << i << " nevents: " << hClusE2->GetBinContent(i) << endl;
    ratio = (hClusE1->GetBinContent(i))/(hClusE2->GetBinContent(i));
    error = (ratio * TMath::Sqrt(1/(charge1*hClusE1->GetBinContent(i)) + 1/(charge2*hClusE2->GetBinContent(i))));
    //cout << "ratio: " << ratio << endl;
    //cout << "x: " << Double_t(i) * 8000/80 << endl;
    if (hClusE1->GetBinContent(i) == 0 || hClusE2->GetBinContent(i) == 0) {
      ratio = 0;
      error = 0;
    }
    gRatio->SetPoint(i, Double_t(i) * 8000/80, ratio);
    gRatio->SetPointError(i, 0, error);
  }

  /*cClusE1 = new TCanvas();
  hClusE1->Draw();
  
  cClusE2 = new TCanvas();
  hClusE2->Draw();*/

  cClusE = new TCanvas();
  gStyle->SetOptStat(0);
  hClusE1->Draw();
  hClusE1->GetXaxis()->SetTitle("Event Highest Cluster Energy (NPS.cal.vtpClusE) [MeV]");
  hClusE1->GetYaxis()->SetTitle("Counts/Charge [1/mC]");
  hClusE2->Draw("same");
  hClusE2->SetLineColor(kRed);
  TLegend *leg = new TLegend();
  leg->AddEntry(hClusE1, "coin_sparse_low", "l");
  leg->AddEntry(hClusE2, "coin_sparse", "l");
  leg->Draw();
  /*thresh1 = new TLine(0.5, 0, 0.5, hClusE1->GetMaximum());
  thresh2 = new TLine(0.65, 0, 0.65, hClusE1->GetMaximum());
  thresh1->Draw();
  thresh2->Draw();
  thresh1->SetLineColor(kBlack);
  thresh2->SetLineColor(kBlack);*/

  cRatio = new TCanvas();
  gRatio->Draw("AP");
  gRatio->SetMarkerStyle(7);
  gRatio->SetTitle("Coin_sparse_low/Coin_sparse (Kin_x60_3', LD2, no hcana time cuts);Event Highest Cluster Energy (NPS.cal.vtpClusE) [MeV];Proportion of Charge-Normalized Events");
  gRatio->GetXaxis()->SetRangeUser(0, 8000);
  l1 = new TLine(0, 1, 8000, 1);
  l1->Draw();

}


void cluster::VtpCoinEff() 
{

  //*1 -> Coin_sparse_low run
  //*2 -> Coin_sparse run
  //Hard-coded values: file paths, charge delivered during runs

  if (!fChain) return;

  Long64_t nentries;
  Int_t minTime = 144;
  Int_t maxTime = 164;
  Int_t minX = 6;
  Int_t maxX = 27;
  Int_t minY = 2;
  Int_t maxY = 33;
  Double_t maxClusE1;
  Double_t maxClusE2;
  Double_t charge1 = 28.5;
  Double_t charge2 = 35.59;
  Double_t ratio;
  Double_t error;
  Int_t clusIndex1;
  Int_t clusIndex2;
  TCanvas *cClusE1;
  TCanvas *cClusE2;
  TCanvas *cClusE;
  TCanvas *cRatio1;
  TCanvas *cRatio2;
  TH1F *hClusE1;
  TH1F *hClusE2;
  Int_t nBins = 80;
  TGraphErrors *gRatio1;
  TGraphErrors *gRatio2;
  TChain *ch1;
  TChain *ch2;
  TLine *l1;
  TLine *l2;

  //Loop one: coin_sparse_low files
  cout << "----------Loop 1 of 2----------" << endl;

  ch1 = new TChain ("T", "");
  
  cout << "Created Loop 1 chain" << endl;

  //x50_4, LH2, 12uA, coin_sparse_low run set. 86.47 mC total.
  /*cout << "Adding file 1" << endl;
  ch1->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2550_1_-1.root/T", 0); //14.69 mC
  cout << "Adding file 2" << endl;
  ch1->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2603_1_-1.root/T", 0); //14.11 mC
  cout << "Adding file 3" << endl;
  ch1->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2632_1_-1.root/T", 0); //13.92 mC
  cout << "Adding file 4" << endl;
  ch1->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2657_1_-1.root/T", 0); //14.2 mC
  cout << "Adding file 5" << endl;
  ch1->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2684_1_-1.root/T", 0); //14.08 mC
  cout << "Adding file 6" << endl;
  ch1->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2710_1_-1.root/T", 0); //15.47 mC*/

  //x50_4, LD2, 5uA, coin_sparse_low run set. 52.47 mC total.
  /*cout << "Adding file 1" << endl;
  ch1->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2452_1_-1.root/T", 0); //8.66 mC
  cout << "Adding file 2" << endl;
  ch1->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2478_1_-1.root/T", 0); //6.5 mC
  cout << "Adding file 3" << endl;
  ch1->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2534_1_-1.root/T", 0); //5.8 mC
  cout << "Adding file 4" << endl;
  ch1->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2588_1_-1.root/T", 0); //5.76 mC
  cout << "Adding file 5" << endl;
  ch1->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2621_1_-1.root/T", 0); //6.33 mC
  cout << "Adding file 6" << endl;
  ch1->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2645_1_-1.root/T", 0); //7.01 mC
  cout << "Adding file 7" << endl;
  ch1->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2670_1_-1.root/T", 0); //6.78 mC
  cout << "Adding file 8" << endl;
  ch1->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2726_0_1_-1.root/T", 0); //5.63 mC*/

  //x60_3', LH2, 12uA, coin_sparse_low run set. 43.44 mC total.
  /*cout << "Adding file 1" << endl;
  ch1->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2794_0_1_-1.root/T", 0); //15.69 mC
  cout << "Adding file 2" << endl;
  ch1->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2820_0_1_-1.root/T", 0); //14.05 mC
  cout << "Adding file 3" << endl;
  ch1->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2846_0_1_-1.root/T", 0); //13.7 mC*/

  //x60_3', LD2, 7uA, coin_sparse_low run set. 18.07 mC total.
  /*cout << "Adding file 1" << endl;
  ch1->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2805_0_1_-1.root/T", 0); //8.36 mC
  cout << "Adding file 2" << endl;
  ch1->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2836_1_-1.root/T", 0); //9.71 mC*/

  //x36_2'', LD2, 13uA, single photon run
  cout << "Adding file 1" << endl;
    ch1->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_3104_1_-1.root/T", 0); //28.5 mC

  //x36_2'', LD2, 7uA, single photon run
  /*cout << "Adding file 1" << endl;
    ch1->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_3105_1_-1.root/T", 0); //18.44 mC*/


  //load one file at a time
  /*cout << "Opening file 1" << endl;
  TFile *low = TFile::Open("ROOTfiles/COIN/SKIM/nps_hms_skim_2836_1_-1.root");
  cout << "File 1 opened" << endl;
  T1 = (TTree*)low->Get("T");*/



  cluster::Init(ch1);
  cout << "Loop 1 chain initialized" << endl;

  nentries = fChain->GetEntriesFast();
  cout << "Entries in file 1: " << nentries << endl;
  //nentries = 10000;

  hClusE1 = new TH1F("", "VTP Efficiency: 1 Photon vs Coin_sparse (Kin_x36_2'', LD2, 13uA)", nBins, 0, 8000);

  for (Long64_t jentry=0; jentry<nentries;jentry++) {

    if (jentry%1000 == 0) cout << jentry << " out of " << nentries << " events processed." << endl;

    Long64_t ientry = LoadTree(jentry);
    if (ientry < 0) break;
    GetEntry(jentry);

    if (Ndata_NPS_cal_vtpClusE < 1 || T_hms_hEDTM_tdcTimeRaw > 0) continue;

    maxClusE1 = *max_element(NPS_cal_vtpClusE, NPS_cal_vtpClusE+Ndata_NPS_cal_vtpClusE);
    clusIndex1 = distance(NPS_cal_vtpClusE, max_element(NPS_cal_vtpClusE, NPS_cal_vtpClusE+Ndata_NPS_cal_vtpClusE));

    //Following if statement checks:
    //-Is the cluster in the coincidence time peak (roughly 148 to 160ns for VTP)
    //-Is the cluster centered in the middle of the calorimeter. "Middle" meaning its center is not in the two outermost layers or columns. As of 11/18/23 columns 0-3 have been removed, so column 4 is effectively the edge on the low-x side. So, we don't want the cluster to be centered in columns 4, 5, 28, and 29, nor in rows 0, 1, 34, and 35. The VTPs only record cluster coordinates as row or column numbers, so we just have the vtpClusX >= 6 and <= 27 and vtpClusY >= 2 and <= 33.

    if (4*NPS_cal_vtpClusTime[clusIndex1] >= minTime && 4*NPS_cal_vtpClusTime[clusIndex1] <= maxTime && NPS_cal_vtpClusX[clusIndex1] >= minX && NPS_cal_vtpClusX[clusIndex1] <= maxX && NPS_cal_vtpClusY[clusIndex1] >= minY && NPS_cal_vtpClusY[clusIndex1] <= maxY) {
      hClusE1->Fill(maxClusE1);
      //cout << "event: " << ientry << ", filled " << maxClusE1 << endl;
    }
    

  }

  hClusE1->Scale(1/charge1, "nosw2");



  //Repeat same process for coin_sparse file
  //Loop two: coin_sparse file
  cout << "----------Loop 2 of 2----------" << endl;

  ch2 = new TChain("T", "");

  cout << "Created Loop 2 chain" << endl;

  //x50_4, LH2, 12uA, coin_sparse run set. 83.94 mC total.
  /*cout << "Adding file 1" << endl; 
  ch2->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2548_0_1_-1.root/T", 0); //14.7 mC
  cout << "Adding file 2" << endl;
  ch2->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2600_0_1_-1.root/T", 0); //15.79 mC
  cout << "Adding file 3" << endl;
  ch2->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2629_0_1_-1.root/T", 0); //14.11 mC
  cout << "Adding file 4" << endl;
  ch2->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2653_0_1_-1.root/T", 0); //13.68 mC
  cout << "Adding file 5" << endl;
  ch2->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2681_0_1_-1.root/T", 0); //11.74 mC
  cout << "Adding file 6" << endl;
  ch2->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2706_0_1_-1.root/T", 0); //13.92 mC*/

  //x50_4, LD2, 5uA, coin_sparse run set. 49.82 mC total.
  /*cout << "Adding file 1" << endl; 
  ch2->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2449_0_1_-1.root/T", 0); //6.61 mC
  cout << "Adding file 2" << endl;
  ch2->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2476_0_1_-1.root/T", 0); //6.62 mC
  cout << "Adding file 3" << endl;
  ch2->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2531_0_1_-1.root/T", 0); //6.09 mC
  cout << "Adding file 4" << endl;
  ch2->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2584_0_1_-1.root/T", 0); //6.44 mC
  cout << "Adding file 5" << endl;
  ch2->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2615_0_1_-1.root/T", 0); //6.38 mC
  cout << "Adding file 6" << endl;
  ch2->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2641_0_1_-1.root/T", 0); //5.3 mC
  cout << "Adding file 7" << endl;
  ch2->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2666_0_1_-1.root/T", 0); //6.67 mC
  cout << "Adding file 8" << endl;
  ch2->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2723_0_1_-1.root/T", 0); //5.71 mC*/

  //x60_3', LH2, 12uA, coin_sparse run set. 42.19 mC total.
  /*cout << "Adding file 1" << endl;
  ch2->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2793_0_1_-1.root/T", 0); //15.28 mC
  cout << "Adding file 2" << endl;
  ch2->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2817_0_1_-1.root/T", 0); //13.13 mC
  cout << "Adding file 3" << endl;
  ch2->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2843_0_1_-1.root/T", 0); //13.78 mC*/

  //x60_3', LD2, 7uA, coin_sparse run set. 17.99 mC total.
  /*cout << "Adding file 1" << endl;
  ch2->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2801_0_1_-1.root/T", 0); //9.86 mC
  cout << "Adding file 2" << endl;
  ch2->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_2832_0_1_-1.root/T", 0); //8.13 mC*/

  //x36_2'', LD2, 13uA, coin_sparse run (compare to single photon run)
  cout << "Adding file 1" << endl;
    ch2->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_3080_1_-1.root/T", 0); //35.59 mC

  //x36_2'', LD2, 7uA, coin_sparse run (compare to single photon run)
  /*cout << "Adding file 1" << endl;
    ch2->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_3096_1_-1.root/T", 0); //8.72 mC*/

  //x36_2'', LD2, 7uA, coin_sparse_low_run (compare to single photon run)
  /*cout << "Adding file 1" << endl;
    ch2->Add("ROOTfiles/COIN/SKIM/nps_hms_skim_3101_1_-1.root/T", 0); //7.71 mC*/


  //single-file load
  /*cout << "Opening file 2" << endl;
  TFile *sparse = TFile::Open("ROOTfiles/COIN/SKIM/nps_hms_skim_2832_0_1_-1.root");
  cout << "File 2 opened" << endl;
  T2 = (TTree*)sparse->Get("T");*/



  cluster::Init(ch2);
  cout << "Loop 2 chain initialized" << endl;

  nentries = fChain->GetEntriesFast();
  cout << "Entries in file 2: " << nentries << endl;
  //nentries = 10000;

  hClusE2 = new TH1F("", "", nBins, 0, 8000);

  for (Long64_t jentry=0; jentry<nentries;jentry++) {

    if (jentry%1000 == 0) cout << jentry << " out of " << nentries << " events processed." << endl;

    Long64_t ientry = LoadTree(jentry);
    if (ientry < 0) break;
    GetEntry(jentry);

    if (Ndata_NPS_cal_vtpClusE < 1 || T_hms_hEDTM_tdcTimeRaw > 0) continue;

    maxClusE2 = *max_element(NPS_cal_vtpClusE, NPS_cal_vtpClusE+Ndata_NPS_cal_vtpClusE);
    clusIndex2 = distance(NPS_cal_vtpClusE, max_element(NPS_cal_vtpClusE, NPS_cal_vtpClusE+Ndata_NPS_cal_vtpClusE));

    if (4*NPS_cal_vtpClusTime[clusIndex2] >= minTime && 4*NPS_cal_vtpClusTime[clusIndex2] <= maxTime && NPS_cal_vtpClusX[clusIndex2] >= minX && NPS_cal_vtpClusX[clusIndex2] <= maxX && NPS_cal_vtpClusY[clusIndex2] >= minY && NPS_cal_vtpClusY[clusIndex2] <= maxY) {
      hClusE2->Fill(maxClusE2);
      //cout << "event: " << ientry << ", filled " << maxClusE2 << endl;
    }

  }

  hClusE2->Scale(1/charge2, "nosw2");

  gRatio1 = new TGraphErrors();
  gRatio2 = new TGraphErrors();
  
  for (Int_t i = 0; i < nBins; i++) {
    //cout << "h1 bin " << i << " nevents: " << hClusE1->GetBinContent(i) << endl;
    //cout << "h2 bin " << i << " nevents: " << hClusE2->GetBinContent(i) << endl;
    ratio = (hClusE1->GetBinContent(i))/(hClusE2->GetBinContent(i));
    error = (ratio * TMath::Sqrt(1/(charge1*hClusE1->GetBinContent(i)) + 1/(charge2*hClusE2->GetBinContent(i))));
    //cout << "ratio: " << ratio << endl;
    //cout << "x: " << Double_t(i) * 8000/80 << endl;
    if (hClusE1->GetBinContent(i) == 0 || hClusE2->GetBinContent(i) == 0) {
      ratio = 0;
      error = 0;
    }
    gRatio1->SetPoint(i, Double_t(i) * 8000/nBins, ratio);
    gRatio1->SetPointError(i, 0, error);
    gRatio2->SetPoint(i, Double_t(i) * 8000/nBins, ratio);
    gRatio2->SetPointError(i, 0, error);
  }

  /*cClusE1 = new TCanvas();
  hClusE1->Draw();
  
  cClusE2 = new TCanvas();
  hClusE2->Draw();*/

  cClusE = new TCanvas();
  gStyle->SetOptStat(0);
  hClusE1->Draw();
  hClusE1->GetXaxis()->SetTitle("Event Highest Cluster Energy (NPS.cal.vtpClusE) [MeV]");
  hClusE1->GetYaxis()->SetTitle("Counts/Charge [1/mC]");
  hClusE2->Draw("same");
  hClusE2->SetLineColor(kRed);
  TLegend *leg = new TLegend();
  leg->AddEntry(hClusE1, "1 photon", "l");
  leg->AddEntry(hClusE2, "coin_sparse", "l");
  leg->Draw();
  /*thresh1 = new TLine(0.5, 0, 0.5, hClusE1->GetMaximum());
  thresh2 = new TLine(0.65, 0, 0.65, hClusE1->GetMaximum());
  thresh1->Draw();
  thresh2->Draw();
  thresh1->SetLineColor(kBlack);
  thresh2->SetLineColor(kBlack);*/

  cRatio1 = new TCanvas();
  gRatio1->Draw("AP");
  gRatio1->SetMarkerStyle(7);
  gRatio1->SetTitle("1 Photon/Coin_sparse (Kin_x36_2'', LD2, 13uA);Event Highest Cluster Energy (NPS.cal.vtpClusE) [MeV];Proportion of Charge-Normalized Events");
  gRatio1->GetXaxis()->SetRangeUser(0, 8000);
  l1 = new TLine(0, 1, 8000, 1);
  l1->Draw();

  cRatio2 = new TCanvas();
  gRatio2->Draw("AP");
  gRatio2->SetMarkerStyle(7);
  gRatio2->SetTitle("1 Photon/Coin_sparse (Kin_x36_2'', LD2, 13uA);Event Highest Cluster Energy (NPS.cal.vtpClusE) [MeV];Proportion of Charge-Normalized Events");
  gRatio2->GetXaxis()->SetRangeUser(1000, 5000);
  gRatio2->GetYaxis()->SetRangeUser(0.5, 1.5);
  l1 = new TLine(1000, 1, 5000, 1);
  l1->Draw();

}


void cluster::CompareClusE()
{

  if (!fChain) return;

  Long64_t nentries;
  Double_t minTime = 147.0;
  Double_t maxTime = 153.0;
  Double_t minX = -19.44;
  Double_t maxX = 28.08;
  Double_t minY = -34.56;
  Double_t maxY = 34.56;
  Double_t maxClusE;
  Double_t maxVtpClusE;
  Double_t clusT;
  Double_t vtpClusT;
  Double_t clusX;
  Double_t vtpClusX;
  Double_t clusY;
  Double_t vtpClusY;
  Double_t diffE;
  Double_t diffT;
  Double_t diffX;
  Double_t diffY;
  Double_t charge1 = 52.47;
  Double_t charge2 = 49.82;
  Int_t clusIndex;
  Int_t vtpClusIndex;
  TCanvas *cCompare;
  TCanvas *cDifference;
  TCanvas *cDifferenceT;
  TH2F *hCompare;
  TH1F *hDifference0;
  TH1F *hDifference1;
  TH1F *hDifference2;
  TH1F *hDifference3;
  TH1F *hDifference4;
  TH1F *hDifference5;
  TH1F *hDifferenceT;

  hCompare = new TH2F("", "HCANA vs VTP Highest Cluster Energy (x50_4, coin_sparse, LD2, 5uA)", 80, 0, 8, 80, 0, 8);
  hDifference0 = new TH1F("", "Difference in Highest Cluster Energy (HCANA-VTP, x50_4, coin_sparse, LD2, 5uA)", 160, -8, 8);
  hDifference1 = new TH1F("", "", 160, -8, 8);
  hDifference2 = new TH1F("", "", 160, -8, 8);
  hDifference3 = new TH1F("", "", 160, -8, 8);
  hDifference4 = new TH1F("", "", 160, -8, 8);
  hDifference5 = new TH1F("", "", 160, -8, 8);
  hDifferenceT = new TH1F("", "Difference in cluster time (HCANA-VTP)", 200, -200, 200);

  nentries = fChain->GetEntriesFast();
  //nentries = 50000;

  for (Long64_t jentry=0; jentry<nentries;jentry++) {

    if (jentry%1000 == 0) 
      cout << jentry << " out of " << nentries << " events processed." << endl;

    Long64_t ientry = LoadTree(jentry);
    if (ientry < 0) break;
    GetEntry(jentry);

    maxClusE = 0;
    maxVtpClusE = 0;
    clusT = 0;
    vtpClusT = 0;
    clusX = 0;
    vtpClusX = 0;
    clusY = 0;
    vtpClusY = 0;

    if (NPS_cal_nclust < 1 || T_hms_hEDTM_tdcTimeRaw > 0) continue;

    maxClusE = *max_element(NPS_cal_clusE, NPS_cal_clusE+Ndata_NPS_cal_clusE);
    clusIndex = distance(NPS_cal_clusE, max_element(NPS_cal_clusE, NPS_cal_clusE+Ndata_NPS_cal_clusE));
    clusT = NPS_cal_clusT[clusIndex];
    clusX = NPS_cal_clusX[clusIndex];
    clusY = NPS_cal_clusY[clusIndex];

    maxVtpClusE = *max_element(NPS_cal_vtpClusE, NPS_cal_vtpClusE+Ndata_NPS_cal_vtpClusE) / 1000; //vtp energies are in MeV by default, hcana in GeV
    vtpClusIndex = distance(NPS_cal_vtpClusE, max_element(NPS_cal_vtpClusE, NPS_cal_vtpClusE+Ndata_NPS_cal_vtpClusE));
    vtpClusT = 4*NPS_cal_vtpClusTime[vtpClusIndex];
    vtpClusX = 2.16*NPS_cal_vtpClusX[vtpClusIndex] - 31.32;
    vtpClusY = 2.16*NPS_cal_vtpClusY[vtpClusIndex] - 37.8;

    if (maxClusE == 0 || maxVtpClusE == 0) continue;
    
    diffE = maxClusE - maxVtpClusE;
    diffT = clusT - vtpClusT;
    diffX = clusX - vtpClusX;
    diffY = clusY - vtpClusY;

    hDifference0->Fill(diffE);
    if (vtpClusT > 110 && vtpClusT <190) {
      hDifference1->Fill(diffE);
      if (diffT > -2 && diffT < 2) {
	hDifference2->Fill(diffE);
	if (diffX > -1.08 && diffX < 1.08 && diffY > -1.08 && diffY < 1.08) {
	  hDifference3->Fill(diffE);
	  if (clusX > minX && clusX < maxX && clusY > minY && clusY < maxY) {
	    hDifference4->Fill(diffE);
	    if (clusT > minTime && clusT < maxTime) hDifference5->Fill(diffE);
	  }
	}
      }
    }

    //if (diffT > -2 && diffT < 2 /*&& diffX > -1.08 && diffX < 1.08 && diffY > -1.08 && diffY < 1.08 && clusX > minX && clusX < maxX && clusY > minY && clusY < maxY && clusT > minTime && clusT < maxTime /*&& diffE > -0.01 && diffE < 0.01*/) {
      hCompare->Fill(maxVtpClusE, maxClusE);
      //hDifference->Fill(diffE);
      //hDifferenceT->Fill(diffT);
      //}
  }

  cCompare = new TCanvas();
  hCompare->Draw("colz");
  gPad->SetLogz();
  hCompare->GetXaxis()->SetTitle("VTP Cluster Energy [GeV]");
  hCompare->GetYaxis()->SetTitle("HCANA Cluster Energy [GeV]");

  cDifference = new TCanvas();
  hDifference0->Draw("same");
  hDifference0->GetXaxis()->SetTitle("Cluster Energy Difference [GeV]");
  hDifference0->SetLineColor(kBlack);

  hDifference1->Draw("same");
  hDifference1->SetLineColor(kBlue);

  hDifference2->Draw("same");
  hDifference2->SetLineColor(kRed);

  hDifference3->Draw("same");
  hDifference3->SetLineColor(kBlue);
  hDifference3->SetFillColor(kBlue);

  hDifference4->Draw("same");
  hDifference4->SetLineColor(kRed);
  hDifference4->SetFillColor(kRed);

  hDifference5->Draw("same");
  hDifference5->SetLineColor(kGreen);
  hDifference5->SetFillColor(kGreen);

  /*hDifference0->Draw("same");
  hDifference0->GetXaxis()->SetTitle("Cluster Energy Difference [GeV]");
  hDifference0->SetLineColor(kBlack);*/

  TLegend *leg = new TLegend();
  leg->AddEntry(hDifference0, "No cuts", "f");
  leg->AddEntry(hDifference1, "110 < VTP Clus Time < 190", "f");
  leg->AddEntry(hDifference2, "Same Clus Time", "f");
  leg->AddEntry(hDifference3, "Same Clus Position", "f");
  leg->AddEntry(hDifference4, "Remove Edge Blocks", "f");
  leg->AddEntry(hDifference5, "Coin Time Peak", "f");
  leg->Draw();

  /*cDifferenceT = new TCanvas();
    hDifferenceT->Draw();*/


}



void cluster::MaxClusE(Long64_t entry)
{
  if (!fChain) return;

  Double_t maxClusE;

  fChain->GetEntry(entry);

  cout << "Event " << fEvtHdr_fEvtNum << endl;
  cout << "# of clusters: " << NPS_cal_nclust << endl;
  cout << "Cluster energies:" << endl;
  
  for (Int_t i = 0; i < Ndata_NPS_cal_clusE; i++) {
    cout << NPS_cal_clusE[i] << ", ";
  }

  cout << endl << endl;

  if (NPS_cal_nclust < 1) maxClusE = 0;
  else {
    maxClusE = *max_element(NPS_cal_clusE, NPS_cal_clusE+Ndata_NPS_cal_clusE);
  }

  cout << "Max cluster E for Event " << fEvtHdr_fEvtNum << ": " << maxClusE << endl;

}
