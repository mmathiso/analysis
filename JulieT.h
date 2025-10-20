//////////////////////////////////////////////////////////
// This class has been automatically generated on
// Mon Jul 24 16:21:49 2023 by ROOT version 6.22/06
// from TTree T/Hall A Analyzer Output DST
// found on file: /data1/cdaq/eel108/output/ROOTfiles/nps_hallc_161.root

//////////////////////////////////////////////////////////

#ifndef JulieT_h
#define JulieT_h

#include <TROOT.h>
#include <TChain.h>
#include <TFile.h>

// Header file for the classes stored in the TTree if any.

class JulieT {

  static const Int_t maxnumberofpmt=1082;
  static const Int_t numberofsample=110;
  static const Int_t nsperbin=4;
  static const Bool_t mv=1; // 0 if the wf is saved in counts, 1 if the wf is saved in mv


public :
   TChain          *fChain;   //!pointer to the analyzed TTree or TChain
   Int_t           fCurrent; //!current Tree number in a TChain

   TString runnumber;
   Int_t col[maxnumberofpmt-2];
   Int_t row[maxnumberofpmt-2];
   Double_t wf[maxnumberofpmt][numberofsample];
   Double_t wf_max[maxnumberofpmt];
   Double_t wf_rise[maxnumberofpmt];
   Double_t wf_fall[maxnumberofpmt];
   Double_t wf_FWHM[maxnumberofpmt]; 
   Double_t wf_trig[maxnumberofpmt]; 
   // 0 if the max of wf is below threhsold and 1 if it is above
   Double_t wf_read[maxnumberofpmt];
   Double_t wf_ped[maxnumberofpmt];
   Double_t wf_time[maxnumberofpmt];
   
