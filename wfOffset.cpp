#include <TH2.h>
#include <TFile.h>
#include <TTree.h>
#include <TStyle.h>
#include <TCanvas.h>
#include <cstdlib>
#include <TMath.h>
#include <vector>
#include <iostream>
#include <iomanip>


void wfOffsets(Int_t run = 3020, Double_t ampCut = 10., Bool_t Output = 1, Bool_t multirun = 0)
{ 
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
  TH1D *h[nBlocks];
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
  Double_t changeOffset[nBlocks];
  TCanvas *cFitStatus;
  TH2F *hFitStatus;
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
  //Bool_t skipEdges = kFALSE;

  std::vector<Int_t> runlist;

  ofstream outFile;

  gStyle->SetOptStat("ne");
  gStyle->SetOptFit(100);

  for (Int_t i = 0; i < nBlocks; i++) {
    h[i] = new TH1D(Form("Block_%i", i), "", 800, -40, 40);
  }
  
  if(multirun){
    ifstream file;
    Int_t run;

    file.open("wfOffset_runlist.txt");
    
    while (file.is_open()) {
      file >> run;
      runlist.push_back(run);
      cout << "Added run " << run << " to run list." << endl;
      if(file.eof()) break;
    }
    runlist.pop_back();
    file.close();
  }

  else {
    runlist.push_back(run);
    cout << "Added run " << run << " to run list." << endl;
  }

  Int_t nruns = runlist.size();

  /*for (std::vector<Int_t>::iterator runlistIt = runlist.begin(); runlistIt != runlist.end(); ++runlistIt){
      //runTree = Form("/volatile/hallc/nps/mathison/ROOTfiles/WF/nps_production_%i_*_4_wf.root?#WF", *runlistIt);
      //runTree = Form("/volatile/hallc/nps/kerver/ROOTfiles/WF/redo_Kin36_2/nps_production_%i_*_4_wf.root?#WF", *runlistIt);
      //runTree = Form("/volatile/hallc/nps/wassim/ROOTfiles/Waveform/ALL_KIN_5samp/nps_wf_production_%i_0.root?#T", *runlistIt);
      runTree = Form("/volatile/hallc/nps/kerver/ROOTfiles/WF/Kin60_4b_Kin60_2/nps_production_%i_*_4_wf.root?#WF", *runlistIt);
      if( (3013 <= run && run <= 3062) || (6874 <= run && run <= 6880) ) {
	runTree = Form("/volatile/hallc/nps/kerver/ROOTfiles/WF/%i/nps_production_%i_*_4_wf.root?#WF", *runlistIt, *runlistIt);
      }
      nfiles = chWF->Add(runTree,0);
      //cout << "Added " << nfiles << " files from run " << *runlistIt << " to TChain." << endl;

      for(Int_t i = 0; i < nfiles; i++){
	runTree = Form("/volatile/hallc/nps/kerver/ROOTfiles/WF/Kin60_4b_Kin60_2/nps_production_%i_%i_4_wf.root?#WF", *runlistIt, i);
	if( (3013 <= run && run <= 3062) || (6874 <= run && run <= 6880) ) {
	  runTree = Form("/volatile/hallc/nps/kerver/ROOTfiles/WF/%i/nps_production_%i_%i_4_wf.root?#WF", *runlistIt, *runlistIt, i);
	}
	chWF->Add(runTree,0);
	cout << "Added " << runTree << " to TChain." << endl;
      } // end loop over nfiles
    } // end loop over runlist vector
    */

  for(std::vector<Int_t>::iterator runlistIt = runlist.begin(); runlistIt != runlist.end(); ++runlistIt) {

    Int_t currentrun = std::distance(runlist.begin(), runlistIt) + 1;
    TChain *ch = new TChain("WF","");
    TChain *chWF = new TChain("WF","");
    TString runTree;
    Int_t nfiles;
    
    //runTree = Form("/volatile/hallc/nps/mathison/ROOTfiles/WF/nps_production_%i_*_4_wf.root?#WF", *runlistIt);
    //runTree = Form("/cache/hallc/c-nps/users/kerver/WF/Kin60_4b_Kin60_2/nps_production_%i_*_4_wf.root?#WF",*runlistIt);
    //runTree = Form("/volatile/hallc/nps/kerver/ROOTfiles/WF/Kin60_4b_Kin60_2/nps_production_%i_*_4_wf.root?#WF",*runlistIt);
    runTree = Form("/cache/hallc/c-nps/analysis/pass2/WF/nps_production_%i_*_wf.root?#WF",*runlistIt);
    //if( (3013 <= *runlistIt && *runlistIt <= 3062) || (6874 <= *runlistIt && *runlistIt <= 6880) ) {
      //runTree = Form("/volatile/hallc/nps/kerver/ROOTfiles/WF/redo_Kin36_2/nps_production_%i_*_4_wf.root?#WF", *runlistIt);
      //runTree = Form("/volatile/hallc/nps/kerver/ROOTfiles/WF/%i/nps_production_%i_*_4_wf.root?#WF", *runlistIt, *runlistIt);
    //}
    nfiles = ch->Add(runTree,0);
    
    for(Int_t i = 0; i < nfiles; i++){
      //runTree = Form("/cache/hallc/c-nps/users/kerver/WF/Kin60_4b_Kin60_2/nps_production_%i_%i_4_wf.root?#WF", *runlistIt, i);
      //runTree = Form("/volatile/hallc/nps/kerver/ROOTfiles/WF/Kin60_4b_Kin60_2/nps_production_%i_%i_4_wf.root?#WF",*runlistIt,i);
      runTree = Form("/cache/hallc/c-nps/analysis/pass2/WF/nps_production_%i_%i_wf.root?#WF",*runlistIt,i);
      //if( (3013 <= *runlistIt && *runlistIt <= 3062) || (6874 <= *runlistIt && *runlistIt <= 6880) ) {
	//runTree = Form("/volatile/hallc/nps/kerver/ROOTfiles/WF/redo_Kin36_2/nps_production_%i_%i_4_wf.root?#WF", *runlistIt, i);
	//runTree = Form("/volatile/hallc/nps/kerver/ROOTfiles/WF/%i/nps_production_%i_%i_4_wf.root?#WF", *runlistIt, *runlistIt, i);
      //}
      chWF->Add(runTree,0);
      cout << "Added " << runTree << " to TChain." << endl;
    } // end loop over nfiles
    //cout << "Added " << nfiles << " files from run " << *runlistIt << " to TChain." << endl;
    
    
    
    /*runTree = "/volatile/hallc/nps/mathison/ROOTfiles/WF/nps_production_3020_0_4_wf.root";
      
      TFile *f = TFile::Open(runTree,"READ");
      
      TTree *chWF = (TTree *)f->Get("WF");*/
    
    /*Double_t evtVal;
      chWF->SetBranchAddress("evt",&evtVal);*/
    
    Double_t runnum = 0;
    Double_t WFevt = 0;
    std::vector<Int_t> *wfnpulse = nullptr;
    std::vector<Double_t> *wftime = nullptr;
    std::vector<Double_t> *wfampl = nullptr;
    std::vector<Double_t> *wfchi2 = nullptr;
    
    //double amplwf[nBlocks];
    //double timewf[nBlocks];
    
    TBranch *b_runnum;
    TBranch *b_WFevt;
    TBranch *b_wfnpulse;
    TBranch *b_wfampl;
    TBranch *b_wftime;
    TBranch *b_wfchi2;
    
    chWF->SetBranchAddress("runnum",&runnum,&b_runnum);
    chWF->SetBranchAddress("evt",&WFevt,&b_WFevt);  
    chWF->SetBranchAddress("wfnpulse",&wfnpulse,&b_wfnpulse);
    chWF->SetBranchAddress("wfampl",&wfampl,&b_wfampl);
    chWF->SetBranchAddress("wftime",&wftime,&b_wftime);
    chWF->SetBranchAddress("chi2",&wfchi2,&b_wfchi2);
    
    
    //x36_2 runs do not have runnum branch/indices
    //As of 10/16/25, now they do
    TChainIndex *idx;
    /*if( (3013 <= *runlistIt && *runlistIt <= 3062) || (6874 <= *runlistIt && *runlistIt <= 6880) ) idx = new TChainIndex(chWF,"evt","0");
      
      else*/ idx = new TChainIndex(chWF,"runnum","evt");
    
    chWF->SetTreeIndex(idx);
    chWF->GetEntry(0);
    
    /*TVirtualIndex *vIdx = chWF->GetTreeIndex();
      TTreeIndex *idx = dynamic_cast<TTreeIndex *>(vIdx);
      Long64_t *indexArray = idx->GetIndex();*/
    
    //if (skipEdges) cout << "Skipping edge blocks" << endl;
    
    Long64_t nentries = chWF->GetEntries();
    //nentries = 100000;
    
    for (Long64_t jentry=0; jentry<nentries; jentry++) {
      if (jentry%10000==0) cout << jentry << " of " << nentries << ", run " << currentrun << " of " << nruns << endl;
      /*if ( (3013 <= *runlistIt && *runlistIt <= 3062) || (6874 <= *runlistIt && *runlistIt <= 6880) ) chWF->GetEntry(idx->GetEntryNumberWithIndex(jentry,0));
	else*/ chWF->GetEntry(idx->GetEntryNumberWithIndex(runnum,jentry));
      // std::cout<<"Event "<<evtVal<<":\n";
      
      // walk blocks → accumulate an index into the flat wfampl vector
      Long64_t flatIdx = 0;
      for (size_t block = 0; block < wfnpulse->size(); ++block) {
	Int_t nPulse = (*wfnpulse)[block];
	if (nPulse > 0) {
	  // std::cout<<"  Block "<<block<<" → "<<nPulse<<" pulse(s):\n";
	  for (Int_t p = 0; p < nPulse; p++) {
	    if ((*wftime)[flatIdx + p] > -50. && (*wftime)[flatIdx + p] < 50. && (*wfampl)[flatIdx + p] > ampCut && (*wfchi2)[block] > 0. && (*wfchi2)[block] < 50.) {
	      //std::cout<<"    pulse["<<p<<"] time = "<< (*wftime)[flatIdx + p] << "\tamplitude = " << (*wfampl)[flatIdx + p] << endl;
	      h[block]->Fill((*wftime)[flatIdx + p]);
	    }
	  }
	}
	flatIdx += nPulse;
      }
    } // end event loop
    
  } //end loop over runlist vector
  
  /*for(Long64_t jentry = 0; jentry < nentries; jentry++) {
    if (jentry%10000==0) cout << jentry << " out of " << nentries << " entries processed." << endl;
    chWF->GetEntry(jentry);
    //chWF->GetEntry(indexArray[jentry]);
    //cout << "entry: " << jentry << endl;
    //cout << fixed << "sorted[" << jentry << "] -> original Entry=" << indexArray[jentry] << ", evt=" << evtVal << endl;
    
    for(Int_t i = 0; i < timewf->size(); i++) {
      //if( (*timewf)[i] < -100. || (*timewf)[i] > 100.) continue;
      //if( (*amplwf)[i] <= 10.) continue;
      if ( timewf->at(i) > -100. && timewf->at(i) < 100. && amplwf->at(i) > 10.){
	h[i]->Fill( timewf->at(i) );
	//cout << jentry << "\t" << i << "\t" << timewf->at(i) << "\t" << amplwf->at(i) << endl;
      }
    }
  }*/
  /*for (Long64_t jentry = 0; jentry < nentries; jentry++) {
  //if ((jentry%10000)==0) cout << jentry << " out of " << nentries << " entries processed."<< endl;
  chWF->GetEntry(jentry);
  cout << "entry: " << jentry << endl;
  
  for (Int_t i = 0; i < nBlocks; i++) {
  
      if((*timewf)[i] != -100. && (*amplwf)[i] >=10.){
      cout << jentry << "\t" << i << "\t" << (*timewf)[i] << "\t" << (*amplwf)[i] << endl;
      h[i]->Fill((*timewf)[i]);
      }
      if((*timewf)[i] < -100. || (*timewf)[i] > 100.) continue;
      if((*amplwf)[i] <= 10.) continue;
      if((*timewf)[i] > -100. && (*timewf)[i] < 100. && (*amplwf)[i] >= 10.) h[i]->Fill((*timewf)[i]);
      for (Int_t j = 0; j < maxPulses; j++) {
      if (wftime[i][j] < -200 || wftime[i][j] > 200) continue;
      if (wfampl[i][j] <= 10.) continue;
	h[i]->Fill(wftime[i][j]);
      }
  }
  
    }*/
  
  for (Int_t i = 0; i < nBlocks; i++) {
    if (h[i]->GetEntries() < 1) {
      cout << "No events in histogram for block " << i << ", cannot not be drawn." << endl;
      /*stddev[i] = 0;
      background[i] = 0;
      maxval[i] = 0;*/
      //fitstatus[i] = 1;
      //continue;
    }
    /*if (skipEdges) {
	if (i < 60 || i > 1019 || (i % 30) < 6 || (i % 30) > 27) {
	  stddev[i] = 0;
	  background[i] = 0;
	  maxval[i] = 0;
	  continue;
	  }
	  }*/
    maxbin[i] = h[i]->GetMaximumBin();
    pulseTime[i] = h[i]->GetXaxis()->GetBinCenter(maxbin[i]);
    //cout << pulseTime[i] << endl;
    maxval[i] = h[i]->GetMaximum();

    fitb1[i] = new TF1("fitb1", "[0]+[1]*(exp(-0.5*(pow((x-[2])/[3],2)))+exp(-0.5*(pow((x-[2]-2)/[3],2)))+exp(-0.5*(pow((x-[2]-4)/[3],2)))+exp(-0.5*(pow((x-[2]-6)/[3],2)))+exp(-0.5*(pow((x-[2]-8)/[3],2)))+exp(-0.5*(pow((x-[2]+2)/[3],2)))+exp(-0.5*(pow((x-[2]+4)/[3],2)))+exp(-0.5*(pow((x-[2]+6)/[3],2)))+exp(-0.5*(pow((x-[2]+8)/[3],2))))", -34., -16.);
    fitb1[i]->SetParameters(50., maxval[i]/5., 0., 2.);
    fitb1[i]->SetParLimits(0, 0., maxval[i]/5.);
    fitb1[i]->SetParLimits(1, 0., maxval[i]/5.);
    fitb1[i]->SetParLimits(2, -26., -24.);
    fitb1[i]->SetParLimits(3, 0., 4.);
    h[i]->Fit("fitb1", "RQ0");

    background[i] = fitb1[i]->GetParameter(0);
    bkgamp[i] = fitb1[i]->GetParameter(1);
    bkgmean[i] = fitb1[i]->GetParameter(2);
    bkgstddev[i] = fitb1[i]->GetParameter(3);

    fitb2[i] = new TF1("fitb2", "[0]+[1]*(exp(-0.5*(pow((x-[2])/[3],2)))+exp(-0.5*(pow((x-[2]-2)/[3],2)))+exp(-0.5*(pow((x-[2]-4)/[3],2)))+exp(-0.5*(pow((x-[2]-6)/[3],2)))+exp(-0.5*(pow((x-[2]-8)/[3],2)))+exp(-0.5*(pow((x-[2]+2)/[3],2)))+exp(-0.5*(pow((x-[2]+4)/[3],2)))+exp(-0.5*(pow((x-[2]+6)/[3],2)))+exp(-0.5*(pow((x-[2]+8)/[3],2))))", 116., 134.);
    fitb2[i]->SetParameters(background[i], bkgamp[i], bkgmean[i], bkgstddev[i]);
    fitb2[i]->SetParLimits(0, 0., maxval[i]/2.);
    fitb2[i]->SetParLimits(1, 0., maxval[i]/2.);
    fitb2[i]->SetParLimits(2, -26., -24.);
    fitb2[i]->SetParLimits(3, 0., 2.);
    h[i]->Fit("fitb2", "RQ0");

    background[i] = fitb2[i]->GetParameter(0);
    bkgamp[i] = fitb2[i]->GetParameter(1);
    bkgmean[i] = fitb2[i]->GetParameter(2);
    bkgstddev[i] = fitb2[i]->GetParameter(3);
    
    //no threshold: [0]*(exp(-0.5*(pow((x-[1])/[2],2)))+exp(-0.5*(pow((x-[1]-28)/[2],2))))+[3]+[4]*(exp(-0.5*pow((x-[1]-16)/[5],2)))
    //threshold: gaus(0) + [3]
    fit1[i] = new TF1("fit1", "gaus(0)+[3]+[4]*(exp(-0.5*(pow((x-[5])/[6],2)))+exp(-0.5*(pow((x-[5]-2)/[6],2)))+exp(-0.5*(pow((x-[5]-4)/[6],2)))+exp(-0.5*(pow((x-[5]-6)/[6],2)))+exp(-0.5*(pow((x-[5]-8)/[6],2)))+exp(-0.5*(pow((x-[5]+2)/[6],2)))+exp(-0.5*(pow((x-[5]+4)/[6],2)))+exp(-0.5*(pow((x-[5]+6)/[6],2)))+exp(-0.5*(pow((x-[5]+8)/[6],2))))", pulseTime[i]-9., pulseTime[i]+9.);
    fit1[i]->SetParameters(maxval[i] - background[i], 0., 4., background[i], bkgamp[i], 0., bkgstddev[i]);
    fit1[i]->SetParLimits(0, 0., maxval[i]);
    fit1[i]->SetParLimits(1, pulseTime[i] - 4., pulseTime[i] + 4.);
    fit1[i]->SetParLimits(2, 0., 4.);
    fit1[i]->FixParameter(3, background[i]);
    fit1[i]->FixParameter(4, bkgamp[i]);
    fit1[i]->FixParameter(5, 0.);
    fit1[i]->FixParameter(6, bkgstddev[i]);
    //fit1[i]->SetParLimits(3, 0., maxval[i]/8.);
    //fit1[i]->SetParLimits(5, 0., 20.);
    //fit1[i]->SetParLimits(6, 0., maxval[i]/5.);
    h[i]->Fit("fit1", "RQ0B");
    mean[i] = fit1[i]->GetParameter(1);
    stddev[i] = fit1[i]->GetParameter(2);
    //background[i] = fit1[i]->GetParameter(3);
    
    //no threshold: [0]*(exp(-0.5*(pow((x-[1])/[2],2)))+exp(-0.5*(pow((x-[1]-28)/[2],2))))+[3]+[4]*(exp(-0.5*pow((x-[1]-16)/[5],2)))
    //threshold: gaus(0) + [3]
    fit2[i] = new TF1("fit2", "gaus(0)+[3]+[4]*(exp(-0.5*(pow((x-[5])/[6],2)))+exp(-0.5*(pow((x-[5]-2)/[6],2)))+exp(-0.5*(pow((x-[5]-4)/[6],2)))+exp(-0.5*(pow((x-[5]-6)/[6],2)))+exp(-0.5*(pow((x-[5]-8)/[6],2)))+exp(-0.5*(pow((x-[5]+2)/[6],2)))+exp(-0.5*(pow((x-[5]+4)/[6],2)))+exp(-0.5*(pow((x-[5]+6)/[6],2)))+exp(-0.5*(pow((x-[5]+8)/[6],2))))", mean[i] - 9.0, mean[i] + 9.0);
    fit2[i]->SetParameters(maxval[i] - background[i], mean[i], stddev[i], background[i], bkgamp[i], 0., bkgstddev[i]);
    fit2[i]->SetParLimits(0, 0., maxval[i]);
    fit2[i]->SetParLimits(1, pulseTime[i] - 4., pulseTime[i] + 4.);
    fit2[i]->SetParLimits(2, 0., 2.);
    fit2[i]->SetParLimits(3, 0., maxval[i]/2.);
    fit2[i]->SetParLimits(4, 0., maxval[i]/2.);
    fit2[i]->SetParLimits(5., pulseTime[i] - 1., pulseTime[i] + 1);
    fit2[i]->SetParLimits(6., 0., 4.);
    //fit2[i]->SetParLimits(5, 0., 20.);
    //fit2[i]->SetParLimits(6, 0., maxval[i]/5.);
    h[i]->Fit("fit2", "RQB");
    
    mean[i] = fit2[i]->GetParameter(1);
    stddev[i] = fit2[i]->GetParameter(2);
    background[i] = fit2[i]->GetParameter(3);
    noise[i] = 0.5*(h[i]->GetBinContent(h[i]->FindBin(bkgmean[i]))+h[i]->GetBinContent(h[i]->FindBin(bkgmean[i]+1.)));;
    chi2[i] = fit2[i]->GetChisquare();
    ndf[i] = fit2[i]->GetNDF();

    /*if (h[i]->GetEntries() < nentries/1080. || maxval[i] < 100) {
      fitstatus[i] = 2;
      cout << "Block " << i << " has low statistics!" << endl;
      }*/

    if (fit2[i]->GetParameter(0) < 0.) fitstatus[i] = 1;
    if (mean[i] > 20. || mean[i] < -20.) fitstatus[i] = 1;
    if (stddev[i] > 10.) fitstatus[i] = 1;
    if (background[i] > maxval[i]/2. || background[i] < 0.) fitstatus[i] = 1;
    if (fit2[i]->GetParameter(4) > fit2[i]->GetParameter(0)) fitstatus[i] = 1;
    if (maxval[i] < 15) fitstatus[i] = 1;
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


  return;
}

void test() {
  //using namespace ROOT;
  
  ifstream file;
  Int_t run;
  vector<Int_t> runlist;

  file.open("wfOffset_runlist.txt");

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
    runTree = Form("/volatile/hallc/nps/mathison/ROOTfiles/WF/nps_production_%i_*_4_wf.root?#WF", *runlistIt);
    nfiles = chWF->Add(runTree,0);
    cout << "Added " << nfiles << " files from run " << *runlistIt << " to TChain." << endl;
  }

  ROOT::RDataFrame d(*chWF);

  auto timeCut = [](double x) {return x > -100. && x < 100.;};
  auto amplCut = [](double x) {return x > 10.;};
  
  auto htimewf = d.Histo1D("timewf");

  auto d735 = d.Define("timewf735","timewf[735]").Define("amplwf735","amplwf[735]");
  auto htimewf735 = d735.Histo1D("timewf735");

  auto goodtimewf735 = d735.Filter(timeCut, {"timewf735"}).Filter(amplCut, {"amplwf735"});
  auto hgoodtimewf735 = goodtimewf735.Histo1D("timewf735");
  
  /*auto goodtimewf = d.Define("goodtimewf",[](const ROOT::RVecD &wftime) {return wftime[wftime > -100.];});
  auto hgoodtimewf = d
    .Define("goodtimewf",[](const ROOT::RVecD &wftime) {return wftime[wftime > -100.];})
    .Histo1D("timewf");*/

  TCanvas *c1 = new TCanvas();
  htimewf->DrawClone();

  TCanvas *c2 = new TCanvas();
  htimewf735->DrawClone();

  TCanvas *c3 = new TCanvas();
  hgoodtimewf735->DrawClone();
  
  return;
}


