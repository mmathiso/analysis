//////////////////////////////////////////////////////////
// This class has been automatically generated on
// Thu Mar 28 11:20:17 2024 by ROOT version 6.26/10
// from TTree h1/HUT
// found on file: ../mc-single-arm/worksim/kin60-2-lh2-s2.root
//////////////////////////////////////////////////////////

#ifndef reweight_h
#define reweight_h

#include <TROOT.h>
#include <TChain.h>
#include <TFile.h>

// Header file for the classes stored in the TTree if any.

class reweight {
public :
   TTree          *fChain;   //!pointer to the analyzed TTree or TChain
   Int_t           fCurrent; //!current Tree number in a TChain

// Fixed size dimensions of array or collections stored in the TTree if any.

   // Declaration of leaf types
   Float_t         hsxfp;
   Float_t         hsyfp;
   Float_t         hsxpfp;
   Float_t         hsypfp;
   Float_t         hsxtari;
   Float_t         hsytari;
   Float_t         hsxptari;
   Float_t         hsyptari;
   Float_t         hsztari;
   Float_t         hsdeltai;
   Float_t         hsytar;
   Float_t         hsxptar;
   Float_t         hsyptar;
   Float_t         hsztar;
   Float_t         hsdelta;
   Float_t         fry;
   Float_t         xsnum;
   Float_t         ysnum;
   Float_t         xsieve;
   Float_t         ysieve;
   Float_t         stop_id;
   Float_t         hsvxi;
   Float_t         hsvyi;

   // List of branches
   TBranch        *b_hsxfp;   //!
   TBranch        *b_hsyfp;   //!
   TBranch        *b_hsxpfp;   //!
   TBranch        *b_hsypfp;   //!
   TBranch        *b_hsxtari;   //!
   TBranch        *b_hsytari;   //!
   TBranch        *b_hsxptari;   //!
   TBranch        *b_hsyptari;   //!
   TBranch        *b_hsztari;   //!
   TBranch        *b_hsdeltai;   //!
   TBranch        *b_hsytar;   //!
   TBranch        *b_hsxptar;   //!
   TBranch        *b_hsyptar;   //!
   TBranch        *b_hsztar;   //!
   TBranch        *b_hsdelta;   //!
   TBranch        *b_fry;   //!
   TBranch        *b_xsnum;   //!
   TBranch        *b_ysnum;   //!
   TBranch        *b_xsieve;   //!
   TBranch        *b_ysieve;   //!
   TBranch        *b_stop_id;   //!
   TBranch        *b_hsvxi;   //!
   TBranch        *b_hsvyi;   //!

   reweight(TTree *tree=0);
   virtual ~reweight();
   virtual void     mcWt(string tgt="h",string angle="21", string mom="3p3", string spec="hms");
   virtual TGraph2D* getRadCorrW2(string target = "h", Int_t choice = 3);
   virtual Float_t  getMom(string kin="h21deg2p7", string spec="hms");
   virtual bool     collCut(double th=0., double ph=0., double delta=0., double y = 0.);
   virtual bool     fidCut(double xfp=0, double yfp=0, double xpfp=0, double ypfp=0 );
   virtual Int_t    Cut(Long64_t entry);
   virtual Int_t    GetEntry(Long64_t entry);
   virtual Long64_t LoadTree(Long64_t entry);
   virtual void     Init(TTree *tree);
   virtual void     Loop();
   virtual Bool_t   Notify();
   virtual void     Show(Long64_t entry = -1);
};

#endif

#ifdef reweight_cxx
reweight::reweight(TTree *tree) : fChain(0) 
{
// if parameter tree is not specified (or zero), connect the file
// used to generate this class and read the Tree.
   if (tree == 0) {
      TFile *f = (TFile*)gROOT->GetListOfFiles()->FindObject("../mc-single-arm/worksim/kin60-2-lh2-s2.root");
      if (!f || !f->IsOpen()) {
         f = new TFile("../mc-single-arm/worksim/kin60-2-lh2-s2.root");
      }
      f->GetObject("h1",tree);

   }
   Init(tree);
}

reweight::~reweight()
{
   if (!fChain) return;
   delete fChain->GetCurrentFile();
}

Int_t reweight::GetEntry(Long64_t entry)
{
// Read contents of entry.
   if (!fChain) return 0;
   return fChain->GetEntry(entry);
}
Long64_t reweight::LoadTree(Long64_t entry)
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

void reweight::Init(TTree *tree)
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

   fChain->SetBranchAddress("hsxfp", &hsxfp, &b_hsxfp);
   fChain->SetBranchAddress("hsyfp", &hsyfp, &b_hsyfp);
   fChain->SetBranchAddress("hsxpfp", &hsxpfp, &b_hsxpfp);
   fChain->SetBranchAddress("hsypfp", &hsypfp, &b_hsypfp);
   fChain->SetBranchAddress("hsxtari", &hsxtari, &b_hsxtari);
   fChain->SetBranchAddress("hsytari", &hsytari, &b_hsytari);
   fChain->SetBranchAddress("hsxptari", &hsxptari, &b_hsxptari);
   fChain->SetBranchAddress("hsyptari", &hsyptari, &b_hsyptari);
   fChain->SetBranchAddress("hsztari", &hsztari, &b_hsztari);
   fChain->SetBranchAddress("hsdeltai", &hsdeltai, &b_hsdeltai);
   fChain->SetBranchAddress("hsytar", &hsytar, &b_hsytar);
   fChain->SetBranchAddress("hsxptar", &hsxptar, &b_hsxptar);
   fChain->SetBranchAddress("hsyptar", &hsyptar, &b_hsyptar);
   fChain->SetBranchAddress("hsztar", &hsztar, &b_hsztar);
   fChain->SetBranchAddress("hsdelta", &hsdelta, &b_hsdelta);
   fChain->SetBranchAddress("fry", &fry, &b_fry);
   fChain->SetBranchAddress("xsnum", &xsnum, &b_xsnum);
   fChain->SetBranchAddress("ysnum", &ysnum, &b_ysnum);
   fChain->SetBranchAddress("xsieve", &xsieve, &b_xsieve);
   fChain->SetBranchAddress("ysieve", &ysieve, &b_ysieve);
   fChain->SetBranchAddress("stop_id", &stop_id, &b_stop_id);
   fChain->SetBranchAddress("hsvxi", &hsvxi, &b_hsvxi);
   fChain->SetBranchAddress("hsvyi", &hsvyi, &b_hsvyi);
   Notify();
}

Bool_t reweight::Notify()
{
   // The Notify() function is called when a new file is opened. This
   // can be either for a new TTree in a TChain or when when a new TTree
   // is started when using PROOF. It is normally not necessary to make changes
   // to the generated code, but the routine can be extended by the
   // user if needed. The return value is currently not used.

   return kTRUE;
}

void reweight::Show(Long64_t entry)
{
// Print contents of entry.
// If entry is not specified, print current entry
   if (!fChain) return;
   fChain->Show(entry);
}
Int_t reweight::Cut(Long64_t entry)
{
// This function may be called from Loop.
// returns  1 if entry is accepted.
// returns -1 otherwise.
   return 1;
}
#endif // #ifdef reweight_cxx