   // Fixed size dimensions of array or collections stored in the TTree if any.
   // Declaration of leaf types
   // Declaration of leaf types
   Int_t           Ndata_NPS_cal_fly_adcCounter;
   Double_t        NPS_cal_fly_adcCounter[1087];   //[Ndata.NPS.cal.fly.adcCounter]
   Int_t           Ndata_NPS_cal_fly_adcErrorFlag;
   Double_t        NPS_cal_fly_adcErrorFlag[1087];   //[Ndata.NPS.cal.fly.adcErrorFlag]
   Int_t           Ndata_NPS_cal_fly_adcPed;
   Double_t        NPS_cal_fly_adcPed[1087];   //[Ndata.NPS.cal.fly.adcPed]
   Int_t           Ndata_NPS_cal_fly_adcPedRaw;
   Double_t        NPS_cal_fly_adcPedRaw[1087];   //[Ndata.NPS.cal.fly.adcPedRaw]
   Int_t           Ndata_NPS_cal_fly_adcPulseAmp;
   Double_t        NPS_cal_fly_adcPulseAmp[1087];   //[Ndata.NPS.cal.fly.adcPulseAmp]
   Int_t           Ndata_NPS_cal_fly_adcPulseAmpRaw;
   Double_t        NPS_cal_fly_adcPulseAmpRaw[1087];   //[Ndata.NPS.cal.fly.adcPulseAmpRaw]
   Int_t           Ndata_NPS_cal_fly_adcPulseInt;
   Double_t        NPS_cal_fly_adcPulseInt[1087];   //[Ndata.NPS.cal.fly.adcPulseInt]
   Int_t           Ndata_NPS_cal_fly_adcPulseIntRaw;
   Double_t        NPS_cal_fly_adcPulseIntRaw[1087];   //[Ndata.NPS.cal.fly.adcPulseIntRaw]
   Int_t           Ndata_NPS_cal_fly_adcPulseTime;
   Double_t        NPS_cal_fly_adcPulseTime[204];   //[Ndata.NPS.cal.fly.adcPulseTime]
   Int_t           Ndata_NPS_cal_fly_adcPulseTimeRaw;
   Double_t        NPS_cal_fly_adcPulseTimeRaw[1087];   //[Ndata.NPS.cal.fly.adcPulseTimeRaw]
   Int_t           Ndata_NPS_cal_fly_adcSampPed;
   Double_t        NPS_cal_fly_adcSampPed[1087];   //[Ndata.NPS.cal.fly.adcSampPed]
   Int_t           Ndata_NPS_cal_fly_adcSampPedRaw;
   Double_t        NPS_cal_fly_adcSampPedRaw[1087];   //[Ndata.NPS.cal.fly.adcSampPedRaw]
   Int_t           Ndata_NPS_cal_fly_adcSampPulseAmp;
   Double_t        NPS_cal_fly_adcSampPulseAmp[1087];   //[Ndata.NPS.cal.fly.adcSampPulseAmp]
   Int_t           Ndata_NPS_cal_fly_adcSampPulseAmpRaw;
   Double_t        NPS_cal_fly_adcSampPulseAmpRaw[1087];   //[Ndata.NPS.cal.fly.adcSampPulseAmpRaw]
   Int_t           Ndata_NPS_cal_fly_adcSampPulseInt;
   Double_t        NPS_cal_fly_adcSampPulseInt[1087];   //[Ndata.NPS.cal.fly.adcSampPulseInt]
   Int_t           Ndata_NPS_cal_fly_adcSampPulseIntRaw;
   Double_t        NPS_cal_fly_adcSampPulseIntRaw[1087];   //[Ndata.NPS.cal.fly.adcSampPulseIntRaw]
   Int_t           Ndata_NPS_cal_fly_adcSampPulseTime;
   Double_t        NPS_cal_fly_adcSampPulseTime[2000];   //[Ndata.NPS.cal.fly.adcSampPulseTime]
   Int_t           Ndata_NPS_cal_fly_adcSampPulseTimeRaw;
   Double_t        NPS_cal_fly_adcSampPulseTimeRaw[1087];   //[Ndata.NPS.cal.fly.adcSampPulseTimeRaw]
   Int_t           Ndata_NPS_cal_fly_adcSampWaveform;
   Double_t        NPS_cal_fly_adcSampWaveform[536137];   //[Ndata.NPS.cal.fly.adcSampWaveform]
   Int_t           Ndata_NPS_cal_fly_block_clusterID;
   Double_t        NPS_cal_fly_block_clusterID[1080];   //[Ndata.NPS.cal.fly.block_clusterID]
   Int_t           Ndata_NPS_cal_fly_e;
   Double_t        NPS_cal_fly_e[1080];   //[Ndata.NPS.cal.fly.e]
   Int_t           Ndata_NPS_cal_fly_goodAdcMult;
   Double_t        NPS_cal_fly_goodAdcMult[1080];   //[Ndata.NPS.cal.fly.goodAdcMult]
   Int_t           Ndata_NPS_cal_fly_goodAdcPed;
   Double_t        NPS_cal_fly_goodAdcPed[1080];   //[Ndata.NPS.cal.fly.goodAdcPed]
   Int_t           Ndata_NPS_cal_fly_goodAdcPulseAmp;
   Double_t        NPS_cal_fly_goodAdcPulseAmp[1080];   //[Ndata.NPS.cal.fly.goodAdcPulseAmp]
   Int_t           Ndata_NPS_cal_fly_goodAdcPulseInt;
   Double_t        NPS_cal_fly_goodAdcPulseInt[1080];   //[Ndata.NPS.cal.fly.goodAdcPulseInt]
   Int_t           Ndata_NPS_cal_fly_goodAdcPulseIntRaw;
   Double_t        NPS_cal_fly_goodAdcPulseIntRaw[1080];   //[Ndata.NPS.cal.fly.goodAdcPulseIntRaw]
   Int_t           Ndata_NPS_cal_fly_goodAdcPulseTime;
   Double_t        NPS_cal_fly_goodAdcPulseTime[1080];   //[Ndata.NPS.cal.fly.goodAdcPulseTime]
   Int_t           Ndata_NPS_cal_fly_goodAdcTdcDiffTime;
   Double_t        NPS_cal_fly_goodAdcTdcDiffTime[1080];   //[Ndata.NPS.cal.fly.goodAdcTdcDiffTime]
   Int_t           Ndata_NPS_cal_fly_numGoodAdcHits;
   Double_t        NPS_cal_fly_numGoodAdcHits[1080];   //[Ndata.NPS.cal.fly.numGoodAdcHits]
   //////
   Int_t           Ndata_NPS_cal_vldColumn;
   Double_t        NPS_cal_vldColumn[1];   //[Ndata.NPS.cal.vldColumn]
   Int_t           Ndata_NPS_cal_vldHiChannelMask;
   Double_t        NPS_cal_vldHiChannelMask[1];   //[Ndata.NPS.cal.vldHiChannelMask]
   Int_t           Ndata_NPS_cal_vldLoChannelMask;
   Double_t        NPS_cal_vldLoChannelMask[1];   //[Ndata.NPS.cal.vldLoChannelMask]
   Int_t           Ndata_NPS_cal_vldPMT;
   Double_t        NPS_cal_vldPMT[1];   //[Ndata.NPS.cal.vldPMT]
   Int_t           Ndata_NPS_cal_vldRow;
   Double_t        NPS_cal_vldRow[1];   //[Ndata.NPS.cal.vldRow]
   ////////////////////
   Int_t           Ndata_NPS_cal_vtpClusE;
   Double_t        NPS_cal_vtpClusE[1101];   //[Ndata.NPS.cal.vtpClusE]
   Int_t           Ndata_NPS_cal_vtpClusSize;
   Double_t        NPS_cal_vtpClusSize[1101];   //[Ndata.NPS.cal.vtpClusSize]
   Int_t           Ndata_NPS_cal_vtpClusTime;
   Double_t        NPS_cal_vtpClusTime[1101];   //[Ndata.NPS.cal.vtpClusTime]
   Int_t           Ndata_NPS_cal_vtpClusX;
   Double_t        NPS_cal_vtpClusX[1101];   //[Ndata.NPS.cal.vtpClusX]
   Int_t           Ndata_NPS_cal_vtpClusY;
   Double_t        NPS_cal_vtpClusY[1101];   //[Ndata.NPS.cal.vtpClusY]
   Int_t           Ndata_NPS_cal_vtpTrigTime;
   Double_t        NPS_cal_vtpTrigTime[24];   //[Ndata.NPS.cal.vtpTrigTime]
   Int_t           Ndata_NPS_cal_vtpTrigType0;
   Double_t        NPS_cal_vtpTrigType0[24];   //[Ndata.NPS.cal.vtpTrigType0]
   Int_t           Ndata_NPS_cal_vtpTrigType1;
   Double_t        NPS_cal_vtpTrigType1[24];   //[Ndata.NPS.cal.vtpTrigType1]
   Int_t           Ndata_NPS_cal_vtpTrigType2;
   Double_t        NPS_cal_vtpTrigType2[24];   //[Ndata.NPS.cal.vtpTrigType2]
   ////////////////////////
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
   Double_t        NPS_cal_vtpErrorFlag;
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
   TBranch        *b_Ndata_NPS_cal_vldColumn;   //!
   TBranch        *b_NPS_cal_vldColumn;   //!
   TBranch        *b_Ndata_NPS_cal_vldHiChannelMask;   //!
   TBranch        *b_NPS_cal_vldHiChannelMask;   //!
   TBranch        *b_Ndata_NPS_cal_vldLoChannelMask;   //!
   TBranch        *b_NPS_cal_vldLoChannelMask;   //!
   TBranch        *b_Ndata_NPS_cal_vldPMT;   //!
   TBranch        *b_NPS_cal_vldPMT;   //!
   TBranch        *b_Ndata_NPS_cal_vldRow;   //!
   TBranch        *b_NPS_cal_vldRow;   //!
   TBranch        *b_Ndata_NPS_cal_vtpClusE;   //!
   TBranch        *b_NPS_cal_vtpClusE;   //!
   TBranch        *b_Ndata_NPS_cal_vtpClusSize;   //!
   TBranch        *b_NPS_cal_vtpClusSize;   //!
   TBranch        *b_Ndata_NPS_cal_vtpClusTime;   //!
   TBranch        *b_NPS_cal_vtpClusTime;   //!
   TBranch        *b_Ndata_NPS_cal_vtpClusX;   //!
   TBranch        *b_NPS_cal_vtpClusX;   //!
   TBranch        *b_Ndata_NPS_cal_vtpClusY;   //!
   TBranch        *b_NPS_cal_vtpClusY;   //!
   TBranch        *b_Ndata_NPS_cal_vtpTrigTime;   //!
   TBranch        *b_NPS_cal_vtpTrigTime;   //!
   TBranch        *b_Ndata_NPS_cal_vtpTrigType0;   //!
   TBranch        *b_NPS_cal_vtpTrigType0;   //!
   TBranch        *b_Ndata_NPS_cal_vtpTrigType1;   //!
   TBranch        *b_NPS_cal_vtpTrigType1;   //!
   TBranch        *b_Ndata_NPS_cal_vtpTrigType2;   //!
   TBranch        *b_NPS_cal_vtpTrigType2;   //!
   //   TBranch        *b_NPS_cal_eprtrack;   //!
   //   TBranch        *b_NPS_cal_eprtracknorm;   //!
   TBranch        *b_NPS_cal_etot;   //!
   //   TBranch        *b_NPS_cal_etottracknorm;   //!
   //   TBranch        *b_NPS_cal_etrack;   //!
   TBranch        *b_NPS_cal_fly_earray;   //!
   TBranch        *b_NPS_cal_fly_nclust;   //!
   TBranch        *b_NPS_cal_fly_ntracks;   //!
   TBranch        *b_NPS_cal_fly_totNumAdcHits;   //!
   TBranch        *b_NPS_cal_fly_totNumGoodAdcHits;   //!
   TBranch        *b_NPS_cal_nclust;   //!
   TBranch        *b_NPS_cal_nhits;   //!
   TBranch        *b_NPS_cal_vtpErrorFlag;   //!
   TBranch        *b_Event_Branch_fEvtHdr_fEvtTime;   //!
   TBranch        *b_Event_Branch_fEvtHdr_fEvtNum;   //!
   TBranch        *b_Event_Branch_fEvtHdr_fEvtType;   //!
   TBranch        *b_Event_Branch_fEvtHdr_fEvtLen;   //!
   TBranch        *b_Event_Branch_fEvtHdr_fHelicity;   //!
   TBranch        *b_Event_Branch_fEvtHdr_fTrigBits;   //!
   TBranch        *b_Event_Branch_fEvtHdr_fRun;   //!
 