void test2(Int_t run = 3020, Bool_t useOffsets = 1) {
  const Int_t nBlocks = 1080;
  /*TChain *chWF = new TChain("WF","");
  TString runTree = Form("/volatile/hallc/nps/mathison/ROOTfiles/WF/nps_production_%i_*_4_wf.root?#WF", run);
  chWF->Add(runTree,0);*/

  Double_t offset[nBlocks] = {0.};

  if(useOffsets) {
    ifstream offsetfile;
    
    //offsetfile.open(Form("NPS_Offsets/wfOffsets_%i.txt",run));
    offsetfile.open("NPS_Offsets/wfOffsets_test.txt");
    
    for (Int_t i = 0; i < nBlocks; i++) {
      offsetfile >> offset[i];
    }

    offsetfile.close();
  }

  //TString runFile = Form("/volatile/hallc/nps/mathison/ROOTfiles/WF/nps_production_%i_*_4_wf.root",run);
  //TString runTTree = Form("/volatile/hallc/nps/mathison/ROOTfiles/WF/nps_production_%i_*_4_wf.root?#T",run);
  //TString runWFTree = Form("/volatile/hallc/nps/mathison/ROOTfiles/WF/nps_production_%i_*_4_wf.root?#WF",run);
  //TString runWFTree = Form("/volatile/hallc/nps/kerver/ROOTfiles/WF/redo_Kin36_2/nps_production_%i_*_4_wf.root?#WF",run);
  TString runWFTree = Form("/volatile/hallc/nps/kerver/ROOTfiles/WF/%i/nps_production_%i_*_4_wf.root?#WF",run,run);
  //TString runTTree = Form("/volatile/hallc/nps/kerver/ROOTfiles/WF/redo_Kin36_2/nps_production_%i_*_4_wf.root?#T",run);

  
  TChain *ch = new TChain("WF","");
  TChain *T = new TChain("T","");
  TChain *WF = new TChain("WF","");

  //Int_t nTfiles = T->Add(runTTree,0);
  Int_t nWFfiles = ch->Add(runWFTree,0);
  
  for(Int_t i = 0; i < nWFfiles; i++){
    runWFTree = Form("/cache/hallc/c-nps/users/kerver/WF/Kin60_4b_Kin60_2/nps_production_%i_%i_4_wf.root?#WF", run, i);
    //if( (3013 <= run && run <= 3062) || (6874 <= run && run <= 6880) ) {
      //runTree = Form("/volatile/hallc/nps/kerver/ROOTfiles/WF/redo_Kin36_2/nps_production_%i_%i_4_wf.root?#WF", run, i);
      //runWFTree = Form("/volatile/hallc/nps/kerver/ROOTfiles/WF/%i/nps_production_%i_%i_4_wf.root?#WF", run, run, i);
    //}
    WF->Add(runWFTree,0);
    cout << "Added " << runWFTree << " to TChain." << endl;
  }

  cout << "Added " /*<< nTfiles << " to T chain and " */<< nWFfiles << " to WF chain from " << runWFTree <<  endl;
  //if(nTfiles!=nWFfiles) cout << "ERROR! Different number of T trees and WF trees opened" << endl;
  
  /*TFile *f = TFile::Open(runTree,"READ");
  cout << "Opened file " << runTree << endl;
  
  TTree *T = (TTree*)f->Get("T");
  TTree *WF = (TTree*)f->Get("WF");*/
  
  Double_t Tevt = 0;
  Double_t xfp = 0;
  Double_t yfp = 0;
  Double_t xpfp = 0;
  Double_t ypfp = 0;

  Double_t runnum = 0;
  Double_t WFevt = 0;
  //vector<Double_t> *amplwf = nullptr;
  //vector<Double_t> *timewf = nullptr;
  vector<Int_t> *wfnpulse = nullptr;
  vector<Double_t> *wfampl = nullptr;
  vector<Double_t> *wftime = nullptr;
  vector<Double_t> *chi2 = nullptr;

  //T->SetBranchAddress("g.evnum",&Tevt);
  /*T->SetBranchAddress("H.dc.x_fp",&xfp);
  T->SetBranchAddress("H.dc.y_fp",&yfp);
  T->SetBranchAddress("H.dc.xp_fp",&xpfp);
  T->SetBranchAddress("H.dc.yp_fp",&ypfp);*/

  WF->SetBranchAddress("runnum", &runnum);
  WF->SetBranchAddress("evt",&WFevt);
  //WF->SetBranchAddress("amplwf",&amplwf);
  //WF->SetBranchAddress("timewf",&timewf);
  WF->SetBranchAddress("wfnpulse",&wfnpulse);
  WF->SetBranchAddress("wfampl",&wfampl);
  WF->SetBranchAddress("wftime",&wftime);
  WF->SetBranchAddress("chi2",&chi2);

  TChainIndex *idx;
  /*if( (3013 <= run && run <= 3062) || (6874 <= run && run <= 6880) ) idx = new TChainIndex(WF,"evt","0");
  
    else*/ idx = new TChainIndex(WF,"runnum","evt");
  
  WF->SetTreeIndex(idx);
  WF->GetEntry(0);
  
  /*WF->BuildIndex("runnum","evt");
  TTreeIndex *idx = dynamic_cast<TTreeIndex*> (WF->GetTreeIndex());
  Long64_t *sortedEntries = idx->GetIndex();
  Long64_t nentries = idx->GetN();*/

  /*TVirtualIndex *vIdx = WF->GetTreeIndex();
  TTreeIndex *idx = dynamic_cast<TTreeIndex *>(vIdx);
  Long64_t *indexArray = idx->GetIndex();*/
  
  TH1D *hRaw = new TH1D("Raw", "Uncorrected pulse times;Pulse time / 1ns;Counts", 200, -100., 100.);
  TH1D *hRawZoom = new TH1D("RawZoom", "Uncorrected pulse times;Pulse time / 0.25ns;Counts", 400, -50., 50.);
  TH1D *hCorr = new TH1D("Corr", "Corrected pulse times;Pulse time / 1ns;Counts", 200, -100., 100.);
  TH1D *hCorrZoom = new TH1D("CorrZoom", "Corrected pulse times;Pulse time / 0.25ns;Counts", 400, -50., 50.);
  TH1D *h40u4a10 = new TH1D("h40u4a10","Block 40 uncorrected pulse times, amp>10mV;Pulse time / 0.25ns;Counts", 400, -50., 50.); //h[Block#][u = uncorrected;c = corrected][# of bins/ns]a[amp threshold]
  TH1D *h40c4a10 = new TH1D("h40c4a10","Block 40 corrected pulse times, amp>10mV;Pulse time / 0.25ns;Counts", 400, -50., 50.);
  TH1D *h40u10a10 = new TH1D("h40u10a10", "Block 40 uncorrected pulse times, amp>10mV;Pulse time / 0.1ns; Counts", 1000, -50., 50.);
  TH1D *h40c10a10 = new TH1D("h40c10a10", "Block 40 corrected pulse times, amp>10mV;Pulse time / 0.1ns;Counts", 1000, -50., 50.);
    TH1D *h40u4a20 = new TH1D("h40u4a20","Block 40 uncorrected pulse times, amp>20mV;Pulse time / 0.25ns;Counts", 400, -50., 50.); 
  TH1D *h40c4a20 = new TH1D("h40c4a20","Block 40 corrected pulse times, amp>20mV;Pulse time / 0.25ns;Counts", 400, -50., 50.);
  TH1D *h40u10a20 = new TH1D("h40u10a20", "Block 40 uncorrected pulse times, amp>20mV;Pulse time / 0.1ns; Counts", 1000, -50., 50.);
  TH1D *h40c10a20 = new TH1D("h40c10a20", "Block 40 corrected pulse times, amp>20mV;Pulse time / 0.1ns;Counts", 1000, -50., 50.);
  TH2D *hAmpvTime = new TH2D("hAmpvTime","Pulse amplitude vs corrected time;Pulse time / 1ns;Pulse amplitude / 1mV",100,-50,50,150,0,150);
  //TH2D *hXfpVT = new TH2D("XfpVT", "Corrected pulse time vs X_{fp};X_{fp} / 1cm;Pulse time / 0.1ns", 120, -60., 60., 40, -2., 2.);
  //TH2D *hYfpVT = new TH2D("YfpVT", "Corrected pulse time vs Y_{fp};Y_{fp} / 0.5cm;Pulse time / 0.1ns", 160, -40., 40., 40, -2., 2.);
  //TH2D *hXpfpVT = new TH2D("XpfpVT", "Corrected pulse time vs X'_{fp};X'_{fp} / 1mr;Pulse time / 0.1ns", 200, -100., 100., 40, -2., 2.);
  //TH2D *hYpfpVT = new TH2D("YpfpVT", "Corrected pulse time vs Y'_{fp};Y'_{fp} / 1mr;Pulse time / 0.1ns", 120, -60., 60., 40, -2., 2.);

  gStyle->SetOptStat(0);
  gStyle->SetOptFit(1);
  
  Long64_t nentries = WF->GetEntries();
  Double_t prevEvt = 0.;
  Long64_t pulseCount = 0;
  Long64_t goodPulseCount = 0;
  //nentries = 100000;

  for (Long64_t jentry = 0; jentry < nentries; jentry++) {
    if(jentry%10000==0) cout << jentry << " of " << nentries << endl;
    //T->GetEntry(jentry);
    //if TTree
    /*if( (3013 <= run && run <= 3062) || (6874 <= run && run <= 6880) ) WF->GetEntry(idx->GetEntryNumberWithIndex(Tevt,0));
      else WF->GetEntry(idx->GetEntryNumberWithIndex(runnum,Tevt));*/
    /*if( (3013 <= run && run <= 3062) || (6874 <= run && run <= 6880) ) WF->GetEntry(idx->GetEntryNumberWithIndex(jentry,0));
      else*/ WF->GetEntry(idx->GetEntryNumberWithIndex(runnum,jentry));
    //WF->GetEntry(indexArray[jentry]);
    //cout << fixed << setprecision(1) << "Sorted[" << jentry << "] original Entry = " << indexArray[jentry] << ", WFevt = " << WFevt <<", Tevt = " << Tevt << endl;
    //if(jentry > 0 && WFevt != (prevEvt + 1.)) cout << "WRONG: " << WFevt << " != " << prevEvt + 1.0 << endl;
    //if(WFevt != Tevt) cout << "WRONG: WFevt = " << WFevt << ", Tevt = " << Tevt << endl;
    // walk blocks → accumulate an index into the flat wfampl vector
    Long64_t flatIdx = 0;
    for (size_t block = 0; block < wfnpulse->size(); ++block) {
      Int_t nPulse = (*wfnpulse)[block];
      if (nPulse>0) {
	// std::cout<<"  Block "<<block<<" → "<<nPulse<<" pulse(s):\n";
	for (Int_t p=0; p<nPulse; p++) {
	  if((*wftime)[flatIdx + p] > -100. && (*wftime)[flatIdx + p] < 100. && (*chi2)[block] > 0. && (*chi2)[block] < 50.) {
	    pulseCount++;
	    if((*wfampl)[flatIdx + p] > 10.) {	    
	      //std::cout<<"    pulse["<<p<<"] time = "<< (*wftime)[flatIdx + p] << "\tamplitude = " << (*wfampl)[flatIdx + p] << endl;
	      hRaw->Fill((*wftime)[flatIdx + p]);
	      hRawZoom->Fill((*wftime)[flatIdx + p]);
	      hCorr->Fill((*wftime)[flatIdx + p] + offset[block]);
	      hCorrZoom->Fill((*wftime)[flatIdx + p] + offset[block]);
	      hAmpvTime->Fill((*wftime)[flatIdx + p] + offset[block],(*wfampl)[flatIdx + p]);
	      if(block==40){
		h40u4a10->Fill((*wftime)[flatIdx + p]);
		h40u10a10->Fill((*wftime)[flatIdx + p]);
		h40c4a10->Fill((*wftime)[flatIdx + p] + offset[block]);
		h40c10a10->Fill((*wftime)[flatIdx + p] + offset[block]);
		if((*wfampl)[flatIdx + p] > 20.) {
		  h40u4a20->Fill((*wftime)[flatIdx + p]);
		  h40u10a20->Fill((*wftime)[flatIdx + p]);
		  h40c4a20->Fill((*wftime)[flatIdx + p] + offset[block]);
		  h40c10a20->Fill((*wftime)[flatIdx + p] + offset[block]);
		}
	      }
	      //hXfpVT->Fill(xfp,(*wftime)[flatIdx + p] + offset[block]);
	      //hYfpVT->Fill(yfp,(*wftime)[flatIdx + p] + offset[block]);
	      //hXpfpVT->Fill(xpfp*1000, (*wftime)[flatIdx + p] + offset[block]);
	      //hYpfpVT->Fill(ypfp*1000, (*wftime)[flatIdx + p] + offset[block]);
	      goodPulseCount++;
	    }
	  }
	}
      }
      flatIdx += nPulse;
    }
    prevEvt = WFevt;
  }

  Double_t goodPulseRatio = Double_t(goodPulseCount)/Double_t(pulseCount);
  
  TCanvas *cRaw = new TCanvas();
  hRaw->Draw();
  //hRaw->GetXaxis()->SetTitle("Pulse time / 1ns");
  //hRaw->GetYaxis()->SetTitle("Counts");
  TLatex *tGoodPulses = new TLatex();
  tGoodPulses->SetNDC();
  tGoodPulses->SetTextSize(0.03);
  TString label = Form("%2.2f", goodPulseRatio*100);
  label += " % of pulses over 10mV";
  tGoodPulses->DrawLatex(0.15, 0.7, label);

  TCanvas *cRawZoom = new TCanvas();
  hRawZoom->Draw();
  
  TCanvas *cCorr = new TCanvas();
  hCorr->Draw();
  //hCorr->GetXaxis()->SetTitle("Pulse time / 1ns");
  //hCorr->GetYaxis()->SetTitle("Counts");

  TCanvas *cCorrZoom = new TCanvas();
  hCorrZoom->Draw();

  TCanvas *c40u = new TCanvas();
  c40u->Divide(2,2);
  c40u->cd(1);
  h40u4a10->Draw();
  c40u->cd(2);
  h40u10a10->Draw();
  c40u->cd(3);
  h40u4a20->Draw();
  c40u->cd(4);
  h40u10a20->Draw();

  TCanvas *c40c = new TCanvas();
  c40c->Divide(2,2);
  c40c->cd(1);
  h40c4a10->Draw();
  c40c->cd(2);
  h40c10a10->Draw();
  c40c->cd(3);
  h40c4a20->Draw();
  c40c->cd(4);
  h40c10a20->Draw();

  TCanvas *cAmpvTime = new TCanvas();
  hAmpvTime->Draw("colz");
  gPad->SetLogz();

  /*TCanvas *cXfpVT = new TCanvas();
  hXfpVT->Draw("colz");
  TF1 *fitXfp = new TF1("fitXfp", "pol2(0)", -40., 40.);
  hXfpVT->Fit("fitXfp", "R");
  
  TCanvas *cYfpVT = new TCanvas();
  hYfpVT->Draw("colz");
  TF1 *fitYfp = new TF1("fitYfp", "pol2(0)", -20., 20.);
  hYfpVT->Fit("fitYfp", "R");
  
  TCanvas *cXpfpVT = new TCanvas();
  hXpfpVT->Draw("colz");
  
  TCanvas *cYpfpVT = new TCanvas();
  hYpfpVT->Draw("colz");*/
  
  cout << "goodPulseRatio:\t" << goodPulseRatio << endl;
  cout << "hRaw integral -30 to -20:\t" << hRaw->Integral(70,80) << endl;
  cout << "hRaw integral 20 to 30:\t" << hRaw->Integral(120,130) << endl;
  cout << "Raw ratios (before peak):\t" << Double_t(hRaw->Integral(10,20)/hRaw->Integral(1,10)) << "\t" << Double_t(hRaw->Integral(20,30)/hRaw->Integral(10,20)) << "\t" << Double_t(hRaw->Integral(30,40)/hRaw->Integral(20,30)) << "\t" << Double_t(hRaw->Integral(40,50)/hRaw->Integral(30,40)) << "\t" << Double_t(hRaw->Integral(50,60)/hRaw->Integral(40,50)) << "\t" << Double_t(hRaw->Integral(60,70)/hRaw->Integral(50,60)) << "\t" << Double_t(hRaw->Integral(70,80)/hRaw->Integral(60,70)) << endl;
  cout << "Raw ratio (after/before peak):\t" << Double_t(hRaw->Integral(120,130)/hRaw->Integral(70,80)) << endl;
  cout << "Raw ratios (after peak):\t" << Double_t(hRaw->Integral(130,140)/hRaw->Integral(120,130)) << "\t" << Double_t(hRaw->Integral(140,150)/hRaw->Integral(130,140)) << "\t" << Double_t(hRaw->Integral(150,160)/hRaw->Integral(140,150)) << "\t" << Double_t(hRaw->Integral(160,170)/hRaw->Integral(150,160)) << "\t" << Double_t(hRaw->Integral(170,180)/hRaw->Integral(160,170)) << "\t" << Double_t(hRaw->Integral(180,190)/hRaw->Integral(170,180)) << "\t" << Double_t(hRaw->Integral(190,200)/hRaw->Integral(180,190)) << endl;
  cout << "-----------------" << endl;
  cout << "hCorr integral -30 to -20:\t" << hCorr->Integral(70,80) << endl;
  cout << "hCorr integral 20 to 30:\t" << hCorr->Integral(120,130) << endl;
  cout << "Corr ratios (before peak):\t" << Double_t(hCorr->Integral(10,20)/hCorr->Integral(1,10)) << "\t" << Double_t(hCorr->Integral(20,30)/hCorr->Integral(10,20)) << "\t" << Double_t(hCorr->Integral(30,40)/hCorr->Integral(20,30)) << "\t" << Double_t(hCorr->Integral(40,50)/hCorr->Integral(30,40)) << "\t" << Double_t(hCorr->Integral(50,60)/hCorr->Integral(40,50)) << "\t" << Double_t(hCorr->Integral(60,70)/hCorr->Integral(50,60)) << "\t" << Double_t(hCorr->Integral(70,80)/hCorr->Integral(60,70)) << endl;
  cout << "Corr ratio (after/before peak):\t" << Double_t(hCorr->Integral(120,130)/hCorr->Integral(70,80)) << endl;
  cout << "Corr ratios (after peak):\t" << Double_t(hCorr->Integral(130,140)/hCorr->Integral(120,130)) << "\t" << Double_t(hCorr->Integral(140,150)/hCorr->Integral(130,140)) << "\t" << Double_t(hCorr->Integral(150,160)/hCorr->Integral(140,150)) << "\t" << Double_t(hCorr->Integral(160,170)/hCorr->Integral(150,160)) << "\t" << Double_t(hCorr->Integral(170,180)/hCorr->Integral(160,170)) << "\t" << Double_t(hCorr->Integral(180,190)/hCorr->Integral(170,180)) << "\t" << Double_t(hCorr->Integral(190,200)/hCorr->Integral(180,190)) << endl;
  return;
}


