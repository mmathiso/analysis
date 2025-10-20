//////////////////////////////////////////////////////////
// This class has been automatically generated on
// Wed Jul 26 17:40:10 2023 by ROOT version 6.22/06
// from TTree T/Hall A Analyzer Output DST
// found on file: ROOTfiles/../nps_hallc_286.root
//////////////////////////////////////////////////////////

#ifndef TOffset_h
#define TOffset_h

#include <TROOT.h>
#include <TChain.h>
#include <TFile.h>
#include <TClass.h>
#include <TLatex.h>

// Header file for the classes stored in the TTree if any.
#include "THaEvent.h"
#include "THaEvent.h"

class TOffset {
public :
   TTree          *fChain;   //!pointer to the analyzed TTree or TChain
   Int_t           fCurrent; //!current Tree number in a TChain

// Fixed size dimensions of array or collections stored in the TTree if any.

   // Declaration of leaf types
   Int_t           Ndata_NPS_cal_fly_adcCounter;
   Double_t        NPS_cal_fly_adcCounter[120];   //[Ndata.NPS.cal.fly.adcCounter]
   Int_t           Ndata_NPS_cal_fly_adcErrorFlag;
   Double_t        NPS_cal_fly_adcErrorFlag[120];   //[Ndata.NPS.cal.fly.adcErrorFlag]
   Int_t           Ndata_NPS_cal_fly_adcPed;
   Double_t        NPS_cal_fly_adcPed[120];   //[Ndata.NPS.cal.fly.adcPed]
   Int_t           Ndata_NPS_cal_fly_adcPedRaw;
   Double_t        NPS_cal_fly_adcPedRaw[120];   //[Ndata.NPS.cal.fly.adcPedRaw]
   Int_t           Ndata_NPS_cal_fly_adcPulseAmp;
   Double_t        NPS_cal_fly_adcPulseAmp[120];   //[Ndata.NPS.cal.fly.adcPulseAmp]
   Int_t           Ndata_NPS_cal_fly_adcPulseAmpRaw;
   Double_t        NPS_cal_fly_adcPulseAmpRaw[120];   //[Ndata.NPS.cal.fly.adcPulseAmpRaw]
   Int_t           Ndata_NPS_cal_fly_adcPulseInt;
   Double_t        NPS_cal_fly_adcPulseInt[120];   //[Ndata.NPS.cal.fly.adcPulseInt]
   Int_t           Ndata_NPS_cal_fly_adcPulseIntRaw;
   Double_t        NPS_cal_fly_adcPulseIntRaw[120];   //[Ndata.NPS.cal.fly.adcPulseIntRaw]
   Int_t           Ndata_NPS_cal_fly_adcPulseTime;
   Double_t        NPS_cal_fly_adcPulseTime[120];   //[Ndata.NPS.cal.fly.adcPulseTime]
   Int_t           Ndata_NPS_cal_fly_adcPulseTimeRaw;
   Double_t        NPS_cal_fly_adcPulseTimeRaw[120];   //[Ndata.NPS.cal.fly.adcPulseTimeRaw]
   Int_t           Ndata_NPS_cal_fly_adcSampPed;
   Double_t        NPS_cal_fly_adcSampPed[120];   //[Ndata.NPS.cal.fly.adcSampPed]
   Int_t           Ndata_NPS_cal_fly_adcSampPedRaw;
   Double_t        NPS_cal_fly_adcSampPedRaw[120];   //[Ndata.NPS.cal.fly.adcSampPedRaw]
   Int_t           Ndata_NPS_cal_fly_adcSampPulseAmp;
   Double_t        NPS_cal_fly_adcSampPulseAmp[120];   //[Ndata.NPS.cal.fly.adcSampPulseAmp]
   Int_t           Ndata_NPS_cal_fly_adcSampPulseAmpRaw;
   Double_t        NPS_cal_fly_adcSampPulseAmpRaw[120];   //[Ndata.NPS.cal.fly.adcSampPulseAmpRaw]
   Int_t           Ndata_NPS_cal_fly_adcSampPulseInt;
   Double_t        NPS_cal_fly_adcSampPulseInt[120];   //[Ndata.NPS.cal.fly.adcSampPulseInt]
   Int_t           Ndata_NPS_cal_fly_adcSampPulseIntRaw;
   Double_t        NPS_cal_fly_adcSampPulseIntRaw[120];   //[Ndata.NPS.cal.fly.adcSampPulseIntRaw]
   Int_t           Ndata_NPS_cal_fly_adcSampPulseTime;
   Double_t        NPS_cal_fly_adcSampPulseTime[120];   //[Ndata.NPS.cal.fly.adcSampPulseTime]
   Int_t           Ndata_NPS_cal_fly_adcSampPulseTimeRaw;
   Double_t        NPS_cal_fly_adcSampPulseTimeRaw[120];   //[Ndata.NPS.cal.fly.adcSampPulseTimeRaw]
   Int_t           Ndata_NPS_cal_fly_adcSampWaveform;
   Double_t        NPS_cal_fly_adcSampWaveform[123536];   //[Ndata.NPS.cal.fly.adcSampWaveform]
   Int_t           Ndata_NPS_cal_fly_block_clusterID;
   Double_t        NPS_cal_fly_block_clusterID[1147];   //[Ndata.NPS.cal.fly.block_clusterID]
   Int_t           Ndata_NPS_cal_fly_e;
   Double_t        NPS_cal_fly_e[1147];   //[Ndata.NPS.cal.fly.e]
   Int_t           Ndata_NPS_cal_fly_goodAdcMult;
   Double_t        NPS_cal_fly_goodAdcMult[1147];   //[Ndata.NPS.cal.fly.goodAdcMult]
   Int_t           Ndata_NPS_cal_fly_goodAdcPed;
   Double_t        NPS_cal_fly_goodAdcPed[1147];   //[Ndata.NPS.cal.fly.goodAdcPed]
   Int_t           Ndata_NPS_cal_fly_goodAdcPulseAmp;
   Double_t        NPS_cal_fly_goodAdcPulseAmp[1147];   //[Ndata.NPS.cal.fly.goodAdcPulseAmp]
   Int_t           Ndata_NPS_cal_fly_goodAdcPulseInt;
   Double_t        NPS_cal_fly_goodAdcPulseInt[1147];   //[Ndata.NPS.cal.fly.goodAdcPulseInt]
   Int_t           Ndata_NPS_cal_fly_goodAdcPulseIntRaw;
   Double_t        NPS_cal_fly_goodAdcPulseIntRaw[1147];   //[Ndata.NPS.cal.fly.goodAdcPulseIntRaw]
   Int_t           Ndata_NPS_cal_fly_goodAdcPulseTime;
   Double_t        NPS_cal_fly_goodAdcPulseTime[1147];   //[Ndata.NPS.cal.fly.goodAdcPulseTime]
   Int_t           Ndata_NPS_cal_fly_goodAdcTdcDiffTime;
   Double_t        NPS_cal_fly_goodAdcTdcDiffTime[1147];   //[Ndata.NPS.cal.fly.goodAdcTdcDiffTime]
   Int_t           Ndata_NPS_cal_fly_numGoodAdcHits;
   Double_t        NPS_cal_fly_numGoodAdcHits[1147];   //[Ndata.NPS.cal.fly.numGoodAdcHits]
   Double_t        NPS_cal_eprtrack;
   Double_t        NPS_cal_eprtracknorm;
   Double_t        NPS_cal_etot;
   Double_t        NPS_cal_etottracknorm;
   Double_t        NPS_cal_etrack;
   Double_t        NPS_cal_fly_earray;
   Double_t        NPS_cal_fly_nclust;
   Double_t        NPS_cal_fly_ntracks;
   Double_t        NPS_cal_fly_totNumAdcHits;
   Double_t        NPS_cal_fly_totNumGoodAdcHits;
   Double_t        NPS_cal_nclust;
   Double_t        NPS_cal_nhits;
 //THaEvent        *Event_Branch;
   ULong64_t       fEvtHdr_fEvtTime;
   UInt_t          fEvtHdr_fEvtNum;
   UInt_t          fEvtHdr_fEvtType;
   UInt_t          fEvtHdr_fEvtLen;
   Int_t           fEvtHdr_fHelicity;
   UInt_t          fEvtHdr_fTrigBits;
   UInt_t          fEvtHdr_fRun;