   JulieT(TString thisrunnumber, TTree *tree=0);
   virtual ~JulieT();
   virtual Int_t    Cut(Long64_t entry);
   virtual Int_t    GetEntry(Long64_t entry);
   virtual Long64_t LoadTree(Long64_t entry);
   virtual void     Init(TTree *tree);
   //   virtual void     Init(TChain *fChain);
   virtual void     PulsesPMT(Int_t thispmt, Int_t whattodisplay, Int_t firstevent, Double_t max, Double_t threshold, Double_t mintime, Double_t maxtime);
   //   virtual void     PulsesFACE(Int_t event);
   virtual void     PulseShapes();
   //  virtual void SelectedPulses();
   virtual Bool_t   Notify();
   virtual void     Show(Long64_t entry = -1);
   virtual void     CounterWF();
   virtual void     Counter();
   virtual void     WFanalysis(Long64_t jentry,Double_t threshold);
   //   virtual void     LED();
   virtual void     noise();
   virtual void     PileUp();
   
};

#endif

#ifdef JulieT_cxx
JulieT::JulieT(TString thisrunnumber,  TTree *tree) : fChain(0) 
{

  Long64_t nentries = 0;

  TString filenamebase;
  fChain= new TChain("T"); 

  runnumber=thisrunnumber;

  filenamebase=Form("/cache/hallc/c-nps/analysis/pass2/replays/updated/nps_hms_coin_%s_*_1_-1.root",runnumber.Data()); 
  cout<<" trying to open file = \n";
  cout<<filenamebase<<"\n";
  fChain->Add(filenamebase);

  /*filenamebase=Form("/net/cdaq/cdaql2data/cdaq/hallc-online-nps2023/ROOTfiles/nps_%s_1_-1.root",runnumber.Data()); 
    fChain->Add(filenamebase);*/
  
  cout<<filenamebase<<" nentries="<<fChain->GetEntries()<<endl;
  
  nentries = fChain->GetEntries();
  
  Init(fChain);
}