void test3(Int_t run = 3061, Bool_t useOffsets = 1){
  const Int_t nBlocks = 1080;
  /*TChain *chWF = new TChain("WF","");
  TString runTree = Form("/volatile/hallc/nps/mathison/ROOTfiles/WF/nps_production_%i_*_4_wf.root?#WF", run);
  chWF->Add(runTree,0);*/
  
  Double_t offset[nBlocks] = {0.};

  if(useOffsets){
    ifstream offsetfile;
    offsetfile.open(Form("NPS_Offsets/wfOffsets_%i.txt",run));
  
    for (Int_t i = 0; i < nBlocks; i++) {
      offsetfile >> offset[i];
    }

    offsetfile.close();
  }
  
  //TString runWFTree = Form("/volatile/hallc/nps/mathison/ROOTfiles/WF/nps_production_%i_*_4_wf.root?#WF",run);
  TString runWFTree = Form("/volatile/hallc/nps/kerver/ROOTfiles/WF/redo_Kin36_2/nps_production_%i_*_4_wf.root?#WF",run);

  TChain *WF = new TChain("WF","");

  Int_t nfiles = WF->Add(runWFTree,0);

  cout << "Added " << nfiles << " from run " << run << " to TChain " <<  endl;

  Double_t runnum = 0;
  Double_t WFevt = 0;
  //vector<Double_t> *amplwf = nullptr;
  //vector<Double_t> *timewf = nullptr;
  vector<Int_t> *wfnpulse = nullptr;
  vector<Double_t> *wfampl = nullptr;
  vector<Double_t> *wftime = nullptr;
  vector<Double_t> *chi2 = nullptr;

  WF->SetBranchAddress("runnum", &runnum);
  WF->SetBranchAddress("evt",&WFevt);
  //WF->SetBranchAddress("amplwf",&amplwf);
  //WF->SetBranchAddress("timewf",&timewf);
  WF->SetBranchAddress("wfnpulse",&wfnpulse);
  WF->SetBranchAddress("wfampl",&wfampl);
  WF->SetBranchAddress("wftime",&wftime);
  WF->SetBranchAddress("chi2",&chi2);

  TChainIndex *idx;
  //if( (3013 <= run && run <= 3062) || (6874 <= run && run <= 6880) ) idx = new TChainIndex(WF,"evt","0");

  /*else*/ idx = new TChainIndex(WF,"runnum","evt");
  
  WF->SetTreeIndex(idx);
  WF->GetEntry(0);
  
  /*WF->BuildIndex("runnum","evt");
  TTreeIndex *idx = dynamic_cast<TTreeIndex*> (WF->GetTreeIndex());
  Long64_t *sortedEntries = idx->GetIndex();
  Long64_t nentries = idx->GetN();*/

  /*TVirtualIndex *vIdx = WF->GetTreeIndex();
  TTreeIndex *idx = dynamic_cast<TTreeIndex *>(vIdx);
  Long64_t *indexArray = idx->GetIndex();*/

  //const Int_t maxNPulses = 5;
  TH1D *hAll = new TH1D("","",400,-50,50);
  TH1D *hCoin = new TH1D("","",400,-50,50);
  TH1I *hCoinNp = new TH1I("","",10,0,10);
  TH1D *h2 = new TH1D("","",400,-50,50);
  TH1I *h2Np = new TH1I("","",10,0,10);
  
  gStyle->SetOptStat(0);
  gStyle->SetOptFit(1);
  
  Long64_t nentries = WF->GetEntries();
  Double_t prevEvt = 0.;
  Long64_t pulseCount = 0;
  Long64_t goodPulseCount = 0;
  //nentries = 100000;
  
  for (Long64_t jentry = 0; jentry < nentries; jentry++) {
    if(jentry%10000==0) cout << jentry << " of " << nentries << endl;
    //if ( (3013 <= run && run <= 3062) || (6874 <= run && run <= 6880) ) WF->GetEntry(idx->GetEntryNumberWithIndex(jentry,0));
    /*else*/ WF->GetEntry(idx->GetEntryNumberWithIndex(runnum,jentry));
    //WF->GetEntry(indexArray[jentry]);
    //cout << fixed << setprecision(1) << "Sorted[" << jentry << "] original Entry = " << indexArray[jentry] << ", WFevt = " << WFevt <<", Tevt = " << Tevt << endl;
    if(jentry > 0 && WFevt != (prevEvt + 1.)) cout << "WRONG: " << WFevt << " != " << prevEvt + 1.0 << endl;
    // walk blocks → accumulate an index into the flat wfampl vector
    Long64_t flatIdx = 0;
    for (size_t block = 0; block < wfnpulse->size(); ++block) {
      Int_t nPulse = (*wfnpulse)[block];
      if (nPulse>0) {
	// std::cout<<"  Block "<<block<<" → "<<nPulse<<" pulse(s):\n";
	for (Int_t p=0; p<nPulse; p++) {
	  if((*wftime)[flatIdx + p] > -100. && (*wftime)[flatIdx + p] < 100. && (*chi2)[block] > 0. && (*chi2)[block] < 50.) {
	    if((*wfampl)[flatIdx + p] > 10.) {	    
	      //std::cout<<"    pulse["<<p<<"] time = "<< (*wftime)[flatIdx + p] << "\tamplitude = " << (*wfampl)[flatIdx + p] << endl;
	      Double_t corrTime = (*wftime)[flatIdx + p] + offset[block];
	      hAll->Fill(corrTime);
	      if(corrTime > -1. && corrTime < 1.){
		hCoin->Fill(corrTime);
		hCoinNp->Fill(p);
	      }
	      if(corrTime > 1. && corrTime < 7.){
		h2->Fill(corrTime);
		h2Np->Fill(p);
	      }
	    }
	  }
	}
      }
      flatIdx += nPulse;
    }
    prevEvt = WFevt;
  }

  TCanvas *cAll = new TCanvas();
  hAll->Draw();
  hCoin->Draw("same");
  hCoin->SetLineColor(kBlue);
  hCoin->SetFillColor(kBlue);
  h2->Draw("same");
  h2->SetLineColor(kRed);
  h2->SetFillColor(kRed);
  gPad->SetLogy();

  TCanvas *cNp = new TCanvas();
  hCoinNp->Draw();
  hCoinNp->SetLineColor(kBlue);
  h2Np->Draw("same");
  h2Np->SetLineColor(kRed);
  gPad->SetLogy();

  TLegend *leg = new TLegend();
  leg->AddEntry(hCoinNp,"Coin peak","lfp");
  leg->AddEntry(h2Np,"2nd peak","lfp");
  leg->Draw("same");
  
  return;
}