   // List of branches
   TBranch        *b_Ndata_NPS_cal_fly_adcCounter;   //!
   TBranch        *b_NPS_cal_fly_adcCounter;   //!
   TBranch        *b_Ndata_NPS_cal_fly_adcErrorFlag;   //!
   TBranch        *b_NPS_cal_fly_adcErrorFlag;   //!
   TBranch        *b_Ndata_NPS_cal_fly_adcPed;   //!
   TBranch        *b_NPS_cal_fly_adcPed;   //!
   TBranch        *b_Ndata_NPS_cal_fly_adcPedRaw;   //!
   TBranch        *b_NPS_cal_fly_adcPedRaw;   //!
   TBranch        *b_Ndata_NPS_cal_fly_adcPulseAmp;   //!
   TBranch        *b_NPS_cal_fly_adcPulseAmp;   //!
   TBranch        *b_Ndata_NPS_cal_fly_adcPulseAmpRaw;   //!
   TBranch        *b_NPS_cal_fly_adcPulseAmpRaw;   //!
   TBranch        *b_Ndata_NPS_cal_fly_adcPulseInt;   //!
   TBranch        *b_NPS_cal_fly_adcPulseInt;   //!
   TBranch        *b_Ndata_NPS_cal_fly_adcPulseIntRaw;   //!
   TBranch        *b_NPS_cal_fly_adcPulseIntRaw;   //!
   TBranch        *b_Ndata_NPS_cal_fly_adcPulseTime;   //!
   TBranch        *b_NPS_cal_fly_adcPulseTime;   //!
   TBranch        *b_Ndata_NPS_cal_fly_adcPulseTimeRaw;   //!
   TBranch        *b_NPS_cal_fly_adcPulseTimeRaw;   //!
   TBranch        *b_Ndata_NPS_cal_fly_adcSampPed;   //!
   TBranch        *b_NPS_cal_fly_adcSampPed;   //!
   TBranch        *b_Ndata_NPS_cal_fly_adcSampPedRaw;   //!
   TBranch        *b_NPS_cal_fly_adcSampPedRaw;   //!
   TBranch        *b_Ndata_NPS_cal_fly_adcSampPulseAmp;   //!
   TBranch        *b_NPS_cal_fly_adcSampPulseAmp;   //!
   TBranch        *b_Ndata_NPS_cal_fly_adcSampPulseAmpRaw;   //!
   TBranch        *b_NPS_cal_fly_adcSampPulseAmpRaw;   //!
   TBranch        *b_Ndata_NPS_cal_fly_adcSampPulseInt;   //!
   TBranch        *b_NPS_cal_fly_adcSampPulseInt;   //!
   TBranch        *b_Ndata_NPS_cal_fly_adcSampPulseIntRaw;   //!
   TBranch        *b_NPS_cal_fly_adcSampPulseIntRaw;   //!
   TBranch        *b_Ndata_NPS_cal_fly_adcSampPulseTime;   //!
   TBranch        *b_NPS_cal_fly_adcSampPulseTime;   //!
   TBranch        *b_Ndata_NPS_cal_fly_adcSampPulseTimeRaw;   //!
   TBranch        *b_NPS_cal_fly_adcSampPulseTimeRaw;   //!
   TBranch        *b_Ndata_NPS_cal_fly_adcSampWaveform;   //!
   TBranch        *b_NPS_cal_fly_adcSampWaveform;   //!
   TBranch        *b_Ndata_NPS_cal_fly_block_clusterID;   //!
   TBranch        *b_NPS_cal_fly_block_clusterID;   //!
   TBranch        *b_Ndata_NPS_cal_fly_e;   //!
   TBranch        *b_NPS_cal_fly_e;   //!
   TBranch        *b_Ndata_NPS_cal_fly_goodAdcMult;   //!
   TBranch        *b_NPS_cal_fly_goodAdcMult;   //!
   TBranch        *b_Ndata_NPS_cal_fly_goodAdcPed;   //!
   TBranch        *b_NPS_cal_fly_goodAdcPed;   //!
   TBranch        *b_Ndata_NPS_cal_fly_goodAdcPulseAmp;   //!
   TBranch        *b_NPS_cal_fly_goodAdcPulseAmp;   //!
   TBranch        *b_Ndata_NPS_cal_fly_goodAdcPulseInt;   //!
   TBranch        *b_NPS_cal_fly_goodAdcPulseInt;   //!
   TBranch        *b_Ndata_NPS_cal_fly_goodAdcPulseIntRaw;   //!
   TBranch        *b_NPS_cal_fly_goodAdcPulseIntRaw;   //!
   TBranch        *b_Ndata_NPS_cal_fly_goodAdcPulseTime;   //!
   TBranch        *b_NPS_cal_fly_goodAdcPulseTime;   //!
   TBranch        *b_Ndata_NPS_cal_fly_goodAdcTdcDiffTime;   //!
   TBranch        *b_NPS_cal_fly_goodAdcTdcDiffTime;   //!
   TBranch        *b_Ndata_NPS_cal_fly_numGoodAdcHits;   //!
   TBranch        *b_NPS_cal_fly_numGoodAdcHits;   //!
   TBranch        *b_NPS_cal_eprtrack;   //!
   TBranch        *b_NPS_cal_eprtracknorm;   //!
   TBranch        *b_NPS_cal_etot;   //!
   TBranch        *b_NPS_cal_etottracknorm;   //!
   TBranch        *b_NPS_cal_etrack;   //!
   TBranch        *b_NPS_cal_fly_earray;   //!
   TBranch        *b_NPS_cal_fly_nclust;   //!
   TBranch        *b_NPS_cal_fly_ntracks;   //!
   TBranch        *b_NPS_cal_fly_totNumAdcHits;   //!
   TBranch        *b_NPS_cal_fly_totNumGoodAdcHits;   //!
   TBranch        *b_NPS_cal_nclust;   //!
   TBranch        *b_NPS_cal_nhits;   //!
   TBranch        *b_Event_Branch_fEvtHdr_fEvtTime;   //!
   TBranch        *b_Event_Branch_fEvtHdr_fEvtNum;   //!
   TBranch        *b_Event_Branch_fEvtHdr_fEvtType;   //!
   TBranch        *b_Event_Branch_fEvtHdr_fEvtLen;   //!
   TBranch        *b_Event_Branch_fEvtHdr_fHelicity;   //!
   TBranch        *b_Event_Branch_fEvtHdr_fTrigBits;   //!
   TBranch        *b_Event_Branch_fEvtHdr_fRun;   //!