JulieT::~JulieT()
{
   if (!fChain) return;
   delete fChain->GetCurrentFile();
}

Int_t JulieT::GetEntry(Long64_t entry)
{
// Read contents of entry.
   if (!fChain) return 0;
   return fChain->GetEntry(entry);
}
Long64_t JulieT::LoadTree(Long64_t entry)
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

void JulieT::Init(TTree *tree)
       //void T::Init(TChain *fChain)
{
   // The Init() function is called when the selector needs to initialize
   // a new tree or chain. Typically here the branch addresses and branch
   // pointers of the tree will be set.
   // It is normally not necessary to make changes to the generated
   // code, but the routine can be extended by the user if needed.
   // Init() will be called many times when running on PROOF
   // (once per file to be processed).

   // Set branch addresses and branch pointers
  //   if (!tree) return;
  //fChain = tree;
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
   fChain->SetBranchAddress("Ndata.NPS.cal.vldColumn", &Ndata_NPS_cal_vldColumn, &b_Ndata_NPS_cal_vldColumn);
   fChain->SetBranchAddress("NPS.cal.vldColumn", NPS_cal_vldColumn, &b_NPS_cal_vldColumn);
   fChain->SetBranchAddress("Ndata.NPS.cal.vldHiChannelMask", &Ndata_NPS_cal_vldHiChannelMask, &b_Ndata_NPS_cal_vldHiChannelMask);
   fChain->SetBranchAddress("NPS.cal.vldHiChannelMask", NPS_cal_vldHiChannelMask, &b_NPS_cal_vldHiChannelMask);
   fChain->SetBranchAddress("Ndata.NPS.cal.vldLoChannelMask", &Ndata_NPS_cal_vldLoChannelMask, &b_Ndata_NPS_cal_vldLoChannelMask);
   fChain->SetBranchAddress("NPS.cal.vldLoChannelMask", NPS_cal_vldLoChannelMask, &b_NPS_cal_vldLoChannelMask);
   fChain->SetBranchAddress("Ndata.NPS.cal.vldPMT", &Ndata_NPS_cal_vldPMT, &b_Ndata_NPS_cal_vldPMT);
   fChain->SetBranchAddress("NPS.cal.vldPMT", NPS_cal_vldPMT, &b_NPS_cal_vldPMT);
   fChain->SetBranchAddress("Ndata.NPS.cal.vldRow", &Ndata_NPS_cal_vldRow, &b_Ndata_NPS_cal_vldRow);
   fChain->SetBranchAddress("NPS.cal.vldRow", NPS_cal_vldRow, &b_NPS_cal_vldRow);
   fChain->SetBranchAddress("Ndata.NPS.cal.vtpClusE", &Ndata_NPS_cal_vtpClusE, &b_Ndata_NPS_cal_vtpClusE);
   fChain->SetBranchAddress("NPS.cal.vtpClusE", NPS_cal_vtpClusE, &b_NPS_cal_vtpClusE);
   fChain->SetBranchAddress("Ndata.NPS.cal.vtpClusSize", &Ndata_NPS_cal_vtpClusSize, &b_Ndata_NPS_cal_vtpClusSize);
   fChain->SetBranchAddress("NPS.cal.vtpClusSize", NPS_cal_vtpClusSize, &b_NPS_cal_vtpClusSize);
   fChain->SetBranchAddress("Ndata.NPS.cal.vtpClusTime", &Ndata_NPS_cal_vtpClusTime, &b_Ndata_NPS_cal_vtpClusTime);
   fChain->SetBranchAddress("NPS.cal.vtpClusTime", NPS_cal_vtpClusTime, &b_NPS_cal_vtpClusTime);
   fChain->SetBranchAddress("Ndata.NPS.cal.vtpClusX", &Ndata_NPS_cal_vtpClusX, &b_Ndata_NPS_cal_vtpClusX);
   fChain->SetBranchAddress("NPS.cal.vtpClusX", NPS_cal_vtpClusX, &b_NPS_cal_vtpClusX);
   fChain->SetBranchAddress("Ndata.NPS.cal.vtpClusY", &Ndata_NPS_cal_vtpClusY, &b_Ndata_NPS_cal_vtpClusY);
   fChain->SetBranchAddress("NPS.cal.vtpClusY", NPS_cal_vtpClusY, &b_NPS_cal_vtpClusY);
   fChain->SetBranchAddress("Ndata.NPS.cal.vtpTrigTime", &Ndata_NPS_cal_vtpTrigTime, &b_Ndata_NPS_cal_vtpTrigTime);
   fChain->SetBranchAddress("NPS.cal.vtpTrigTime", NPS_cal_vtpTrigTime, &b_NPS_cal_vtpTrigTime);
   fChain->SetBranchAddress("Ndata.NPS.cal.vtpTrigType0", &Ndata_NPS_cal_vtpTrigType0, &b_Ndata_NPS_cal_vtpTrigType0);
   fChain->SetBranchAddress("NPS.cal.vtpTrigType0", NPS_cal_vtpTrigType0, &b_NPS_cal_vtpTrigType0);
   fChain->SetBranchAddress("Ndata.NPS.cal.vtpTrigType1", &Ndata_NPS_cal_vtpTrigType1, &b_Ndata_NPS_cal_vtpTrigType1);
   fChain->SetBranchAddress("NPS.cal.vtpTrigType1", NPS_cal_vtpTrigType1, &b_NPS_cal_vtpTrigType1);
   fChain->SetBranchAddress("Ndata.NPS.cal.vtpTrigType2", &Ndata_NPS_cal_vtpTrigType2, &b_Ndata_NPS_cal_vtpTrigType2);
   fChain->SetBranchAddress("NPS.cal.vtpTrigType2", NPS_cal_vtpTrigType2, &b_NPS_cal_vtpTrigType2);
   /* fChain->SetBranchAddress("NPS.cal.eprtrack", &NPS_cal_eprtrack, &b_NPS_cal_eprtrack); */
   /* fChain->SetBranchAddress("NPS.cal.eprtracknorm", &NPS_cal_eprtracknorm, &b_NPS_cal_eprtracknorm); */
   /* fChain->SetBranchAddress("NPS.cal.etot", &NPS_cal_etot, &b_NPS_cal_etot); */
   /* fChain->SetBranchAddress("NPS.cal.etottracknorm", &NPS_cal_etottracknorm, &b_NPS_cal_etottracknorm); */
   /* fChain->SetBranchAddress("NPS.cal.etrack", &NPS_cal_etrack, &b_NPS_cal_etrack);*/
   fChain->SetBranchAddress("NPS.cal.fly.earray", &NPS_cal_fly_earray, &b_NPS_cal_fly_earray);
   fChain->SetBranchAddress("NPS.cal.fly.nclust", &NPS_cal_fly_nclust, &b_NPS_cal_fly_nclust);
   fChain->SetBranchAddress("NPS.cal.fly.ntracks", &NPS_cal_fly_ntracks, &b_NPS_cal_fly_ntracks);
   fChain->SetBranchAddress("NPS.cal.fly.totNumAdcHits", &NPS_cal_fly_totNumAdcHits, &b_NPS_cal_fly_totNumAdcHits);
   fChain->SetBranchAddress("NPS.cal.fly.totNumGoodAdcHits", &NPS_cal_fly_totNumGoodAdcHits, &b_NPS_cal_fly_totNumGoodAdcHits);
   fChain->SetBranchAddress("NPS.cal.nclust", &NPS_cal_nclust, &b_NPS_cal_nclust);
   fChain->SetBranchAddress("NPS.cal.nhits", &NPS_cal_nhits, &b_NPS_cal_nhits);
   fChain->SetBranchAddress("NPS.cal.vtpErrorFlag", &NPS_cal_vtpErrorFlag, &b_NPS_cal_vtpErrorFlag);
   fChain->SetBranchAddress("fEvtHdr.fEvtTime", &fEvtHdr_fEvtTime, &b_Event_Branch_fEvtHdr_fEvtTime);
   fChain->SetBranchAddress("fEvtHdr.fEvtNum", &fEvtHdr_fEvtNum, &b_Event_Branch_fEvtHdr_fEvtNum);
   fChain->SetBranchAddress("fEvtHdr.fEvtType", &fEvtHdr_fEvtType, &b_Event_Branch_fEvtHdr_fEvtType);
   fChain->SetBranchAddress("fEvtHdr.fEvtLen", &fEvtHdr_fEvtLen, &b_Event_Branch_fEvtHdr_fEvtLen);
   fChain->SetBranchAddress("fEvtHdr.fHelicity", &fEvtHdr_fHelicity, &b_Event_Branch_fEvtHdr_fHelicity);
   fChain->SetBranchAddress("fEvtHdr.fTrigBits", &fEvtHdr_fTrigBits, &b_Event_Branch_fEvtHdr_fTrigBits);
   fChain->SetBranchAddress("fEvtHdr.fRun", &fEvtHdr_fRun, &b_Event_Branch_fEvtHdr_fRun);
   /* fChain->SetBranchAddress("T.hms.hTRIG1_tdcMultiplicity", &T_hms_hTRIG1_tdcMultiplicity, &b_T_hms_hTRIG1_tdcMultiplicity); */
   /* fChain->SetBranchAddress("T.hms.hTRIG1_tdcTime", &T_hms_hTRIG1_tdcTime, &b_T_hms_hTRIG1_tdcTime); */
   /* fChain->SetBranchAddress("T.hms.hTRIG1_tdcTimeRaw", &T_hms_hTRIG1_tdcTimeRaw, &b_T_hms_hTRIG1_tdcTimeRaw); */
   /* fChain->SetBranchAddress("T.hms.hTRIG2_tdcMultiplicity", &T_hms_hTRIG2_tdcMultiplicity, &b_T_hms_hTRIG2_tdcMultiplicity); */
   /* fChain->SetBranchAddress("T.hms.hTRIG2_tdcTime", &T_hms_hTRIG2_tdcTime, &b_T_hms_hTRIG2_tdcTime); */
   /* fChain->SetBranchAddress("T.hms.hTRIG2_tdcTimeRaw", &T_hms_hTRIG2_tdcTimeRaw, &b_T_hms_hTRIG2_tdcTimeRaw); */
   /* fChain->SetBranchAddress("T.hms.hTRIG3_tdcMultiplicity", &T_hms_hTRIG3_tdcMultiplicity, &b_T_hms_hTRIG3_tdcMultiplicity); */
   /* fChain->SetBranchAddress("T.hms.hTRIG3_tdcTime", &T_hms_hTRIG3_tdcTime, &b_T_hms_hTRIG3_tdcTime); */
   /* fChain->SetBranchAddress("T.hms.hTRIG3_tdcTimeRaw", &T_hms_hTRIG3_tdcTimeRaw, &b_T_hms_hTRIG3_tdcTimeRaw); */
   /* fChain->SetBranchAddress("T.hms.hTRIG4_tdcMultiplicity", &T_hms_hTRIG4_tdcMultiplicity, &b_T_hms_hTRIG4_tdcMultiplicity); */
   /* fChain->SetBranchAddress("T.hms.hTRIG4_tdcTime", &T_hms_hTRIG4_tdcTime, &b_T_hms_hTRIG4_tdcTime); */
   /* fChain->SetBranchAddress("T.hms.hTRIG4_tdcTimeRaw", &T_hms_hTRIG4_tdcTimeRaw, &b_T_hms_hTRIG4_tdcTimeRaw); */
   /* fChain->SetBranchAddress("T.hms.hTRIG5_tdcMultiplicity", &T_hms_hTRIG5_tdcMultiplicity, &b_T_hms_hTRIG5_tdcMultiplicity); */
   /* fChain->SetBranchAddress("T.hms.hTRIG5_tdcTime", &T_hms_hTRIG5_tdcTime, &b_T_hms_hTRIG5_tdcTime); */
   /* fChain->SetBranchAddress("T.hms.hTRIG5_tdcTimeRaw", &T_hms_hTRIG5_tdcTimeRaw, &b_T_hms_hTRIG5_tdcTimeRaw); */
   /* fChain->SetBranchAddress("T.hms.hTRIG6_tdcMultiplicity", &T_hms_hTRIG6_tdcMultiplicity, &b_T_hms_hTRIG6_tdcMultiplicity); */
   /* fChain->SetBranchAddress("T.hms.hTRIG6_tdcTime", &T_hms_hTRIG6_tdcTime, &b_T_hms_hTRIG6_tdcTime); */
   /* fChain->SetBranchAddress("T.hms.hTRIG6_tdcTimeRaw", &T_hms_hTRIG6_tdcTimeRaw, &b_T_hms_hTRIG6_tdcTimeRaw); */
   /* fChain->SetBranchAddress("T.hms.npsTRIG1_tdcMultiplicity", &T_hms_npsTRIG1_tdcMultiplicity, &b_T_hms_npsTRIG1_tdcMultiplicity); */
   /* fChain->SetBranchAddress("T.hms.npsTRIG1_tdcTime", &T_hms_npsTRIG1_tdcTime, &b_T_hms_npsTRIG1_tdcTime); */
   /* fChain->SetBranchAddress("T.hms.npsTRIG1_tdcTimeRaw", &T_hms_npsTRIG1_tdcTimeRaw, &b_T_hms_npsTRIG1_tdcTimeRaw); */
   /* fChain->SetBranchAddress("T.hms.npsTRIG2_tdcMultiplicity", &T_hms_npsTRIG2_tdcMultiplicity, &b_T_hms_npsTRIG2_tdcMultiplicity); */
   /* fChain->SetBranchAddress("T.hms.npsTRIG2_tdcTime", &T_hms_npsTRIG2_tdcTime, &b_T_hms_npsTRIG2_tdcTime); */
   /* fChain->SetBranchAddress("T.hms.npsTRIG2_tdcTimeRaw", &T_hms_npsTRIG2_tdcTimeRaw, &b_T_hms_npsTRIG2_tdcTimeRaw); */
   /* fChain->SetBranchAddress("T.hms.npsTRIG3_tdcMultiplicity", &T_hms_npsTRIG3_tdcMultiplicity, &b_T_hms_npsTRIG3_tdcMultiplicity); */
   /* fChain->SetBranchAddress("T.hms.npsTRIG3_tdcTime", &T_hms_npsTRIG3_tdcTime, &b_T_hms_npsTRIG3_tdcTime); */
   /* fChain->SetBranchAddress("T.hms.npsTRIG3_tdcTimeRaw", &T_hms_npsTRIG3_tdcTimeRaw, &b_T_hms_npsTRIG3_tdcTimeRaw); */
   /* fChain->SetBranchAddress("T.hms.npsTRIG4_tdcMultiplicity", &T_hms_npsTRIG4_tdcMultiplicity, &b_T_hms_npsTRIG4_tdcMultiplicity); */
   /* fChain->SetBranchAddress("T.hms.npsTRIG4_tdcTime", &T_hms_npsTRIG4_tdcTime, &b_T_hms_npsTRIG4_tdcTime); */
   /* fChain->SetBranchAddress("T.hms.npsTRIG4_tdcTimeRaw", &T_hms_npsTRIG4_tdcTimeRaw, &b_T_hms_npsTRIG4_tdcTimeRaw); */
   /* fChain->SetBranchAddress("T.hms.npsTRIG5_tdcMultiplicity", &T_hms_npsTRIG5_tdcMultiplicity, &b_T_hms_npsTRIG5_tdcMultiplicity); */
   /* fChain->SetBranchAddress("T.hms.npsTRIG5_tdcTime", &T_hms_npsTRIG5_tdcTime, &b_T_hms_npsTRIG5_tdcTime); */
   /* fChain->SetBranchAddress("T.hms.npsTRIG5_tdcTimeRaw", &T_hms_npsTRIG5_tdcTimeRaw, &b_T_hms_npsTRIG5_tdcTimeRaw); */
   /* fChain->SetBranchAddress("T.hms.npsTRIG6_tdcMultiplicity", &T_hms_npsTRIG6_tdcMultiplicity, &b_T_hms_npsTRIG6_tdcMultiplicity); */
   /* fChain->SetBranchAddress("T.hms.npsTRIG6_tdcTime", &T_hms_npsTRIG6_tdcTime, &b_T_hms_npsTRIG6_tdcTime); */

   
   
   Notify();
   
   ifstream mymap;
   mymap.open ("map");
   Int_t a,b,c;
   
   while (mymap >> a >> b>>c)
     {
       col[a]=b;
       row[a]=c;
       //   cout<<" pmtid="<<a<<" row="<<row[a]<<" col="<<col[a]<<endl;
     }
   mymap.close();
   
   
   gStyle->SetCanvasColor(0);
  gStyle->SetCanvasBorderSize(10);
  gStyle->SetCanvasBorderMode(0);
  gStyle->SetCanvasDefH(700);
  gStyle->SetCanvasDefW(700);

  gStyle->SetPadColor       (0);
  gStyle->SetPadBorderSize  (10);
  gStyle->SetPadBorderMode  (0);
  gStyle->SetPadBottomMargin(0.13);
  gStyle->SetPadTopMargin   (0.08);
  gStyle->SetPadLeftMargin  (0.15);
  gStyle->SetPadRightMargin (0.15);
  gStyle->SetPadGridX       (0);
  gStyle->SetPadGridY       (1);
  gStyle->SetPadTickX       (1);
  gStyle->SetPadTickY       (1);

  gStyle->SetFrameFillStyle ( 0);
  gStyle->SetFrameFillColor ( 0);
  gStyle->SetFrameLineColor ( 1);
  gStyle->SetFrameLineStyle ( 0);
  gStyle->SetFrameLineWidth ( 1);
  gStyle->SetFrameBorderSize(10);
  gStyle->SetFrameBorderMode( 0);

  gStyle->SetNdivisions(505);

  gStyle->SetLineWidth(2);
  gStyle->SetHistLineWidth(2);
  gStyle->SetFrameLineWidth(2);
  gStyle->SetLegendFillColor(0);
  gStyle->SetLegendFont(42);
  gStyle->SetMarkerSize(1.2);
  gStyle->SetMarkerStyle(20);

  gStyle->SetLabelSize(0.040,"X");
  gStyle->SetLabelSize(0.040,"Y");

  gStyle->SetLabelOffset(0.010,"X");
  gStyle->SetLabelOffset(0.010,"Y");

  gStyle->SetLabelFont(42,"X");
  gStyle->SetLabelFont(42,"Y");
  gStyle->SetTitleBorderSize(0);
  gStyle->SetTitleFont(42);
  gStyle->SetTitleFont(42,"X");
  gStyle->SetTitleFont(42,"Y");

  gStyle->SetTitleSize(0.045,"X");
  gStyle->SetTitleSize(0.045,"Y");

  gStyle->SetTitleOffset(1.4,"X");
  gStyle->SetTitleOffset(1.4,"Y");

  gStyle->SetTextSize(0.055);
  gStyle->SetTextFont(42);

  gStyle->SetOptStat(0);
   
}