void test4() {
  const Int_t nBlocks = 1080;
  TChain *chWF = new TChain("WF","");
  chWF->Add("/volatile/hallc/nps/mathison/ROOTfiles/WF/nps_production_3020_0_4_wf.root?#WF",0);

  vector<Double_t> *amplwf = nullptr;
  vector<Double_t> *timewf = nullptr;

  chWF->SetBranchAddress("amplwf",&amplwf);
  chWF->SetBranchAddress("timewf",&timewf);

  Long64_t nentries = 10;

  for (Long64_t jentry = 0; jentry < nentries; jentry++) {
    chWF->GetEntry(jentry);
    for (Int_t i = 0; i < timewf->size(); i++){
      cout << i << "\t" << timewf->at(i) << "\t" << amplwf->at(i) << endl;
      }
  }

  return;
}

void readoutput(/*const char *fileName*/)
{
    // open file & get tree
    /*TFile *f2 = TFile::Open(fileName);
    if (!f2 || f2->IsZombie()) {
      std::cerr<<"ERROR: can’t open "<<fileName<<"\n";
      return;
    }
    TTree *t2 = (TTree*)f2->Get("WF");
    if (!t2) {
      std::cerr<<"ERROR: WF tree not found\n";
      f2->Close();
      return;
      }*/

  TChain *chWF = new TChain("WF","");
  TString runTree = "/volatile/hallc/nps/mathison/ROOTfiles/WF/nps_production_3020_0_4_wf.root?#WF";
  chWF->Add(runTree,0);
  

  const Int_t nBlocks = 1080;
  TH1D *h[nBlocks];
    
  // set up branches
  Double_t evtVal = 0;
  std::vector<Int_t> *wfnpulse = nullptr;
  std::vector<Double_t> *wfampl   = nullptr;
  std::vector<Double_t> *wftime = nullptr;
  
  chWF->SetBranchAddress("evt",       &evtVal);
  chWF->SetBranchAddress("wfnpulse",  &wfnpulse);
  chWF->SetBranchAddress("wfampl",    &wfampl);
  chWF->SetBranchAddress("wftime",    &wftime);
  
  for(Int_t i = 0; i < nBlocks; i++) {
    h[i] = new TH1D(Form("Block_%i",i),"",100,-100,100);
  }
  
  //TH1D *hAll = new TH1D("","",100,-100,100);
  
  Long64_t nentries = chWF->GetEntries();
  //nentries = 100000;
  for (Long64_t jentry=0; jentry<nentries; jentry++) {
    if(jentry%10000==0) cout << jentry << " of " << nentries << endl;
    chWF->GetEntry(jentry);
    // std::cout<<"Event "<<evtVal<<":\n";
    
    // walk blocks → accumulate an index into the flat wfampl vector
    Long64_t flatIdx = 0;
    for (size_t block=0; block<wfnpulse->size(); ++block) {
      Int_t nPulse = (*wfnpulse)[block];
      if (nPulse>0) {
	// std::cout<<"  Block "<<block<<" → "<<nPulse<<" pulse(s):\n";
	for (Int_t p=0; p<nPulse; p++) {
	  if((*wftime)[flatIdx + p] > -100. && (*wftime)[flatIdx + p] < 100. && (*wfampl)[flatIdx + p]>10.) {
	    //std::cout<<"    pulse["<<p<<"] time = "<< (*wftime)[flatIdx + p] << "\tamplitude = " << (*wfampl)[flatIdx + p] << endl;
	    h[block]->Fill((*wftime)[flatIdx + p]);
	    //hAll->Fill( (*wftime)[flatIdx+p]);
	  }
	}
      }
      flatIdx += nPulse;
    }
  }
  
  //hAll->Draw();
  //cout << hAll->GetEntries();
  h[735]->Draw();
    
  //f2->Close();
  
}