   TOffset(TTree *tree=0);
   virtual ~TOffset();
   virtual Int_t    Cut(Long64_t entry);
   virtual Int_t    GetEntry(Long64_t entry);
   virtual Long64_t LoadTree(Long64_t entry);
   virtual void     Init(TTree *tree);
   virtual void     Loop();
   virtual void     Prod(Int_t run, Int_t prevrun, TChain *chain, bool multirun = 0);
   virtual void     MultirunProd(Int_t firstrun, Int_t comparerun);
   virtual void     ManyOffsets(Int_t firstCompare = 0);
   virtual void     OffsetsvTime(Int_t column = 15);
   virtual void     AllOffsetsvTime();
   virtual void     wfOffsets();
   virtual void     TimeClustering(bool useOffsets = 0);
   virtual Bool_t   Notify();
   virtual void     Show(Long64_t entry = -1);
   virtual void     Diff();
   virtual void     Timewalk();
};

#endif

#ifdef TOffset_cxx
TOffset::TOffset(TTree *tree) : fChain(0) 
{
// if parameter tree is not specified (or zero), connect the file
// used to generate this class and read the Tree.
   if (tree == 0) {
      TFile *f = (TFile*)gROOT->GetListOfFiles()->FindObject("ROOTfiles/../nps_hallc_286.root");
      if (!f || !f->IsOpen()) {
         f = new TFile("ROOTfiles/../nps_hallc_286.root");
      }
      f->GetObject("T",tree);

   }
   Init(tree);
}