Bool_t JulieT::Notify()
{
   // The Notify() function is called when a new file is opened. This
   // can be either for a new TTree in a TChain or when when a new TTree
   // is started when using PROOF. It is normally not necessary to make changes
   // to the generated code, but the routine can be extended by the
   // user if needed. The return value is currently not used.

   return kTRUE;
}

void JulieT::Show(Long64_t entry)
{
// Print contents of entry.
// If entry is not specified, print current entry
   if (!fChain) return;
   //  fChain->Show(entry);
   fChain->GetEntry(entry);

   cout<<"Ndata_NPS_cal_fly_adcCounter="<<Ndata_NPS_cal_fly_adcCounter<<endl;
   cout<<"Ndata_NPS_cal_fly_adcPulseTime="<<Ndata_NPS_cal_fly_adcPulseTime<<endl;
   cout<<" index, pmtid, time, amplitude, pedestal, error flag\n";
   for(int i=0;i<Ndata_NPS_cal_fly_adcPulseTime;i++)
     cout<<i<<"  "<<NPS_cal_fly_adcCounter[i]
	 <<" "<<NPS_cal_fly_adcPulseTime[i]
	 <<" "<< NPS_cal_fly_adcPulseAmp[i]
	 <<"  "<<NPS_cal_fly_adcPed[i]
	 <<"  "<<NPS_cal_fly_adcErrorFlag[i]
	 <<"||"
	 <<"  "<<NPS_cal_fly_goodAdcPulseAmp[int(NPS_cal_fly_adcCounter[i])]
	 <<"  "<<NPS_cal_fly_goodAdcPulseTime[int(NPS_cal_fly_adcCounter[i])]
	 <<"\n";
       


   /* cout<<" Wave formes \n"; */
   
   /* Int_t nsp=0; */
   
   /* while(nsp < Ndata_NPS_cal_fly_adcSampWaveform)  */
   /*   { */
   /*     cout<<"wf index="<<nsp<<": "; */
   /*     cout<<"pmt number="<<NPS_cal_fly_adcSampWaveform[nsp++]<<": "; */
   /*     Int_t nsample=NPS_cal_fly_adcSampWaveform[nsp++]; */
   /*     cout<<"n sample="<<nsample<<"; "; */
   /*     for(int i=0;i<nsample;i++) */
   /* 	 { */
   /* 	   cout<<NPS_cal_fly_adcSampWaveform[nsp]<<", "; */
   /* 	   nsp++; */
   /* 	 } */
   /*     cout<<endl<<endl; */
   /*   }      */
}


Int_t JulieT::Cut(Long64_t entry)
{
// This function may be called from Loop.
// returns  1 if entry is accepted.
// returns -1 otherwise.
   return 1;
}
#endif // #ifdef T_cxx