void checkNeighborPulse(Int_t run = 3061, Bool_t useOffsets = 1)
{
  
  const Int_t nRows = 36;
  const Int_t nColumns = 30;
  const Int_t nBlocks = 1080;
  const Int_t maxPulses = 12;
  const Double_t clusTSpreadLimit = 10.0;
  Double_t offset[nBlocks] = {0.};

  if(useOffsets){
    ifstream offsetfile;
    offsetfile.open(Form("NPS_Offsets/wfOffsets_%i.txt",run));
  
    for (Int_t i = 0; i < nBlocks; i++) {
      offsetfile >> offset[i];
    }

    offsetfile.close();
  }
  
  //TString runWFTree = Form("/volatile/hallc/nps/mathison/ROOTfiles/WF/nps_production_%i_*_4_wf.root?#WF",run);
  TString runWFTree = Form("/volatile/hallc/nps/kerver/ROOTfiles/WF/redo_Kin36_2/nps_production_%i_*_4_wf.root?#WF",run);

  TChain *chWF = new TChain("WF","");

  Int_t nfiles = chWF->Add(runWFTree,0);

  cout << "Added " << nfiles << " from run " << run << " to TChain " <<  endl;


  Double_t runnum = 0;
  Double_t WFevt = 0;
  std::vector<Int_t> *wfnpulse = nullptr;
  std::vector<Double_t> *wftime = nullptr;
  std::vector<Double_t> *wfampl = nullptr;
  std::vector<Double_t> *wfchi2 = nullptr;

  TBranch *b_runnum;
  TBranch *b_WFevt;
  TBranch *b_wfnpulse;
  TBranch *b_wfampl;
  TBranch *b_wftime;
  TBranch *b_wfchi2;

  chWF->SetBranchAddress("runnum",&runnum,&b_runnum);
  chWF->SetBranchAddress("evt",&WFevt,&b_WFevt);
  chWF->SetBranchAddress("wfnpulse",&wfnpulse,&b_wfnpulse);
  chWF->SetBranchAddress("wfampl",&wfampl,&b_wfampl);
  chWF->SetBranchAddress("wftime",&wftime,&b_wftime);
  chWF->SetBranchAddress("chi2",&wfchi2,&b_wfchi2);

  //x36_2 runs do not have runnum branch/indices
  //As of 10/16/25, now they do
  TChainIndex *idx;
  //if( (3013 <= run && run <= 3062) || (6874 <= run && run <= 6880) ) idx = new TChainIndex(chWF,"evt","0");

  /*else*/ idx = new TChainIndex(chWF,"runnum","evt");

  chWF->SetTreeIndex(idx);
  chWF->GetEntry(0);
  
  TH1D *hClusT = new TH1D("hClusT","hClusT",200,-100,100);
  TH1D *hClusTZoom = new TH1D("hClusTZoom","hClusT",400,-50,50);
  TH1D *hPulseTimeDelta = new TH1D("hPulseTimeDelta","hPulseTimeDelta",400,-50,50);

  Int_t nCoinPeak = 0;
  Int_t nCoinPeakNei = 0;
  Int_t nCoinPeakVirus = 0;
  Int_t nCoinPeakNeiVirus = 0;
  
  Int_t n2ndPeak = 0;
  Int_t n2ndPeakNei = 0;
  Int_t n2ndPeakVirus = 0;
  Int_t n2ndPeakNeiVirus = 0;
  
  Long64_t nentries = chWF->GetEntries();
  //nentries = 100000;

  for (Long64_t jentry = 0; jentry < nentries; jentry++) {
    if ((jentry%10000)==0) cout << jentry << " out of " << nentries << " entries processed."<< endl;
    //if ( (3013 <= run && run <= 3062) || (6874 <= run && run <= 6880) ) chWF->GetEntry(idx->GetEntryNumberWithIndex(jentry,0));
    /*else*/ chWF->GetEntry(idx->GetEntryNumberWithIndex(runnum,jentry));
    
    //reset event loop variables
    Int_t nBlocksHit = 0;
    vector<Double_t> blk_pulseAmp(nBlocks, -1);
    vector<Double_t> blk_pulseTime(nBlocks, -500);
    vector<Int_t> blk_nGoodPulses(nBlocks, 0);
    vector<Int_t> good_blk_id;
    vector<Double_t> good_blk_pulseAmp;
    vector<Double_t> good_blk_pulseTime;
    Int_t nClusters = 0;
    Int_t blk_hit_idx[nBlocks];
    vector<vector<Int_t>> cluster_list_blk;
    vector<vector<Double_t>> cluster_list_amp;
    vector<vector<Double_t>> cluster_list_t;
    vector<vector<Int_t>> cluster_list_idx;

    for(Int_t i = 0; i < nBlocks; i++){
      blk_hit_idx[i]=-1;
    }
    good_blk_id.clear();
    good_blk_pulseAmp.clear();
    good_blk_pulseTime.clear();
    
    Long64_t flatIdx = 0;
    for (size_t block = 0; block < wfnpulse->size(); ++block) {
      Int_t nPulse = (*wfnpulse)[block];
      if (nPulse > 0) {
	//cout << "Block " << block << " -> " << nPulse << " pulse(s)" << endl;
	for (Int_t p = 0; p < nPulse; p++) {
	  if ((*wftime)[flatIdx + p] > -100. && (*wftime)[flatIdx + p] < 100. && (*wfampl)[flatIdx + p] > 10. && (*wfchi2)[block] > 0. && (*wfchi2)[block] < 50.) {
	    //std::cout<<"    pulse["<<p<<"] time = "<< (*wftime)[flatIdx + p] << "\tamplitude = " << (*wfampl)[flatIdx + p] << endl;
	    Double_t corrTime = (*wftime)[flatIdx + p] + offset[block];
	    blk_nGoodPulses[block]++;
	    good_blk_id.push_back(block);
	    good_blk_pulseAmp.push_back((*wfampl)[flatIdx + p]);
	    good_blk_pulseTime.push_back(corrTime);
	    if(corrTime > -1. && corrTime < 1.) nCoinPeak++;
	    if(corrTime > 1. && corrTime < 7.) n2ndPeak++;
	  }
	}
      }
      flatIdx += nPulse;
    }
    
    //cout << nBlocksHit << " blocks hit in event " << jentry << endl;
    
    Int_t nGoodPulses = good_blk_id.size();
    
    Bool_t virus[nGoodPulses], bCoinPeak[nGoodPulses], b2ndPeak[nGoodPulses];
    Bool_t bCoinPeakNei[nGoodPulses], b2ndPeakNei[nGoodPulses];
    Bool_t bCoinPeakVirus[nGoodPulses], b2ndPeakVirus[nGoodPulses];
    Bool_t bCoinPeakNeiVirus[nGoodPulses], b2ndPeakNeiVirus[nGoodPulses];
    
    for(Int_t i = 0; i < nGoodPulses; i++){
      if(good_blk_pulseTime[i] > -1. && good_blk_pulseTime[i] < 1.) bCoinPeak[i] = true;
      else bCoinPeak[i] = false;
      if(good_blk_pulseTime[i] > 1. && good_blk_pulseTime[i] < 7.) b2ndPeak[i] = true;
      else b2ndPeak[i] = false;
      bCoinPeakNei[i] = false;
      b2ndPeakNei[i] = false;
      bCoinPeakVirus[i] = false;
      b2ndPeakVirus[i] = false;
      bCoinPeakNeiVirus[i] = false;
      b2ndPeakNeiVirus[i] = false;
    }
    
    for(Int_t i = 0; i < nGoodPulses; i++){
      virus[i] = true;
      
      //check pulse i against all other pulses j
      for(Int_t j = 0; j < nGoodPulses; j++){
	if (j==i) continue;
	Int_t blk_id_delta = good_blk_id[j]-good_blk_id[i];
	Bool_t neighbor = false;
	if (good_blk_id[i] == 0) {
	  if (blk_id_delta == 1 || blk_id_delta == 30 || blk_id_delta == 31) neighbor = true;
	}
	else if (good_blk_id[i] == 29) {
	  if (blk_id_delta == -1 || blk_id_delta == 29 || blk_id_delta == 30) neighbor = true;
	}
	else if (good_blk_id[i] == 1050) {
	  if (blk_id_delta == -30 || blk_id_delta == -29 || blk_id_delta == 1) neighbor = true;
	}
	else if (good_blk_id[i] == 1079) {
	  if (blk_id_delta == -31 || blk_id_delta == -30 || blk_id_delta == -1) neighbor = true;
	}
	else if (good_blk_id[i] < 30) {
	  if (blk_id_delta == -1 || blk_id_delta == 1 || blk_id_delta == 29 || blk_id_delta == 30 || blk_id_delta == 31) neighbor = true;
	}
	else if (good_blk_id[i] > 1049) {
	  if (blk_id_delta == -31 || blk_id_delta == -30 || blk_id_delta == -29 || blk_id_delta == -1 || blk_id_delta == 1) neighbor = true;
	}
	else if (good_blk_id[i]%30 == 0) {
	  if (blk_id_delta == -30 || blk_id_delta == -29 || blk_id_delta == 1 || blk_id_delta == 30 || blk_id_delta == 31) neighbor = true;
	}
	else if (good_blk_id[i]%30 == 29) {
	  if (blk_id_delta == -31 || blk_id_delta == -30 || blk_id_delta == -1 || blk_id_delta == 29 || blk_id_delta == 30) neighbor = true;
	}
	else {
	  if (blk_id_delta == -31 || blk_id_delta == -30 || blk_id_delta == -29 || blk_id_delta == -1 || blk_id_delta == 1 || blk_id_delta == 29 || blk_id_delta == 30 || blk_id_delta == 31) neighbor = true; 
	}
	
	if (neighbor) {
	  Double_t corrTimeDelta = good_blk_pulseTime[j] - good_blk_pulseTime[i];
	  if (corrTimeDelta > -clusTSpreadLimit && corrTimeDelta < clusTSpreadLimit) {
	    if (bCoinPeak[i]) bCoinPeakNei[i] = true;
	    if (b2ndPeak[i]) b2ndPeakNei[i] = true;
	    if (good_blk_pulseAmp[j] > good_blk_pulseAmp[i]){
	      virus[i] = false;
	    }
	  }
	}
      } //end loop over comparison pulse j
    }// end loop over nGoodPulses i
    
    for(Int_t i = 0; i < nGoodPulses; i++) {
      if (!virus[i]) {
	for(Int_t j = 0; j < nGoodPulses; j++){
	  if (j==i) continue;
	  if (virus[j]) {
	    Int_t blk_id_delta = good_blk_id[j]-good_blk_id[i];
	    Bool_t neighbor = false;
	    if (good_blk_id[i] == 0) {
	      if (blk_id_delta == 1 || blk_id_delta == 30 || blk_id_delta == 31) neighbor = true;
	    }
	    else if (good_blk_id[i] == 29) {
	      if (blk_id_delta == -1 || blk_id_delta == 29 || blk_id_delta == 30) neighbor = true;
	    }
	    else if (good_blk_id[i] == 1050) {
	      if (blk_id_delta == -30 || blk_id_delta == -29 || blk_id_delta == 1) neighbor = true;
	    }
	    else if (good_blk_id[i] == 1079) {
	      if (blk_id_delta == -31 || blk_id_delta == -30 || blk_id_delta == -1) neighbor = true;
	    }
	    else if (good_blk_id[i] < 30) {
	      if (blk_id_delta == -1 || blk_id_delta == 1 || blk_id_delta == 29 || blk_id_delta == 30 || blk_id_delta == 31) neighbor = true;
	    }
	    else if (good_blk_id[i] > 1049) {
	      if (blk_id_delta == -31 || blk_id_delta == -30 || blk_id_delta == -29 || blk_id_delta == -1 || blk_id_delta == 1) neighbor = true;
	    }
	    else if (good_blk_id[i]%30 == 0) {
	      if (blk_id_delta == -30 || blk_id_delta == -29 || blk_id_delta == 1 || blk_id_delta == 30 || blk_id_delta == 31) neighbor = true;
	    }
	    else if (good_blk_id[i]%30 == 29) {
	      if (blk_id_delta == -31 || blk_id_delta == -30 || blk_id_delta == -1 || blk_id_delta == 29 || blk_id_delta == 30) neighbor = true;
	    }
	    else {
	      if (blk_id_delta == -31 || blk_id_delta == -30 || blk_id_delta == -29 || blk_id_delta == -1 || blk_id_delta == 1 || blk_id_delta == 29 || blk_id_delta == 30 || blk_id_delta == 31) neighbor = true; 
	    }
	    
	    if (neighbor) {
	      if (bCoinPeak[i]) bCoinPeakNeiVirus[i] = true;
	      if (b2ndPeak[i]) {
		b2ndPeakNeiVirus[i] = true;
		hPulseTimeDelta->Fill(good_blk_pulseTime[i] - good_blk_pulseTime[j]);
	      }
	    }
	  } //end if(virus[j])
	} //end j loop
      }
      else {
	if (bCoinPeak[i] && virus[i]) bCoinPeakVirus[i] = true;
	if (b2ndPeak[i] && virus[i]) b2ndPeakVirus[i] = true;
      }
    }

    for(Int_t i = 0; i < nGoodPulses; i++) {
      if(bCoinPeak[i]) nCoinPeak++;
      if(bCoinPeakNei[i]) nCoinPeakNei++;
      if(bCoinPeakVirus[i]) nCoinPeakVirus++;
      if(bCoinPeakNeiVirus[i]) nCoinPeakNeiVirus++;

      if(b2ndPeak[i]) n2ndPeak++;
      if(b2ndPeakNei[i]) n2ndPeakNei++;
      if(b2ndPeakVirus[i]) n2ndPeakVirus++;
      if(b2ndPeakNeiVirus[i]) n2ndPeakNeiVirus++;
    }
    
  }// end event loop
    
  TCanvas *cPulseTimeDelta = new TCanvas();
  hPulseTimeDelta->Draw();
    
  Double_t rCoinPeakNei = Double_t(nCoinPeakNei)/Double_t(nCoinPeak);
  Double_t rCoinPeakVirus = Double_t(nCoinPeakVirus)/Double_t(nCoinPeak);
  Double_t rCoinPeakNeiVirus = Double_t(nCoinPeakNeiVirus)/Double_t(nCoinPeak);
  
  Double_t r2ndPeakNei = Double_t(n2ndPeakNei)/Double_t(n2ndPeak);
  Double_t r2ndPeakVirus = Double_t(n2ndPeakVirus)/Double_t(n2ndPeak);
  Double_t r2ndPeakNeiVirus = Double_t(n2ndPeakNeiVirus)/Double_t(n2ndPeak);

  cout << nCoinPeakNei << "\t" << nCoinPeakVirus << "\t" << nCoinPeakNeiVirus << "\t" << nCoinPeak << endl;
  cout << rCoinPeakNei << "\t" << rCoinPeakVirus << "\t" << rCoinPeakNeiVirus << endl;
  cout << n2ndPeakNei << "\t" << n2ndPeakVirus << "\t" << n2ndPeakNeiVirus << "\t" << n2ndPeak << endl;
  cout << r2ndPeakNei << "\t" << r2ndPeakVirus << "\t" << r2ndPeakNeiVirus << endl;
  
  return;
}