TOffset::~TOffset()
{
   if (!fChain) return;
   delete fChain->GetCurrentFile();
}

Int_t TOffset::GetEntry(Long64_t entry)
{
// Read contents of entry.
   if (!fChain) return 0;
   return fChain->GetEntry(entry);
}
Long64_t TOffset::LoadTree(Long64_t entry)
{
// Set the environment to read one entry
   if (!fChain) return -5;
   Long64_t centry = fChain->LoadTree(entry);
   if (centry < 0) return centry;
   if (fChain->GetTreeNumber() != fCurrent) {
      fCurrent = fChain->GetTreeNumber();
      Notify();
   }
   return centry;
}

void TOffset::Init(TTree *tree)
{
   // The Init() function is called when the selector needs to initialize
   // a new tree or chain. Typically here the branch addresses and branch
   // pointers of the tree will be set.
   // It is normally not necessary to make changes to the generated
   // code, but the routine can be extended by the user if needed.
   // Init() will be called many times when running on PROOF
   // (once per file to be processed).

   // Set branch addresses and branch pointers
   if (!tree) return;
   fChain = tree;
   fCurrent = -1;
   fChain->SetMakeClass(1);

   fChain->SetBranchAddress("Ndata.NPS.cal.fly.adcCounter", &Ndata_NPS_cal_fly_adcCounter, &b_Ndata_NPS_cal_fly_adcCounter);
   fChain->SetBranchAddress("NPS.cal.fly.adcCounter", NPS_cal_fly_adcCounter, &b_NPS_cal_fly_adcCounter);
   fChain->SetBranchAddress("Ndata.NPS.cal.fly.adcErrorFlag", &Ndata_NPS_cal_fly_adcErrorFlag, &b_Ndata_NPS_cal_fly_adcErrorFlag);
   fChain->SetBranchAddress("NPS.cal.fly.adcErrorFlag", NPS_cal_fly_adcErrorFlag, &b_NPS_cal_fly_adcErrorFlag);
   fChain->SetBranchAddress("Ndata.NPS.cal.fly.adcPed", &Ndata_NPS_cal_fly_adcPed, &b_Ndata_NPS_cal_fly_adcPed);
   fChain->SetBranchAddress("NPS.cal.fly.adcPed", NPS_cal_fly_adcPed, &b_NPS_cal_fly_adcPed);
   fChain->SetBranchAddress("Ndata.NPS.cal.fly.adcPedRaw", &Ndata_NPS_cal_fly_adcPedRaw, &b_Ndata_NPS_cal_fly_adcPedRaw);
   fChain->SetBranchAddress("NPS.cal.fly.adcPedRaw", NPS_cal_fly_adcPedRaw, &b_NPS_cal_fly_adcPedRaw);
   fChain->SetBranchAddress("Ndata.NPS.cal.fly.adcPulseAmp", &Ndata_NPS_cal_fly_adcPulseAmp, &b_Ndata_NPS_cal_fly_adcPulseAmp);
   fChain->SetBranchAddress("NPS.cal.fly.adcPulseAmp", NPS_cal_fly_adcPulseAmp, &b_NPS_cal_fly_adcPulseAmp);
   fChain->SetBranchAddress("Ndata.NPS.cal.fly.adcPulseAmpRaw", &Ndata_NPS_cal_fly_adcPulseAmpRaw, &b_Ndata_NPS_cal_fly_adcPulseAmpRaw);
   fChain->SetBranchAddress("NPS.cal.fly.adcPulseAmpRaw", NPS_cal_fly_adcPulseAmpRaw, &b_NPS_cal_fly_adcPulseAmpRaw);
   fChain->SetBranchAddress("Ndata.NPS.cal.fly.adcPulseInt", &Ndata_NPS_cal_fly_adcPulseInt, &b_Ndata_NPS_cal_fly_adcPulseInt);
   fChain->SetBranchAddress("NPS.cal.fly.adcPulseInt", NPS_cal_fly_adcPulseInt, &b_NPS_cal_fly_adcPulseInt);
   fChain->SetBranchAddress("Ndata.NPS.cal.fly.adcPulseIntRaw", &Ndata_NPS_cal_fly_adcPulseIntRaw, &b_Ndata_NPS_cal_fly_adcPulseIntRaw);
   fChain->SetBranchAddress("NPS.cal.fly.adcPulseIntRaw", NPS_cal_fly_adcPulseIntRaw, &b_NPS_cal_fly_adcPulseIntRaw);
   fChain->SetBranchAddress("Ndata.NPS.cal.fly.adcPulseTime", &Ndata_NPS_cal_fly_adcPulseTime, &b_Ndata_NPS_cal_fly_adcPulseTime);
   fChain->SetBranchAddress("NPS.cal.fly.adcPulseTime", NPS_cal_fly_adcPulseTime, &b_NPS_cal_fly_adcPulseTime);
   fChain->SetBranchAddress("Ndata.NPS.cal.fly.adcPulseTimeRaw", &Ndata_NPS_cal_fly_adcPulseTimeRaw, &b_Ndata_NPS_cal_fly_adcPulseTimeRaw);
   fChain->SetBranchAddress("NPS.cal.fly.adcPulseTimeRaw", NPS_cal_fly_adcPulseTimeRaw, &b_NPS_cal_fly_adcPulseTimeRaw);
   fChain->SetBranchAddress("Ndata.NPS.cal.fly.adcSampPed", &Ndata_NPS_cal_fly_adcSampPed, &b_Ndata_NPS_cal_fly_adcSampPed);
   fChain->SetBranchAddress("NPS.cal.fly.adcSampPed", NPS_cal_fly_adcSampPed, &b_NPS_cal_fly_adcSampPed);
   fChain->SetBranchAddress("Ndata.NPS.cal.fly.adcSampPedRaw", &Ndata_NPS_cal_fly_adcSampPedRaw, &b_Ndata_NPS_cal_fly_adcSampPedRaw);
   fChain->SetBranchAddress("NPS.cal.fly.adcSampPedRaw", NPS_cal_fly_adcSampPedRaw, &b_NPS_cal_fly_adcSampPedRaw);
   fChain->SetBranchAddress("Ndata.NPS.cal.fly.adcSampPulseAmp", &Ndata_NPS_cal_fly_adcSampPulseAmp, &b_Ndata_NPS_cal_fly_adcSampPulseAmp);
   fChain->SetBranchAddress("NPS.cal.fly.adcSampPulseAmp", NPS_cal_fly_adcSampPulseAmp, &b_NPS_cal_fly_adcSampPulseAmp);
   fChain->SetBranchAddress("Ndata.NPS.cal.fly.adcSampPulseAmpRaw", &Ndata_NPS_cal_fly_adcSampPulseAmpRaw, &b_Ndata_NPS_cal_fly_adcSampPulseAmpRaw);
   fChain->SetBranchAddress("NPS.cal.fly.adcSampPulseAmpRaw", NPS_cal_fly_adcSampPulseAmpRaw, &b_NPS_cal_fly_adcSampPulseAmpRaw);
   fChain->SetBranchAddress("Ndata.NPS.cal.fly.adcSampPulseInt", &Ndata_NPS_cal_fly_adcSampPulseInt, &b_Ndata_NPS_cal_fly_adcSampPulseInt);
   fChain->SetBranchAddress("NPS.cal.fly.adcSampPulseInt", NPS_cal_fly_adcSampPulseInt, &b_NPS_cal_fly_adcSampPulseInt);
   fChain->SetBranchAddress("Ndata.NPS.cal.fly.adcSampPulseIntRaw", &Ndata_NPS_cal_fly_adcSampPulseIntRaw, &b_Ndata_NPS_cal_fly_adcSampPulseIntRaw);
   fChain->SetBranchAddress("NPS.cal.fly.adcSampPulseIntRaw", NPS_cal_fly_adcSampPulseIntRaw, &b_NPS_cal_fly_adcSampPulseIntRaw);
   fChain->SetBranchAddress("Ndata.NPS.cal.fly.adcSampPulseTime", &Ndata_NPS_cal_fly_adcSampPulseTime, &b_Ndata_NPS_cal_fly_adcSampPulseTime);
   fChain->SetBranchAddress("NPS.cal.fly.adcSampPulseTime", NPS_cal_fly_adcSampPulseTime, &b_NPS_cal_fly_adcSampPulseTime);
   fChain->SetBranchAddress("Ndata.NPS.cal.fly.adcSampPulseTimeRaw", &Ndata_NPS_cal_fly_adcSampPulseTimeRaw, &b_Ndata_NPS_cal_fly_adcSampPulseTimeRaw);
   fChain->SetBranchAddress("NPS.cal.fly.adcSampPulseTimeRaw", NPS_cal_fly_adcSampPulseTimeRaw, &b_NPS_cal_fly_adcSampPulseTimeRaw);
   fChain->SetBranchAddress("Ndata.NPS.cal.fly.adcSampWaveform", &Ndata_NPS_cal_fly_adcSampWaveform, &b_Ndata_NPS_cal_fly_adcSampWaveform);
   fChain->SetBranchAddress("NPS.cal.fly.adcSampWaveform", NPS_cal_fly_adcSampWaveform, &b_NPS_cal_fly_adcSampWaveform);
   fChain->SetBranchAddress("Ndata.NPS.cal.fly.block_clusterID", &Ndata_NPS_cal_fly_block_clusterID, &b_Ndata_NPS_cal_fly_block_clusterID);
   fChain->SetBranchAddress("NPS.cal.fly.block_clusterID", NPS_cal_fly_block_clusterID, &b_NPS_cal_fly_block_clusterID);
   fChain->SetBranchAddress("Ndata.NPS.cal.fly.e", &Ndata_NPS_cal_fly_e, &b_Ndata_NPS_cal_fly_e);
   fChain->SetBranchAddress("NPS.cal.fly.e", NPS_cal_fly_e, &b_NPS_cal_fly_e);
   fChain->SetBranchAddress("Ndata.NPS.cal.fly.goodAdcMult", &Ndata_NPS_cal_fly_goodAdcMult, &b_Ndata_NPS_cal_fly_goodAdcMult);
   fChain->SetBranchAddress("NPS.cal.fly.goodAdcMult", NPS_cal_fly_goodAdcMult, &b_NPS_cal_fly_goodAdcMult);
   fChain->SetBranchAddress("Ndata.NPS.cal.fly.goodAdcPed", &Ndata_NPS_cal_fly_goodAdcPed, &b_Ndata_NPS_cal_fly_goodAdcPed);
   fChain->SetBranchAddress("NPS.cal.fly.goodAdcPed", NPS_cal_fly_goodAdcPed, &b_NPS_cal_fly_goodAdcPed);
   fChain->SetBranchAddress("Ndata.NPS.cal.fly.goodAdcPulseAmp", &Ndata_NPS_cal_fly_goodAdcPulseAmp, &b_Ndata_NPS_cal_fly_goodAdcPulseAmp);
   fChain->SetBranchAddress("NPS.cal.fly.goodAdcPulseAmp", NPS_cal_fly_goodAdcPulseAmp, &b_NPS_cal_fly_goodAdcPulseAmp);
   fChain->SetBranchAddress("Ndata.NPS.cal.fly.goodAdcPulseInt", &Ndata_NPS_cal_fly_goodAdcPulseInt, &b_Ndata_NPS_cal_fly_goodAdcPulseInt);
   fChain->SetBranchAddress("NPS.cal.fly.goodAdcPulseInt", NPS_cal_fly_goodAdcPulseInt, &b_NPS_cal_fly_goodAdcPulseInt);
   fChain->SetBranchAddress("Ndata.NPS.cal.fly.goodAdcPulseIntRaw", &Ndata_NPS_cal_fly_goodAdcPulseIntRaw, &b_Ndata_NPS_cal_fly_goodAdcPulseIntRaw);
   fChain->SetBranchAddress("NPS.cal.fly.goodAdcPulseIntRaw", NPS_cal_fly_goodAdcPulseIntRaw, &b_NPS_cal_fly_goodAdcPulseIntRaw);
   fChain->SetBranchAddress("Ndata.NPS.cal.fly.goodAdcPulseTime", &Ndata_NPS_cal_fly_goodAdcPulseTime, &b_Ndata_NPS_cal_fly_goodAdcPulseTime);
   fChain->SetBranchAddress("NPS.cal.fly.goodAdcPulseTime", NPS_cal_fly_goodAdcPulseTime, &b_NPS_cal_fly_goodAdcPulseTime);
   fChain->SetBranchAddress("Ndata.NPS.cal.fly.goodAdcTdcDiffTime", &Ndata_NPS_cal_fly_goodAdcTdcDiffTime, &b_Ndata_NPS_cal_fly_goodAdcTdcDiffTime);
   fChain->SetBranchAddress("NPS.cal.fly.goodAdcTdcDiffTime", NPS_cal_fly_goodAdcTdcDiffTime, &b_NPS_cal_fly_goodAdcTdcDiffTime);
   fChain->SetBranchAddress("Ndata.NPS.cal.fly.numGoodAdcHits", &Ndata_NPS_cal_fly_numGoodAdcHits, &b_Ndata_NPS_cal_fly_numGoodAdcHits);
   fChain->SetBranchAddress("NPS.cal.fly.numGoodAdcHits", NPS_cal_fly_numGoodAdcHits, &b_NPS_cal_fly_numGoodAdcHits);
   fChain->SetBranchAddress("NPS.cal.eprtrack", &NPS_cal_eprtrack, &b_NPS_cal_eprtrack);
   fChain->SetBranchAddress("NPS.cal.eprtracknorm", &NPS_cal_eprtracknorm, &b_NPS_cal_eprtracknorm);
   fChain->SetBranchAddress("NPS.cal.etot", &NPS_cal_etot, &b_NPS_cal_etot);
   fChain->SetBranchAddress("NPS.cal.etottracknorm", &NPS_cal_etottracknorm, &b_NPS_cal_etottracknorm);
   fChain->SetBranchAddress("NPS.cal.etrack", &NPS_cal_etrack, &b_NPS_cal_etrack);
   fChain->SetBranchAddress("NPS.cal.fly.earray", &NPS_cal_fly_earray, &b_NPS_cal_fly_earray);
   fChain->SetBranchAddress("NPS.cal.fly.nclust", &NPS_cal_fly_nclust, &b_NPS_cal_fly_nclust);
   fChain->SetBranchAddress("NPS.cal.fly.ntracks", &NPS_cal_fly_ntracks, &b_NPS_cal_fly_ntracks);
   fChain->SetBranchAddress("NPS.cal.fly.totNumAdcHits", &NPS_cal_fly_totNumAdcHits, &b_NPS_cal_fly_totNumAdcHits);
   fChain->SetBranchAddress("NPS.cal.fly.totNumGoodAdcHits", &NPS_cal_fly_totNumGoodAdcHits, &b_NPS_cal_fly_totNumGoodAdcHits);
   fChain->SetBranchAddress("NPS.cal.nclust", &NPS_cal_nclust, &b_NPS_cal_nclust);
   fChain->SetBranchAddress("NPS.cal.nhits", &NPS_cal_nhits, &b_NPS_cal_nhits);
   fChain->SetBranchAddress("fEvtHdr.fEvtTime", &fEvtHdr_fEvtTime, &b_Event_Branch_fEvtHdr_fEvtTime);
   fChain->SetBranchAddress("fEvtHdr.fEvtNum", &fEvtHdr_fEvtNum, &b_Event_Branch_fEvtHdr_fEvtNum);
   fChain->SetBranchAddress("fEvtHdr.fEvtType", &fEvtHdr_fEvtType, &b_Event_Branch_fEvtHdr_fEvtType);
   fChain->SetBranchAddress("fEvtHdr.fEvtLen", &fEvtHdr_fEvtLen, &b_Event_Branch_fEvtHdr_fEvtLen);
   fChain->SetBranchAddress("fEvtHdr.fHelicity", &fEvtHdr_fHelicity, &b_Event_Branch_fEvtHdr_fHelicity);
   fChain->SetBranchAddress("fEvtHdr.fTrigBits", &fEvtHdr_fTrigBits, &b_Event_Branch_fEvtHdr_fTrigBits);
   fChain->SetBranchAddress("fEvtHdr.fRun", &fEvtHdr_fRun, &b_Event_Branch_fEvtHdr_fRun);
   Notify();
}

Bool_t TOffset::Notify()
{
   // The Notify() function is called when a new file is opened. This
   // can be either for a new TTree in a TChain or when when a new TTree
   // is started when using PROOF. It is normally not necessary to make changes
   // to the generated code, but the routine can be extended by the
   // user if needed. The return value is currently not used.

   return kTRUE;
}

void TOffset::Show(Long64_t entry)
{
// Print contents of entry.
// If entry is not specified, print current entry
   if (!fChain) return;
   fChain->Show(entry);
}
Int_t TOffset::Cut(Long64_t entry)
{
// This function may be called from Loop.
// returns  1 if entry is accepted.
// returns -1 otherwise.
   return 1;
}
#endif // #ifdef TOffset_cxx