void TimeClustering(Int_t run = 3020, Bool_t useOffsets = 0)
{

  ifstream file;
  vector<Int_t> runlist;

  /*file.open("wfOffset_runlist.txt");

  while (file.is_open()) {
    file >> run;
    runlist.push_back(run);
    cout << "Added run " << run << " to run list." << endl;
    if(file.eof()) break;
  }
  runlist.pop_back();
  file.close();*/

  TString runTree;
  TChain *ch = new TChain("WF","");
  TChain *chWF = new TChain("WF","");
  Int_t nfiles;

  //runTree = Form("/volatile/hallc/nps/kerver/ROOTfiles/WF/Kin60_4b_Kin60_2/nps_production_%i_*_4_wf.root?#WF",run);
  //runTree = Form("/cache/hallc/c-nps/users/kerver/WF/Kin60_4b_Kin60_2/nps_production_%i_*_4_wf.root?#WF",run);
  runTree = Form("/cache/hallc/c-nps/analysis/pass2/WF/nps_production_%i_*_wf.root?#WF",run);
  //if( (3013 <= run && run <= 3062) || (6874 <= run && run <= 6880) ) {
    //runTree = Form("/volatile/hallc/nps/kerver/ROOTfiles/WF/redo_Kin36_2/nps_production_%i_*_4_wf.root?#WF", run);
    //runTree = Form("/volatile/hallc/nps/kerver/ROOTfiles/WF/%i/nps_production_%i_*_4_wf.root?#WF", run, run);
  //}
  nfiles = ch->Add(runTree,0);

  for(Int_t i = 0; i < nfiles; i++){
    //runTree = Form("/volatile/hallc/nps/kerver/ROOTfiles/WF/Kin60_4b_Kin60_2/nps_production_%i_%i_4_wf.root?#WF",run,i);
    //runTree = Form("/cache/hallc/c-nps/users/kerver/WF/Kin60_4b_Kin60_2/nps_production_%i_%i_4_wf.root?#WF", run, i);
    runTree = Form("/cache/hallc/c-nps/analysis/pass2/WF/nps_production_%i_%i_wf.root?#WF",run,i);
    //if( (3013 <= run && run <= 3062) || (6874 <= run && run <= 6880) ) {
      //runTree = Form("/volatile/hallc/nps/kerver/ROOTfiles/WF/redo_Kin36_2/nps_production_%i_%i_4_wf.root?#WF", run, i);
      //runTree = Form("/volatile/hallc/nps/kerver/ROOTfiles/WF/%i/nps_production_%i_%i_4_wf.root?#WF", run, run, i);
    //}
    chWF->Add(runTree,0);
    cout << "Added " << runTree << " to TChain." << endl;
  }
  
  //cout << "Added " << nfiles << " files from run " << run << " to TChain." << endl;

  /*for (vector<Int_t>::iterator runlistIt = runlist.begin(); runlistIt != runlist.end(); ++runlistIt){
    //runTree = Form("/cache/hallc/c-nps/users/kerver/WF/Kin60_4b_Kin60_2/nps_production_%i_*_4_wf.root?#WF", *runlistIt);
    runTree = Form("/cache/hallc/c-nps/users/kerver/WF/Kin60_4b_Kin60_2/nps_production_%i_*_4_wf.root?#WF",run);
    nfiles = chWF->Add(runTree,0);
    cout << "Added " << nfiles << " files from run " << *runlistIt << " to TChain." << endl;
    }*/
  
  /*TString filename = "/volatile/hallc/nps/wassim/ROOTfiles/Waveform/ALL_KIN_5samp/nps_wf_production_3013_0.root";
    TFile *f = new TFile(filename);
    TTree *tree;
    f->GetObject("T",tree);*/
  
  //adapted (and simplified) from clustering algorithm in NPSlib/src/THcNPSCalorimeter.cxx
  const Int_t nRows = 36;
  const Int_t nColumns = 30;
  const Int_t nBlocks = 1080;
  const Int_t maxPulses = 12;
  const Double_t clusTSpreadLimit = 5.0;

  ifstream offsetfile;
  Double_t offset[nBlocks] = {0.};

  TString offsetfilename = "NPS_Offsets/wfOffsets_60_4b.txt";
    //Form("NPS_Offsets/wfOffsets_%i_20mV.txt",run);

  if(useOffsets){
    offsetfile.open(offsetfilename);
    //offsetfile.open("NPS_Offsets/wfOffsets_test.txt");
    //offsetfile.open("NPS_Offsets/wfOffsets_4253.txt");
    //offsetfile.open("NPS_Offsets/wfOffsets_ps4.txt");
    //offsetfile.open("NPS_Offsets/raw/Offsets_4456_raw.txt");
    //offsetfile.open("NPS_Offsets/processed/Offsets_4456.txt");

    cout << "Opening offset file " << offsetfilename << endl;
    
    for (Int_t i = 0; i < nBlocks; i++){
      offsetfile >> offset[i];
    }
    offsetfile.close();
  }

  Double_t runnum = 0;
  Double_t WFevt = 0;
  std::vector<Int_t> *wfnpulse = nullptr;
  std::vector<Double_t> *wftime = nullptr;
  std::vector<Double_t> *wfampl = nullptr;
  std::vector<Double_t> *wfchi2 = nullptr;

  TBranch *b_runnum;
  TBranch *b_WFevt;
  TBranch *b_wfnpulse;
  TBranch *b_wfampl;
  TBranch *b_wftime;
  TBranch *b_wfchi2;

  chWF->SetBranchAddress("runnum",&runnum,&b_runnum);
  chWF->SetBranchAddress("evt",&WFevt,&b_WFevt);
  chWF->SetBranchAddress("wfnpulse",&wfnpulse,&b_wfnpulse);
  chWF->SetBranchAddress("wfampl",&wfampl,&b_wfampl);
  chWF->SetBranchAddress("wftime",&wftime,&b_wftime);
  chWF->SetBranchAddress("chi2",&wfchi2,&b_wfchi2);

  //x36_2 runs do not have runnum branch/indices
  //As of 10/16/25, now they do
  TChainIndex *idx;
  /*if( (3013 <= run && run <= 3062) || (6874 <= run && run <= 6880) ) idx = new TChainIndex(chWF,"evt","0");

    else*/ idx = new TChainIndex(chWF,"runnum","evt");

  chWF->SetTreeIndex(idx);
  chWF->GetEntry(0);
  
  TH1D *hClusT = new TH1D("hClusT",Form("Run %i hClusT",run),200,-100,100);
  TH1D *hClusTZoom = new TH1D("hClusTZoom",Form("Run %i hClusT",run),400,-50,50);
  TH1D *hClusTGood = new TH1D("hClusTGood",Form("Run %i Cluster times, size > 1, total amp > 70mV",run),200,-100.,100.);
  TH1D *hClusTGoodZoom = new TH1D("hClusTGoodZoom",Form("Run %i Cluster times, size > 1, total amp > 70mV",run),400,-50.,50);
  TH1I *hClusSize = new TH1I("hClusSize",Form("Run %i hClusSize",run),20,0,20);
  TH2D *hClusSizevClusT = new TH2D("hClusSizevClusT",Form("Run %i Cluster size vs cluster time",run),100,-50,50,20,0,20);
  TH2D *hClusSizevClusTGood = new TH2D("hClusSizevClusTGood",Form("Run %i Cluster size vs cluster time, size > 1, total amp > 70mV",run),100,-50,50,20,0,20);
  TH2D *hClusSizevPulseT = new TH2D("hClusSizevPulseT",Form("Run %i Cluster size vs pulse time",run),100,-50,50,20,0,20);
  TH2D *hPulseAmpvPulseT = new TH2D("hPulseAmpvPulseT",Form("Run %i Pulse ampliltude vs pulse time",run),100,-50,50,150,0,150);
  TH2D *hPulseAmpvPulseTGood = new TH2D("hPulseAmpvPulseTGood",Form("Run %i Pulse amplitude vs pulse time, cluster size > 1",run),100,-50,50,150,0,150);

  Long64_t nentries = chWF->GetEntries();
  //nentries = 1000;
  
  for (Long64_t jentry = 0; jentry < nentries; jentry++) {
    if ((jentry%10000)==0) cout << jentry << " out of " << nentries << " entries processed."<< endl;
    //cout << "Event " << jentry << endl;
    /*if ( (3013 <= run && run <= 3062) || (6874 <= run && run <= 6880) ) chWF->GetEntry(idx->GetEntryNumberWithIndex(jentry,0));
      else*/ chWF->GetEntry(idx->GetEntryNumberWithIndex(runnum,jentry));
    
    //reset event loop variables
    Int_t nBlocksHit = 0;
    vector<Double_t> blk_pulseAmp(nBlocks, -1);
    vector<Double_t> blk_pulseTime(nBlocks, -500);
    vector<Int_t> blk_nGoodPulses(nBlocks, 0);
    vector<Int_t> good_blk_id;
    vector<Double_t> good_blk_pulseAmp;
    vector<Double_t> good_blk_pulseTime;
    Int_t nClusters = 0;
    Int_t blk_hit_idx[nBlocks];
    vector<vector<Int_t>> cluster_list_blk;
    vector<vector<Double_t>> cluster_list_amp;
    vector<vector<Double_t>> cluster_list_t;
    vector<vector<Int_t>> cluster_list_idx;

    for(Int_t i = 0; i < nBlocks; i++){
      blk_hit_idx[i]=-1;
    }
    good_blk_id.clear();
    good_blk_pulseAmp.clear();
    good_blk_pulseTime.clear();
    cluster_list_blk.clear();
    cluster_list_amp.clear();
    cluster_list_t.clear();
    cluster_list_idx.clear();
    
    Long64_t flatIdx = 0;
    for (size_t block = 0; block < wfnpulse->size(); ++block) {
      Int_t nPulse = (*wfnpulse)[block];
      if (nPulse > 0) {
	//cout << "Block " << block << " -> " << nPulse << " pulse(s)" << endl;
	for (Int_t p = 0; p < nPulse; p++) {
	  if ((*wftime)[flatIdx + p] > -100. && (*wftime)[flatIdx + p] < 100. && (*wfampl)[flatIdx + p] > 10. && (*wfchi2)[block] > 0. && (*wfchi2)[block] < 50.) {
	    //std::cout<<"    pulse["<<p<<"] time = "<< (*wftime)[flatIdx + p] << "\tamplitude = " << (*wfampl)[flatIdx + p] << endl;
	    blk_nGoodPulses[block]++;
	    good_blk_id.push_back(block);
	    good_blk_pulseAmp.push_back((*wfampl)[flatIdx + p]);
	    good_blk_pulseTime.push_back((*wftime)[flatIdx + p] + offset[block]);
	  }
	}
      }
      flatIdx += nPulse;
    }

    /*for (Int_t i = 0; i < nBlocks; i++) {
      blk_pulseAmp[i] = amplwf[i];
      blk_pulseTime[i] = timewf[i] + offset[i];
      //blk_pulseAmp[i] = wfampl[i][0];
      //blk_pulseTime[i] = wftime[i][0] + offset[i] - corr_time_HMS;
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
    }*/

    //cout << nBlocksHit << " blocks hit in event " << jentry << endl;

    Int_t nGoodPulses = good_blk_id.size();
    
    Bool_t virus[nGoodPulses], virustmp[nGoodPulses], ill[nGoodPulses];

    for(Int_t i = 0; i < nGoodPulses; i++){
      ill[i] = false;
      virus[i] = true;
      virustmp[i] = true;

      //check pulse i against all other pulses j
      for(Int_t j = 0; j < nGoodPulses; j++){
	if (j==i) continue;
	Int_t blk_id_delta = good_blk_id[j]-good_blk_id[i];
	Bool_t neighbor = false;
	if (good_blk_id[i] == 0) {
	  if (blk_id_delta == 1 || blk_id_delta == 30 || blk_id_delta == 31) neighbor = true;
	}
	else if (good_blk_id[i] == 29) {
	  if (blk_id_delta == -1 || blk_id_delta == 29 || blk_id_delta == 30) neighbor = true;
	}
	else if (good_blk_id[i] == 1050) {
	  if (blk_id_delta == -30 || blk_id_delta == -29 || blk_id_delta == 1) neighbor = true;
	}
	else if (good_blk_id[i] == 1079) {
	  if (blk_id_delta == -31 || blk_id_delta == -30 || blk_id_delta == -1) neighbor = true;
	}
	else if (good_blk_id[i] < 30) {
	  if (blk_id_delta == -1 || blk_id_delta == 1 || blk_id_delta == 29 || blk_id_delta == 30 || blk_id_delta == 31) neighbor = true;
	}
	else if (good_blk_id[i] > 1049) {
	  if (blk_id_delta == -31 || blk_id_delta == -30 || blk_id_delta == -29 || blk_id_delta == -1 || blk_id_delta == 1) neighbor = true;
	}
	else if (good_blk_id[i]%30 == 0) {
	  if (blk_id_delta == -30 || blk_id_delta == -29 || blk_id_delta == 1 || blk_id_delta == 30 || blk_id_delta == 31) neighbor = true;
	}
	else if (good_blk_id[i]%30 == 29) {
	  if (blk_id_delta == -31 || blk_id_delta == -30 || blk_id_delta == -1 || blk_id_delta == 29 || blk_id_delta == 30) neighbor = true;
	}
	else {
	  if (blk_id_delta == -31 || blk_id_delta == -30 || blk_id_delta == -29 || blk_id_delta == -1 || blk_id_delta == 1 || blk_id_delta == 29 || blk_id_delta == 30 || blk_id_delta == 31) neighbor = true; 
	}
	//cout << "Block i: " << good_blk_id[i] << "\tBlock j: " << good_blk_id[j] << "\tNeighbors? " << neighbor << endl;

	if (neighbor) {
	  //cout << "Neighbor found! Time difference b/w pulses: " << abs(good_blk_pulseTime[j]-good_blk_pulseTime[i]) << endl;
	  if ( (good_blk_pulseTime[j] - good_blk_pulseTime[i]) > -clusTSpreadLimit && (good_blk_pulseTime[j] - good_blk_pulseTime[i]) < clusTSpreadLimit) {
	    //cout << "Neighbor found in time limit!" << endl;
	    if (good_blk_pulseAmp[j] > good_blk_pulseAmp[i]){
	      virus[i] = false;
	      virustmp[i] = false;
	    }
	  }
	}
      } //end loop over comparison pulse j
      
      //check neighbor blocks. i -> current block, j -> neighbors of i.
      /*for(Int_t j = 0; j < 8; j++){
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
	if (blk_nGoodPulses[ good_blk_id[i]+blk_id_delta ] > 0) {
	  if (blk_pulseAmp [ good_blk_id[i]+blk_id_delta ] > good_blk_pulseAmp[i]) {
	    virus[i] = false;
	    virustmp[i] = false;
	  }	  
	}
      }*/ //end loop over neighbors j

      if (virus[i]==true) {
	//cout << "Virus found! Block: " << good_blk_id[i] << "\tTime: " << good_blk_pulseTime[i] << "\tAmp: " << good_blk_pulseAmp[i] << endl;
	nClusters++;
      }
    }// end loop over nGoodPulses i

    //arrays for contamination phase
    Float_t pAmp[nGoodPulses], pAmptmp[nGoodPulses];
    Float_t pAmpnei[8] = {0.};
    Float_t pAmpvirus[nClusters];
    Int_t nVirus = 0;

    //identify viruses
    for(Int_t i = 0; i < nGoodPulses; i++){
      if(virus[i]==true){
	pAmpvirus[nVirus] = good_blk_pulseAmp[i];
	nVirus++;
      }
    }

    //assign default values for all pulses    
    for(Int_t i = 0; i < nGoodPulses; i++){
      pAmptmp[i] = -1.;
      pAmp[i] = good_blk_pulseAmp[i];
      if(virus[i]) {
	ill[i] = true;
	pAmptmp[i] = good_blk_pulseAmp[i];
      }
    }

    Int_t safe=0, nbfine=1, virus_blk=-2;
    while(nbfine > 0 && safe < 15){
      safe++;
      for(Int_t i=0; i < nGoodPulses; i++){
	if(!ill[i]){
	  Float_t max=0.;
	  Int_t nei[8];
	  Int_t neiIdx = -1;
	  for(Int_t j = 0; j < nGoodPulses; j++){
	    if (j==i) continue;
	    Int_t blk_id_delta = good_blk_id[j]-good_blk_id[i];
	    Bool_t neighbor = false;
	    if (good_blk_id[i] == 0) {
	      if (blk_id_delta == 1 || blk_id_delta == 30 || blk_id_delta == 31) neighbor = true;
	    }
	    else if (good_blk_id[i] == 29) {
	      if (blk_id_delta == -1 || blk_id_delta == 29 || blk_id_delta == 30) neighbor = true;
	    }
	    else if (good_blk_id[i] == 1050) {
	      if (blk_id_delta == -30 || blk_id_delta == -29 || blk_id_delta == 1) neighbor = true;
	    }
	    else if (good_blk_id[i] == 1079) {
	      if (blk_id_delta == -31 || blk_id_delta == -30 || blk_id_delta == -1) neighbor = true;
	    }
	    else if (good_blk_id[i] < 30) {
	      if (blk_id_delta == -1 || blk_id_delta == 1 || blk_id_delta == 29 || blk_id_delta == 30 || blk_id_delta == 31) neighbor = true;
	    }
	    else if (good_blk_id[i] > 1049) {
	      if (blk_id_delta == -31 || blk_id_delta == -30 || blk_id_delta == -29 || blk_id_delta == -1 || blk_id_delta == 1) neighbor = true;
	    }
	    else if (good_blk_id[i]%30 == 0) {
	      if (blk_id_delta == -30 || blk_id_delta == -29 || blk_id_delta == 1 || blk_id_delta == 30 || blk_id_delta == 31) neighbor = true;
	    }
	    else if (good_blk_id[i]%30 == 29) {
	      if (blk_id_delta == -31 || blk_id_delta == -30 || blk_id_delta == -1 || blk_id_delta == 29 || blk_id_delta == 30) neighbor = true;
	    }
	    else {
	      if (blk_id_delta == -31 || blk_id_delta == -30 || blk_id_delta == -29 || blk_id_delta == -1 || blk_id_delta == 1 || blk_id_delta == 29 || blk_id_delta == 30 || blk_id_delta == 31) neighbor = true; 
	    }
	  
	  /*for(Int_t j=0; j<8; j++){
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
	      }*/

	    if (neighbor) {
	      if ( (good_blk_pulseTime[j] - good_blk_pulseTime[i]) > -clusTSpreadLimit && (good_blk_pulseTime[j] - good_blk_pulseTime[i]) < clusTSpreadLimit) {
		//if(blk_hit_idx[ good_blk_id[i]+blk_id_delta ] != -1 && (blk_pulseTime[ good_blk_id[i]+blk_id_delta ] - blk_pulseTime[ good_blk_id[i] ]) > -clusTSpreadLimit && (blk_pulseTime[ good_blk_id[i]+blk_id_delta ] - blk_pulseTime[ good_blk_id[i] ]) < clusTSpreadLimit) {
		if (blk_id_delta == 29) neiIdx = 0;
		if (blk_id_delta == 30) neiIdx = 1;
		if (blk_id_delta == 31) neiIdx = 2;
		if (blk_id_delta == -1) neiIdx = 3;
		if (blk_id_delta == 1) neiIdx = 4;
		if (blk_id_delta == -31) neiIdx = 5;
		if (blk_id_delta == -30) neiIdx = 6;
		if (blk_id_delta == -29) neiIdx = 7;
		pAmpnei[neiIdx] = pAmp[j];
	      }
	      //else pAmpnei[j] = 0.;
	      nei[neiIdx] = j;
	    }
	  }//end loop over comparison pulses j

	  //get neighbor block with highest pAmp
	  for(Int_t k=0; k<8; k++){
	    if(pAmpnei[k]>=max){
	      max = pAmpnei[k];
	      virus_blk = nei[k];
	    }
	  }

	  //Set temp pAmp to highest pAmp of neighbors
	  pAmptmp[i] = max;
	  //check if the corresponding neighbor block was previously tagged as a virus. If it was tag the ith block as contaminated/ill
	  if(virus[virus_blk]){
	    ill[i] = true;
	    virustmp[i] = true;
	  }
	  
	}//end (!ill[i]) check
      }//end loop over good pulses i

      //update arrays for next iteration
      for(Int_t i=0; i<nGoodPulses; i++){
	virus[i] = virustmp[i]; //update virus flags
	if(pAmptmp[i]!=-1) pAmp[i] = pAmptmp[i]; //update pulse Amps
      }

      //Test for remaining ill blocks
      nbfine=0;
      //If a block is not ill, continue iteration until all blocks contaminated
      for(Int_t i=0; i<nGoodPulses; i++){
	if(!ill[i]) nbfine++;
      }
    }//end iterative contamination loop

    //for(Int_t i=0; i<nBlocksHit; i++){
    //Using list of blocks with hits
    vector<Int_t> HitSet = good_blk_id;
    vector<Double_t> HitSetAmp = good_blk_pulseAmp;
    vector<Double_t> HitSetTime = good_blk_pulseTime;
    vector<Int_t> HitSetIdx;

    for (Int_t i = 0; i < nGoodPulses; i++) {
      HitSetIdx.push_back(i);
    }
    
    while (HitSet.size() != 0){
      vector<Int_t> cluster_blk;
      vector<Double_t> cluster_amp;
      vector<Double_t> cluster_t;
      vector<Int_t> cluster_idx;

      cluster_blk.clear();
      cluster_amp.clear();
      cluster_t.clear();
      cluster_idx.clear();

      vector<Int_t>::iterator it = HitSet.end(); //get last block in hit list
      vector<Double_t>::iterator itAmp = HitSetAmp.end(); //get corresponding pulse amp
      vector<Double_t>::iterator itTime = HitSetTime.end(); //and pulse time
      vector<Int_t>::iterator itIdx = HitSetIdx.end();
      cluster_blk.push_back(*(--it)); //add it to list of cluster blocks
      cluster_amp.push_back(*(--itAmp)); //ditto for pulse amp 
      cluster_t.push_back(*(--itTime));  //and time
      cluster_idx.push_back(*(--itIdx));
      HitSet.erase(it); //remove it from list of hit blocks (to keep track of which hits have been added to cluster)
      HitSetAmp.erase(itAmp); //and remove the pulse amp
      HitSetTime.erase(itTime); //and time
      HitSetIdx.erase(itIdx);

      bool clustered = true;

      while (clustered) {
	clustered = false;

	//Iterate over unclustered hits
	for (vector<Int_t>::iterator i=HitSetIdx.begin(); i!=HitSetIdx.end(); ++i) {
	  Int_t ielem = std::distance(HitSetIdx.begin(),i);
	  //Iterate over clustered hits
	  for (vector<Int_t>::iterator j=cluster_idx.begin(); j!=cluster_idx.end(); ++j) {
	    if(pAmp[*i] == pAmp[*j] && (good_blk_pulseTime[*i] - good_blk_pulseTime[*j]) > -clusTSpreadLimit && (good_blk_pulseTime[*i] - good_blk_pulseTime[*j]) < clusTSpreadLimit){
	      cluster_blk.push_back(HitSet[ielem]); //if hit i neighbors a hit in cluster
	      cluster_amp.push_back(HitSetAmp[ielem]);
	      cluster_t.push_back(HitSetTime[ielem]);
	      cluster_idx.push_back(*i);
	      HitSet.erase(HitSet.begin()+ielem);        //and hits are within time window, move
	      HitSetAmp.erase(HitSetAmp.begin()+ielem);
	      HitSetTime.erase(HitSetTime.begin()+ielem);
	      HitSetIdx.erase(i);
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
      cluster_list_idx.push_back(cluster_idx);

    }// while (HitSet.size()!=0)

    //Int_t nClust = cluster_list_blk.size();

    //calculate cluster times for all clusters in event
    //nominally energy-weighted average. Energy calibration has not been done, so pulse amplitude is serving as analogue for energy. Not accurate but it's what I have right now 5/11/25
    //Loop over clusters
    for (vector<vector<Int_t>>::iterator it = cluster_list_idx.begin(); it != cluster_list_idx.end(); ++it) {
      vector<Int_t> cluster = *it;
      Double_t ClusE = 0.;
      Double_t ClusT = 0.;
      Int_t ClusSize = cluster.size();
      //Loop over hits in clusters
      for (vector<Int_t>::iterator itt = cluster.begin(); itt != cluster.end(); ++itt) {
	//ClusE += ener[*itt];
	//ClusT += ener[*itt] * blk_pulseTime[*itt];
	ClusE += good_blk_pulseAmp[*itt];
	ClusT += (good_blk_pulseAmp[*itt] * good_blk_pulseTime[*itt]);
	
	hClusSizevPulseT->Fill(good_blk_pulseTime[*itt],ClusSize);
	hPulseAmpvPulseT->Fill(good_blk_pulseTime[*itt],good_blk_pulseAmp[*itt]);
	if(ClusSize>1) hPulseAmpvPulseTGood->Fill(good_blk_pulseTime[*itt],good_blk_pulseAmp[*itt]);
      }
      if(ClusE > 0.) ClusT = ClusT/ClusE;
      else ClusT = -500.;

      //cout << "Cluster energy: " << ClusE << "\tCluster time: " << ClusT << endl;
      
      hClusT->Fill(ClusT);
      hClusTZoom->Fill(ClusT);
      hClusSize->Fill(ClusSize);
      hClusSizevClusT->Fill(ClusT,ClusSize);
      if (ClusSize > 1 && ClusE > 70.) { //NPS calib coeff ~ 0.014 GeV/mV
	hClusTGood->Fill(ClusT);         //1 GeV cluster/0.014 GeV/mV ~= 70mV
	hClusTGoodZoom->Fill(ClusT);
	hClusSizevClusTGood->Fill(ClusT,ClusSize);
      }
    } //cluster loop
    
  } //event loop

  TCanvas *c = new TCanvas();
  hClusT->Draw();
  hClusT->GetXaxis()->SetTitle("Cluster time / 1ns");
  hClusT->GetYaxis()->SetTitle("Counts");

  TCanvas *cZoom = new TCanvas();
  hClusTZoom->Draw();
  hClusTZoom->GetXaxis()->SetTitle("Cluster time / 0.25ns");
  hClusTZoom->GetYaxis()->SetTitle("Counts");

  Double_t maxbin = hClusTZoom->GetMaximumBin();
  Double_t mean = hClusTZoom->GetXaxis()->GetBinCenter(maxbin);
  Double_t maxval = hClusTZoom->GetMaximum();
  
  TF1 *fit1 = new TF1("fit1", "gaus(0)+[3]+[4]*(exp(-0.5*(pow((x-[5])/[6],2)))+exp(-0.5*(pow((x-[5]-2)/[6],2)))+exp(-0.5*(pow((x-[5]-4)/[6],2)))+exp(-0.5*(pow((x-[5]-6)/[6],2)))+exp(-0.5*(pow((x-[5]-8)/[6],2)))+exp(-0.5*(pow((x-[5]+2)/[6],2)))+exp(-0.5*(pow((x-[5]+4)/[6],2)))+exp(-0.5*(pow((x-[5]+6)/[6],2)))+exp(-0.5*(pow((x-[5]+8)/[6],2))))", mean - 9.0, mean + 9.0);

  fit1->SetParameters(maxval, mean, 2., hClusTZoom->GetEntries()/100., maxval/10., 0., 2.);
  fit1->SetParLimits(0, 0., maxval);
  fit1->SetParLimits(1, -10., 10.);
  fit1->SetParLimits(2, 0., 10.);
  fit1->SetParLimits(3, 0., maxval/2.);
  fit1->SetParLimits(4, 0., maxval/2.);
  fit1->SetParLimits(5, -3., 3.);
  fit1->SetParLimits(6, 0., 10.);
  hClusTZoom->Fit("fit1","RQ0B");


  mean = fit1->GetParameter(1);
  Double_t stddev = fit1->GetParameter(2);
  Double_t background = fit1->GetParameter(3);

  TF1 *fit2 = new TF1("fit2", "gaus(0)+[3]+[4]*(exp(-0.5*(pow((x-[5])/[6],2)))+exp(-0.5*(pow((x-[5]-2)/[6],2)))+exp(-0.5*(pow((x-[5]-4)/[6],2)))+exp(-0.5*(pow((x-[5]-6)/[6],2)))+exp(-0.5*(pow((x-[5]-8)/[6],2)))+exp(-0.5*(pow((x-[5]+2)/[6],2)))+exp(-0.5*(pow((x-[5]+4)/[6],2)))+exp(-0.5*(pow((x-[5]+6)/[6],2)))+exp(-0.5*(pow((x-[5]+8)/[6],2))))", mean - 9.0, mean + 9.0);
  fit2->SetParameters(maxval-background, mean, stddev, background, background, mean, stddev);
  fit2->SetParLimits(0, 0., maxval);
  fit2->SetParLimits(1, -10., 10.);
  fit2->SetParLimits(2, 0., 10.);
  fit2->SetParLimits(3, 0., maxval/2.);
  fit2->SetParLimits(4, 0., maxval/2.);
  fit2->SetParLimits(5, -3., 3.);
  fit2->SetParLimits(6, 0., 10.);
  hClusTZoom->Fit("fit2", "RB");

  TCanvas *cGood = new TCanvas();
  hClusTGood->Draw();
  hClusTGood->GetXaxis()->SetTitle("Cluster time / 1ns");
  hClusTGood->GetYaxis()->SetTitle("Counts");

  TCanvas *cGoodZoom = new TCanvas();
  hClusTGoodZoom->Draw();
  hClusTGoodZoom->GetXaxis()->SetTitle("Cluster time / 0.25ns");
  hClusTGoodZoom->GetYaxis()->SetTitle("Counts");
  
  maxbin = hClusTGoodZoom->GetMaximumBin();
  mean = hClusTGoodZoom->GetXaxis()->GetBinCenter(maxbin);
  maxval = hClusTGoodZoom->GetMaximum();
  
  TF1 *fit3 = new TF1("fit3", "gaus(0)+[3]+[4]*(exp(-0.5*(pow((x-[5])/[6],2)))+exp(-0.5*(pow((x-[5]-2)/[6],2)))+exp(-0.5*(pow((x-[5]-4)/[6],2)))+exp(-0.5*(pow((x-[5]-6)/[6],2)))+exp(-0.5*(pow((x-[5]-8)/[6],2)))+exp(-0.5*(pow((x-[5]+2)/[6],2)))+exp(-0.5*(pow((x-[5]+4)/[6],2)))+exp(-0.5*(pow((x-[5]+6)/[6],2)))+exp(-0.5*(pow((x-[5]+8)/[6],2))))", mean - 9.0, mean + 9.0);
  fit3->SetParameters(maxval, mean, 2., hClusTGoodZoom->GetEntries()/100., maxval/10., 0., 2.);
  fit3->SetParLimits(0, 0., maxval);
  fit3->SetParLimits(1, -10., 10.);
  fit3->SetParLimits(2, 0., 10.);
  fit3->SetParLimits(3, 0., maxval/2.);
  fit3->SetParLimits(4, 0., maxval/2.);
  fit3->SetParLimits(5, -5., 5.);
  fit3->SetParLimits(6, 0., 10.);
  hClusTGoodZoom->Fit("fit3","RQ0B");


  mean = fit3->GetParameter(1);
  stddev = fit3->GetParameter(2);
  background = fit3->GetParameter(3);

  TF1 *fit4 = new TF1("fit4", "gaus(0)+[3]+[4]*(exp(-0.5*(pow((x-[5])/[6],2)))+exp(-0.5*(pow((x-[5]-2)/[6],2)))+exp(-0.5*(pow((x-[5]-4)/[6],2)))+exp(-0.5*(pow((x-[5]-6)/[6],2)))+exp(-0.5*(pow((x-[5]-8)/[6],2)))+exp(-0.5*(pow((x-[5]+2)/[6],2)))+exp(-0.5*(pow((x-[5]+4)/[6],2)))+exp(-0.5*(pow((x-[5]+6)/[6],2)))+exp(-0.5*(pow((x-[5]+8)/[6],2))))", mean - 9.0, mean + 9.0);
  fit4->SetParameters(maxval-background, mean, stddev, background, background, mean, stddev);
  fit4->SetParLimits(0, 0., maxval);
  fit4->SetParLimits(1, -10., 10.);
  fit4->SetParLimits(2, 0., 10.);
  fit4->SetParLimits(3, 0., maxval/2.);
  fit4->SetParLimits(4, 0., maxval/2.);
  fit4->SetParLimits(5, -10., 10.);
  fit4->SetParLimits(6, 0., 10.);
  hClusTGoodZoom->Fit("fit4", "RB");
  
  TCanvas *cSize = new TCanvas();
  hClusSize->Draw();
  hClusSize->GetXaxis()->SetTitle("Number of pulses in cluster");
  hClusSize->GetYaxis()->SetTitle("Counts");
  gPad->SetLogy();

  TCanvas *cClusSizevClusT = new TCanvas();
  hClusSizevClusT->Draw("colz");
  hClusSizevClusT->GetXaxis()->SetTitle("Cluster time / 1ns");
  hClusSizevClusT->GetYaxis()->SetTitle("Cluster size");
  gPad->SetLogz();

  TCanvas *cClusSizevClusTGood = new TCanvas();
  hClusSizevClusTGood->Draw("colz");
  hClusSizevClusTGood->GetXaxis()->SetTitle("Cluster time / 1ns");
  hClusSizevClusTGood->GetYaxis()->SetTitle("Cluster size");
  gPad->SetLogz();


  TCanvas *cClusSizevPulseT = new TCanvas();
  hClusSizevPulseT->Draw("colz");
  hClusSizevPulseT->GetXaxis()->SetTitle("Pulse time / 1ns");
  hClusSizevPulseT->GetYaxis()->SetTitle("Cluster size");
  gPad->SetLogz();

  TCanvas *cPulseAmpvPulseT = new TCanvas();
  hPulseAmpvPulseT->Draw("colz");
  hPulseAmpvPulseT->GetXaxis()->SetTitle("Pulse time / 1ns");
  hPulseAmpvPulseT->GetYaxis()->SetTitle("Pulse amplitude / 1mV");
  gPad->SetLogz();

  TCanvas *cPulseAmpvPulseTGood = new TCanvas();
  hPulseAmpvPulseTGood->Draw("colz");
  hPulseAmpvPulseTGood->GetXaxis()->SetTitle("Pulse time / 1ns");
  hPulseAmpvPulseTGood->GetYaxis()->SetTitle("Pulse amplitude / 1mV");
  gPad->SetLogz();

  gStyle->SetOptStat("ne");
  gStyle->SetOptFit(1);

  cout << "ClusT integral -20 to -10:\t" << hClusTGood->Integral(80,90) << endl;
  cout << "ClusT integral 10 to 20:\t" << hClusTGood->Integral(110,120) << endl;
  cout << "Corr ratios (before peak):\t" << Double_t(hClusTGood->Integral(10,20)/hClusTGood->Integral(1,10)) << "\t" << Double_t(hClusTGood->Integral(20,30)/hClusTGood->Integral(10,20)) << "\t" << Double_t(hClusTGood->Integral(30,40)/hClusTGood->Integral(20,30)) << "\t" << Double_t(hClusTGood->Integral(40,50)/hClusTGood->Integral(30,40)) << "\t" << Double_t(hClusTGood->Integral(50,60)/hClusTGood->Integral(40,50)) << "\t" << Double_t(hClusTGood->Integral(60,70)/hClusTGood->Integral(50,60)) << "\t" << Double_t(hClusTGood->Integral(70,80)/hClusTGood->Integral(60,70)) << "\t" << Double_t(hClusTGood->Integral(80,90)/hClusTGood->Integral(70,80)) << endl;
  cout << "ClusT ratio (after/before peak):\t" << Double_t(hClusTGood->Integral(110,120)/hClusTGood->Integral(80,90)) << endl;
  cout << "ClusT ratios (after peak):\t" << Double_t(hClusTGood->Integral(120,130)/hClusTGood->Integral(110,120)) << "\t" << Double_t(hClusTGood->Integral(130,140)/hClusTGood->Integral(120,130)) << "\t" << Double_t(hClusTGood->Integral(140,150)/hClusTGood->Integral(130,140)) << "\t" << Double_t(hClusTGood->Integral(150,160)/hClusTGood->Integral(140,150)) << "\t" << Double_t(hClusTGood->Integral(160,170)/hClusTGood->Integral(150,160)) << "\t" << Double_t(hClusTGood->Integral(170,180)/hClusTGood->Integral(160,170)) << "\t" << Double_t(hClusTGood->Integral(180,190)/hClusTGood->Integral(170,180)) << "\t" << Double_t(hClusTGood->Integral(190,200)/hClusTGood->Integral(180,190)) << endl;
  

  return;
}
