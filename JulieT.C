//   In a ROOT session, you can do:
//      root> .L T.C
//      root> T t
//      root> t.GetEntry(12); // Fill t data members with entry number 12
//      root> t.Show();       // Show values of entry 12
//      root> t.Show(16);     // Read and show values of entry 16
//      root> t.Loop();       // Loop on all entries

#define JulieT_cxx
#include "JulieT.h"
#include <TH2.h>
#include <TStyle.h>
#include <TCanvas.h>
#include <cstdlib>

void JulieT::PulsesPMT(Int_t thispmt, Int_t whattodisplay, 
		  Int_t firstevent, Double_t max, 
		       Double_t threshold, Double_t mintime, Double_t maxtime)
// 0: all events
// 1: above threshold
// this macro displays pulses for a specific PMTs for "ndisplay" events 
{
  gStyle->SetLabelSize(0.07);
  gStyle->SetOptTitle(0);
 fChain->SetBranchStatus("NPS.cal.fly.adcSampWaveform", true);

  if (fChain == 0) return;
  if(whattodisplay<0 || whattodisplay>1)
    {
      cout<<"the second argument of this function is either\n";
      cout<<" 0: display all events\n";
      cout<<" 1: above threshold (4mV)\n";
      return;
    }
    
  const int ndisplay=50; 
  //this number is arbitrary, 
  //make it larger than the number of histo you want to display
  TH1F *h_SampWaveForm[ndisplay];
  for (Int_t n=0;n<ndisplay;n++)
    {
      h_SampWaveForm[n] = new TH1F(Form("h_SampWaveForm_%d",n),
				   "",numberofsample,0,(numberofsample-1)*nsperbin);
      h_SampWaveForm[n]->SetLineWidth(2);
      h_SampWaveForm[n]->SetLineColor(1);
      for (Int_t nn=0;nn<numberofsample;nn++)
	h_SampWaveForm[n]->SetBinContent(nn,0);
    }
  
   Int_t edisplay=0;

   Long64_t nentries = fChain->GetEntries();
   //   nentries=10;
   Long64_t nbytes = 0, nb = 0;
   Int_t lasteventdisplayed=0;
   Int_t colorhisto=1;
   for (Long64_t jentry=firstevent; jentry<nentries;jentry++) 
     {
       Long64_t ientry = LoadTree(jentry);
       if (ientry < 0) break;
       nb = fChain->GetEntry(jentry);   nbytes += nb;
       if((jentry%5000)==0)     
	 cout<<" entry "<<jentry<<" out of " <<nentries<<": found "<<edisplay<<" waveforms satisfying your criteria \n";

       Bool_t verbose = kFALSE;
       WFanalysis(jentry,threshold);

       Int_t ntrig=0;
       for(int i=0;i<1080;i++)
	 ntrig+=wf_trig[i];

       Bool_t bd=kFALSE; // this variable decides if you will dipay the waveform for this event and this pmt
       if(edisplay<ndisplay) // you will display if you have not exceed the number of didplay you want to do total
	 {
	   if(whattodisplay==0 && wf_read[thispmt]) 
	     bd=kTRUE;
	   else if (whattodisplay==1 && wf_trig[thispmt] && wf_time[thispmt]>mintime && wf_time[thispmt]<maxtime)
	     bd=kTRUE;
	 } 
	        
       //now onto saving/displaying  things
       if(bd)     
	 {
	   edisplay+=1;
	   if(jentry!=lasteventdisplayed)
	     {
	       colorhisto+=1;
	       lasteventdisplayed=jentry;
	     }
	   if(colorhisto>4)colorhisto=1;
	   h_SampWaveForm[edisplay-1]
	     ->SetTitle(Form("evt %lli PMT %i ; (ns); (mV)",
			     jentry, thispmt));
	   h_SampWaveForm[edisplay-1]->SetMaximum(max);
	   h_SampWaveForm[edisplay-1]->SetMinimum(-10);
	   h_SampWaveForm[edisplay-1]->SetLineColor(colorhisto);
	   h_SampWaveForm[edisplay-1]->SetMarkerColor(colorhisto);
	   h_SampWaveForm[edisplay-1]->SetMarkerStyle(20);
	   for (Int_t n=0;n<numberofsample;n++)
	     h_SampWaveForm[edisplay-1]->SetBinContent(n,wf[thispmt][n]);
	 }          
       if(edisplay==ndisplay)jentry=nentries+1; 
       // stop looping over all events when all delcared histo are filled
     }
   
   cout<<"number of histograms that were filled="<<edisplay<<
     " out of the "<<ndisplay<<" declared histo \n";
   
   gStyle->SetOptStat(0);
   TCanvas * c2= new TCanvas();
   c2->Divide(sqrt(edisplay)+1,sqrt(edisplay)+1,0,0);
   TLatex *l[edisplay];
   for(int i=0;i<edisplay;i++)
     {
       c2->cd(i+1);
       //  h_SampWaveForm[i]->GetXaxis()->SetRangeUser(150,275);
       h_SampWaveForm[i]->Draw("P");
       l[i]=new TLatex();
       l[i]->SetNDC();
       l[i]->SetTextSize(0.1);
       l[i]->DrawLatex(0.25,0.8,h_SampWaveForm[i]->GetTitle());
    }
   TH1F *hint=new TH1F("hint","hint",100,2000,8000);
   TH1F *hamp=new TH1F("hamp","hamp",200,100,1000);
   TCanvas * c21= new TCanvas();
   c21->cd();
   for(int i=0;i<edisplay;i++)
     {

       if(i==0)
	 {
	   //h_SampWaveForm[i]->GetXaxis()->SetRangeUser(0, 50);
	   // h_SampWaveForm[i]->SetMinimum(-10);
	   // h_SampWaveForm[i]->SetMaximum(20);
	   h_SampWaveForm[i]->Draw();
	 }
       else
	 h_SampWaveForm[i]->Draw("same");


       hint->Fill(h_SampWaveForm[i]->Integral());
       hamp->Fill(h_SampWaveForm[i]->GetBinContent(h_SampWaveForm[i]->GetMaximumBin()));
     }




   TCanvas * c22= new TCanvas();
   c22->cd();
   c22->Divide(1,2);
   c22->cd(1);
   hint->Draw();hint->Fit("gaus");
 c22->cd(2);
 hamp->Draw();hamp->Fit("gaus");
 cout<<hint->GetRMS()/hint->GetMean()<<" "<<hamp->GetRMS()/hamp->GetMean()<<endl;
 cout<<hint->GetRMS()<<" "<<hint->GetMean()<<", "<<hamp->GetRMS()<<" "<<hamp->GetMean()<<endl;

}
///////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////
void JulieT::CounterWF()

{
  if (fChain == 0) return;
   
  TH2F *htrig=new TH2F("htrig","Waveform passing a 4mV Run "+runnumber,30,-0.5,29.5,36,-0.5,35.5);
  TH2F *hread=new TH2F("hread","Waveform read Run "+runnumber,30,-0.5,29.5,36,-0.5,35.5);

  TH2F *htime2D[5];
  TH1F *htrig1D[5];
  TH1F *hread1D[5];

  TH2F *hmaskvspmt=new TH2F("mask","Mask versus PMT triggered; PMT; Mask",1080,-0.5,1079.5,1080,-0.5,1079.5); 
  TH2F *hmaskvspmt_rel=new TH2F("mask_rel","Mask versus PMT triggered; PMT; Mask",1080,-0.5,1079.5,11,-5.5,5.5); 

  for(int i=0;i<5;i++)
    {
      Int_t ibin=240;
      Int_t startpmt=i*240;
      Int_t stoppmt=((i+1)*240)-1;
      TString name=Form(" PMTs %d to %d",startpmt,stoppmt);
      htrig1D[i]=new TH1F("trig "+name,"Above 4mV Threshold "+name+" Run "+runnumber,240,startpmt-0.5, stoppmt+0.5);
      hread1D[i]=new TH1F("read "+name,"WF in ROOTfile "+name+" Run "+runnumber,240,startpmt-0.5, stoppmt+0.5);
      htime2D[i]=new TH2F("time "+name,"WF in ROOTfile "+name+" Run "+runnumber,240,startpmt-0.5, stoppmt+0.5, 450,0, 450 );
    }
  
  Long64_t nentries = fChain->GetEntries();
  Long64_t nbytes = 0, nb = 0;
  Int_t first_entry=0;
  
  //   nentries=10000;
  for (Long64_t jentry=first_entry; jentry<nentries;jentry++) 
    {
      Long64_t ientry = LoadTree(jentry);      
      if (ientry < 0) break;
      nb = fChain->GetEntry(jentry);   nbytes += nb;
      if((jentry%5000)==0)     
      	cout<<" entry "<<jentry<<" out of " <<nentries<<"\n";
      WFanalysis(jentry,4);
      for(int ip=0;ip<maxnumberofpmt-2;ip++)
      	{
	  if(wf_trig[ip]) 
	    {
	      //cout<<" jentry="<<jentry<<" PMT triggered="<<ip<<" col="<<col[ip]<<" row="<<row[ip]<<" time ="<<wf_time[ip]<<" mask="<<NPS_cal_vldPMT[0]<<endl;
	      hmaskvspmt->Fill(ip,NPS_cal_vldPMT[0]);
	      if((ip-NPS_cal_vldPMT[0])>-4.5&&(ip-NPS_cal_vldPMT[0])<4.5)
		hmaskvspmt_rel->Fill(ip, ip-NPS_cal_vldPMT[0]);
	      else if((ip-NPS_cal_vldPMT[0])<-4.5)
		hmaskvspmt_rel->Fill(ip, -5);
	      else
		hmaskvspmt_rel->Fill(ip, 5);
	    }
      	  htrig->Fill(col[ip],row[ip],wf_trig[ip]);
      	  hread->Fill(col[ip],row[ip],wf_read[ip]);
      	  for(int ii=0;ii<5;ii++)
      	    {
      	      if(wf_trig[ip]) htrig1D[ii]->Fill(ip);
      	      if(wf_read[ip]) hread1D[ii]->Fill(ip);
	      if(wf_trig[ip]) htime2D[ii]->Fill(ip,wf_time[ip]);
      	    }  
      	}
    }
  
  gStyle->SetOptStat(0);

   TLine *lh[35];
  for(int i=0;i<35;i++)
    lh[i]=new TLine(-0.5, i+0.5,29.5, i+0.5);
  TLine *lv[29];
  for(int i=0;i<29;i++)
    lv[i]=new TLine( i+0.5,-0.5, i+0.5, 35.5);

  TCanvas *c5=new TCanvas();
  c5->Divide(1,2);
  c5->cd(1);
  htrig->Draw("colz"); 
  for(int j=0;j<35;j++)
    lh[j]->Draw();
  for(int j=0;j<29;j++)
    lv[j]->Draw();
  c5->cd(2);
  hread->Draw("colz");
   for(int j=0;j<35;j++)
    lh[j]->Draw();
  for(int j=0;j<29;j++)
    lv[j]->Draw();




  TCanvas*c51=new TCanvas();
  c51->Divide(1,5);
  TCanvas*c52=new TCanvas();
  c52->Divide(1,5);
  TCanvas*c53=new TCanvas();
  c53->Divide(1,5);

  
  for(int ii=0;ii<5;ii++)
    {
      c51->cd(ii+1);
      htrig1D[ii]->SetFillColor(2);
      htrig1D[ii]->SetMinimum(0);
      htrig1D[ii]->Draw();
      c52->cd(ii+1);
      hread1D[ii]->SetFillColor(2);
      hread1D[ii]->SetMinimum(0);
      hread1D[ii]->Draw();
      c53->cd(ii+1);
      htime2D[ii]->Draw("hcolz");
    }

  //  TCanvas*c54=new TCanvas();
  //  hmaskvspmt_rel->Draw("hcolz");  



  return;
  
}
///////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////

void JulieT::Counter()
{

  if (fChain == 0) return;
  gStyle->SetLabelSize(0.05);
  gStyle->SetOptStat(0);

  fChain->SetBranchStatus("NPS.cal.fly.adcSampWaveform", false);


  // TH2F *hread=new TH2F("hread","Block read Run "+runnumber,30,-0.5,29.5,36,-0.5,35.5);
  // TH2F *hamp=new TH2F("hread","Block read Run "+runnumber,30,-0.5,29.5,36,-0.5,35.5);
  // TH2F *hread=new TH2F("hread","Block read Run "+runnumber,30,-0.5,29.5,36,-0.5,35.5);
  // TH2F *hread=new TH2F("hread","Block read Run "+runnumber,30,-0.5,29.5,36,-0.5,35.5);

  TH1F *hread1D[5];
  TH2F *hamp2D[5];
  TH2F *htime2D[5];
  TH2F *hped2D[5];

  TH1F *hamptot= new TH1F("amptotal","amptotal",1000,0,1000);
  TH1F *htimetot= new TH1F("timetotal","timetotal",1000,0,1000);
  TH1F *hampselec= new TH1F("ampselec","ampselec",1000,0,1000);
  TH1F *hamprand= new TH1F("amprand","amprand",1000,0,1000);
  TH1F *htimeselec= new TH1F("timeselect","timeselec",1000,0,1000);
  hampselec->SetLineColor(2);
  hamprand->SetLineColor(3);
  htimeselec->SetLineColor(2);
  TH1F *npulsefound= new  TH1F("Ndata_NPS_cal_fly_adcPulseTime","Ndata_NPS_cal_fly_adcPulseTime",100,0,200);
  TH1F *nmultiplicity=  new  TH1F("multiplicity per PMT ","multiplicity per PMT",100,0,100);

  for(int i=0;i<5;i++)
    {
      Int_t ibin=240;
      Int_t startpmt=i*240;
      Int_t stoppmt=((i+1)*240)-1;
      TString name=Form(" PMTs %d to %d in run %s",startpmt,stoppmt,runnumber.Data());
      hread1D[i]=new TH1F("read "+name,	 "read "+name,
			  240,startpmt-0.5, stoppmt+0.5);
      hamp2D[i]=new TH2F("amplitude (mV) "+name, "amplitude "+name,
			 240,startpmt-0.5, stoppmt+0.5, 500,0,1000);
      htime2D[i]=new TH2F("time (ns) "+name,
			  "time (ns) "+name,
			  240,startpmt-0.5, stoppmt+0.5, 1000,0,2000);
      hped2D[i]=new TH2F("ped(mV) "+name,
			 "ped(mV) "+name,
			 240,startpmt-0.5, stoppmt+0.5, 500,0,1000);
    }
  
  Long64_t nentries = fChain->GetEntries();
  //  nentries=100000;
  Long64_t nbytes = 0, nb = 0;
   Int_t first_entry=0;

   // Int_t timecentral=152;
   // Int_t timestep=10;
   Int_t timecentral=152;
   Int_t timestep=10;
 

  Int_t timecutminmin=timecentral-3*timestep;
   Int_t timecutmin=timecentral-timestep;
   Int_t timecutmax=timecentral+timestep;
   Int_t ampcut=100;
   

   cout<<" done with all initialization \n";


  //   nentries=10;
  for (Long64_t jentry=first_entry; jentry<nentries;jentry++) 
     {
       Long64_t ientry = LoadTree(jentry);
       if (ientry < 0) break;
       nb = fChain->GetEntry(jentry);   nbytes += nb;
       if((jentry%1000)==0)     
	 cout<<" entry "<<jentry<<" out of " <<nentries<<"\n";
       npulsefound->Fill(Ndata_NPS_cal_fly_adcPulseTime);
       //      cout<<" jentry="<<jentry<<" Ndata_NPS_cal_fly_adcPulseTime="<<Ndata_NPS_cal_fly_adcPulseTime<<endl;

       Int_t mult[1080];
       for (int i=0;i<1080;i++)
	 mult[i]=0;
       for(int ip=0;ip<Ndata_NPS_cal_fly_adcPulseTime;ip++)
	 {
	   int thispmt=NPS_cal_fly_adcCounter[ip];
	   mult[thispmt]+=1;
	 }
       for (int i=0;i<1080;i++)
	 if(mult[i]>0)nmultiplicity->Fill(mult[i]);

       //   ht5tot->Fill(T_hms_hTRIG5_tdcTime);
       //       ht3tot->Fill(T_hms_hTRIG3_tdcTime);

       Bool_t bsel=kFALSE;
       for(int ip=0;ip<Ndata_NPS_cal_fly_adcPulseTime;ip++)
	 {
	   if(NPS_cal_fly_adcPulseTime[ip]>timecutmin && NPS_cal_fly_adcPulseTime[ip]<timecutmax 
	      && NPS_cal_fly_adcPulseAmp[ip]>ampcut)
	     bsel=kTRUE;
	 }
       // if(bsel)
       // 	 {
       // 	   ht5sel->Fill(T_hms_hTRIG5_tdcTime);
       // 	   ht3sel->Fill(T_hms_hTRIG3_tdcTime);	   
       // 	 }

       for(int ip=0;ip<Ndata_NPS_cal_fly_adcPulseTime;ip++)
	 {
	   Int_t thispmt=NPS_cal_fly_adcCounter[ip];
	   hamptot->Fill(NPS_cal_fly_adcPulseAmp[ip]);
	   htimetot->Fill(NPS_cal_fly_adcPulseTime[ip]);
	   if(NPS_cal_fly_adcPulseTime[ip]>timecutmin && NPS_cal_fly_adcPulseTime[ip]<timecutmax)
	     hampselec->Fill(NPS_cal_fly_adcPulseAmp[ip]);
	   if(NPS_cal_fly_adcPulseTime[ip]>timecutminmin && NPS_cal_fly_adcPulseTime[ip]<timecutmin)
	     hamprand->Fill(NPS_cal_fly_adcPulseAmp[ip]);
	   if(NPS_cal_fly_adcPulseAmp[ip]>ampcut )
	     htimeselec->Fill(NPS_cal_fly_adcPulseTime[ip]);

	   for(int ii=0;ii<5;ii++)
	     {
	       Int_t startpmt=ii*240;
	       Int_t stoppmt=((ii+1)*240)-1;
	       if(thispmt>=startpmt&&thispmt<=stoppmt)
		 {
		   hread1D[ii]->Fill(thispmt);
		   hamp2D[ii]->Fill(thispmt, NPS_cal_fly_adcPulseAmp[ip]);
		   htime2D[ii]->Fill(thispmt,NPS_cal_fly_adcPulseTime[ip]);
		   hped2D[ii]->Fill(thispmt, NPS_cal_fly_adcPed[ip]);
		 }
	     }  
	 }
     }


  TCanvas*c51=new TCanvas("Counts in run "+runnumber);
  c51->Divide(1,5);
  TCanvas*c52=new TCanvas("Amplitude (mV) in run "+runnumber);
  c52->Divide(1,5);
  TCanvas*c53=new TCanvas("Time (ns) in run "+runnumber);
  c53->Divide(1,5);
  TCanvas*c54=new TCanvas("Ped (mV) in run "+runnumber);
  c54->Divide(1,5);

 for(int ii=0;ii<5;ii++)
    {
      c51->cd(ii+1);
      hread1D[ii]->SetFillColor(2);
      hread1D[ii]->SetMinimum(0);
      hread1D[ii]->Draw();
      c52->cd(ii+1);
      hamp2D[ii]->SetMinimum(0);
      hamp2D[ii]->Draw("hcolz");
      c53->cd(ii+1);
      htime2D[ii]->SetMinimum(0);
      htime2D[ii]->Draw("hcolz");
      c54->cd(ii+1);
      hped2D[ii]->SetMinimum(0);
      hped2D[ii]->Draw("hcolz");
    }
 // TCanvas *c6=new TCanvas(" Trigger");
 // c6->Divide(1,2);
 // c6->cd(1);
 // ht5tot->Draw();
 // ht5sel->Draw("same");
 // c6->cd(2);
 // ht3tot->Draw();
 // ht3sel->Draw("same");

 TCanvas *c7=new TCanvas(" ");
 c7->Divide(1,2);
 c7->cd(1);
 hamptot->Draw();
 hampselec->Draw("same");
 hamprand->Draw("same");
 TLine *lcut= new TLine(ampcut, hamptot->GetMaximum(),ampcut,0);
 lcut->Draw();
 c7->cd(2);
 htimetot->Draw();
 htimeselec->Draw("same");
 TLine *lcutlowlow= new TLine(timecutminmin, htimetot->GetMaximum(),timecutminmin,0);
 TLine *lcutlow= new TLine(timecutmin, htimetot->GetMaximum(),timecutmin,0);
 TLine *lcuthigh= new TLine(timecutmax, htimetot->GetMaximum(),timecutmax,0);
 lcutlowlow->Draw();
 lcutlow->Draw();
 lcuthigh->Draw();



 c51->Print("summary_"+runnumber+".pdf(");
 c52->Print("summary_"+runnumber+".pdf");
 c53->Print("summary_"+runnumber+".pdf");
 c54->Print("summary_"+runnumber+".pdf");
 c7->Print("summary_"+runnumber+".pdf)");

 /// now save those histo into a rootfile
 TString outputfilename=Form("output_%s.root",runnumber.Data());
  TFile *outputfile=new TFile(outputfilename,"recreate");
  for (int i=0;i<5;i++)
    {
      hread1D[i]->Write();
      hamp2D[i]->Write();
      hped2D[i]->Write();
      htime2D[i]->Write();
    }
  hamptot->Write();
  htimetot->Write();
  hampselec->Write();
  htimeselec->Write();
  npulsefound->Write();
  nmultiplicity->Write();
  // h2timefadcvstrig5->Write();
  // h2timefadcvstrig3->Write();
  // ht5tot->Write();
  // ht3tot->Write();
  // ht5sel->Write();
  // ht3sel->Write();
  outputfile->Close();



}
///////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////

void JulieT::PulseShapes()
{

 if (fChain == 0) return;

 TH1F *hrise_event[maxnumberofpmt];
 TH1F *hfall_event[maxnumberofpmt];
 TH1F *hFWHM_event[maxnumberofpmt];
 Double_t rise[maxnumberofpmt];
 Double_t fall[maxnumberofpmt];
 Double_t FWHM[maxnumberofpmt];
 Double_t PMTID[maxnumberofpmt];
 TH1F *hrise=new TH1F("hrise","rise time ; (ns); events",100,0,100);
 TH1F *hfall=new TH1F("hfall","fall time ; (ns); events",100,0,100);
 TH1F *hFWHM=new TH1F("hFWHM","FWHM time ; (ns); events ",100,0,100);
 
 for(int i=0;i<maxnumberofpmt;i++)
   {
     hrise_event[i]=new TH1F(Form("rise %d",i),Form("rise %d",i),200,0,100);
     hfall_event[i]=new TH1F(Form("fall %d",i),Form("fall %d",i),200,0,100);
     hFWHM_event[i]=new TH1F(Form("FWHM %d",i),Form("FWHM %d",i),200,0,100);
     rise[i]=0;
     fall[i]=0;
     FWHM[i]=0;
     PMTID[i]=i;
   }


  if (fChain == 0) return;
  Long64_t nentries = fChain->GetEntries();
  //  nentries=2000;
  Long64_t nbytes = 0, nb = 0;
  Int_t first_entry=0;

  for (Long64_t jentry=first_entry; jentry<nentries;jentry++) 
     {
       Long64_t ientry = LoadTree(jentry);
       if (ientry < 0) break;
       nb = fChain->GetEntry(jentry);   nbytes += nb;
       if((jentry%1000)==0)     cout<<" entry "<<jentry<<" out of " <<nentries<<"\n";
      
       WFanalysis(jentry,4);
       for(int i=0;i<maxnumberofpmt;i++)
	 {
	   hrise_event[i]->Fill(wf_rise[i]);
	   hfall_event[i]->Fill(wf_fall[i]);
	   hFWHM_event[i]->Fill(wf_FWHM[i]);
	 }      
     }
  // end of the event loop

  for (Int_t n=0;n<maxnumberofpmt;n++)
    {
      if(hrise_event[n]->GetEntries()!=0)
	{
	  rise[n]=hrise_event[n]->GetMean();
	  fall[n]=hfall_event[n]->GetMean();
	  FWHM[n]=hFWHM_event[n]->GetMean();
	}
    }

  ////////////////////////////////////
  ///// start the display/////////////
  TGraph *grise=new TGraph(maxnumberofpmt, PMTID,rise);
  TGraph *gfall=new TGraph(maxnumberofpmt, PMTID,fall);
  TGraph *gFWHM=new TGraph(maxnumberofpmt, PMTID,FWHM);

  grise->SetMarkerStyle(20);
  gfall->SetMarkerStyle(20);
  gFWHM->SetMarkerStyle(20);

  TCanvas *c=new TCanvas();
  c->Divide(1,3);
  c->cd(1);
  grise->Draw();
  c->cd(2);
  gfall->Draw();
  c->cd(1);
  gFWHM->Draw();

}


////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////

void JulieT::WFanalysis(Long64_t jentry, Double_t threshold) //this is a 4 mV threshold
{
  Bool_t verbose=kFALSE;
  if(verbose)  
    cout<<" into WFanalsyis event="<<jentry<<endl;

  for(int i=0;i<maxnumberofpmt;i++)
    {
      wf_ped[i]=0;
      wf_read[i]=0;
      wf_trig[i]=0;
      wf_FWHM[i]=0;
      wf_fall[i]=0;
      wf_rise[i]=0;
      wf_time[i]=0;
      wf_max[i]=-100;
      for(int j=0;j<numberofsample;j++)
	wf[i][j]=0;
    }

  Int_t nsp=0;

  if(verbose)
    {
      while(nsp < Ndata_NPS_cal_fly_adcSampWaveform) 
	{
	  cout<<"wf index="<<nsp<<": ";
	  cout<<"pmt number="<<NPS_cal_fly_adcSampWaveform[nsp++]<<": ";
	  cout<<"n sample="<<NPS_cal_fly_adcSampWaveform[nsp++]<<"; ";
	  for(int i=0;i<110;i++)
	    {
	      //	      cout<<NPS_cal_fly_adcSampWaveform[nsp]<<", ";
	      nsp++;
	    }
	  cout<<endl<<endl;
	}
    }     
	      
  nsp=0;
      
  while (nsp < Ndata_NPS_cal_fly_adcSampWaveform) 
    {
      // now reading the set of info for one PMT
      Int_t SampPMT=NPS_cal_fly_adcSampWaveform[nsp++];
      if(SampPMT==2000)SampPMT=1080;
      if(SampPMT==2001)SampPMT=1081;
      wf_read[SampPMT]=1;
      // here skip the scintillator PMTs for now
      if(SampPMT>=1080) 
	{
	  nsp=Ndata_NPS_cal_fly_adcSampWaveform+1;
	}
      else
	{	  
	  if(SampPMT>maxnumberofpmt-1)
	    {
	      cout<<"event "<<jentry<<" pmt="<<SampPMT<<
		" Expecting numbers no larger than "<<maxnumberofpmt-1<<endl;
	      exit(EXIT_FAILURE);
	    }
	  Int_t NSamp=NPS_cal_fly_adcSampWaveform[nsp++];      
	  if(NSamp!= numberofsample)
	    {
	      cout<<"event "<<jentry<<" pmt="<<SampPMT<<" Expecting "
		  <<numberofsample<<" samples but DAQ report "<<NSamp
	      <<" samples!!! Break"<<endl;
	      //	      exit(EXIT_FAILURE);
	    }
	  for (Int_t n=0;n<NSamp;n++)
	    {
	      wf[SampPMT][n]=NPS_cal_fly_adcSampWaveform[nsp++];
	    }
	}
    }
  // done reading the root file, now into interpreting
  
  for(int npmt=0;npmt<maxnumberofpmt;npmt++)
    {     
      // extract the pedestal off the first 4 samples:
      for (Int_t n=0;n<4;n++)
	wf_ped[npmt]+=wf[npmt][n]/4.; //in mV
      
      // no remove the pedestal from each smaple 
      // findthe max value of the wf
      for (Int_t n=0;n<numberofsample;n++)
	{
	  wf[npmt][n]=wf[npmt][n]-wf_ped[npmt];
	  if(wf_max[npmt]<wf[npmt][n])
	    wf_max[npmt]=wf[npmt][n];
	}
	 
      if(mv==0)
	{
	  // now transform everything in mv if needed
	  Double_t conversion=1/4096.*1000;
	  wf_ped[npmt]*=conversion;
	  wf_max[npmt]*=conversion;
	  for (Int_t n=0;n<numberofsample;n++)
	    wf[npmt][n]*=conversion;   
	}
      
      if(wf_max[npmt]>threshold)
	{
	  wf_trig[npmt]=1;
	  
	  Bool_t verb=kFALSE;
	  Double_t search_point[6];
	  //[0]start rise time, [1]fHWM start , [2]stop rise time
	  Double_t search_th[6]={0.1,0.5,0.9,0.9,0.5,0.1};
	  Int_t nsearch=0;
	  for (Int_t nn=0;nn<numberofsample;nn++)
	    {
	      //going up the pulse to a max
	      for(int iii=0;iii<3;iii++)
		{
		  Double_t target=wf_max[npmt]*search_th[iii];
		  if(nsearch==iii && wf[npmt][nn]>target)
		    {
		      search_point[nsearch]=
			(target-wf[npmt][nn-1])/(wf[npmt][nn]-wf[npmt][nn-1])+(nn-1);
		      if(verb)
			cout<<"nsearch="<<nsearch
			    <<"target ="<<target
			    <<"wf["<<npmt<<"]["<<nn<<"]="<<wf[npmt][nn]
			    <<"wf["<<npmt<<"]["<<nn-1<<"]="<<wf[npmt][nn-1]
			    <<"search_point[nsearch]="<<search_point[nsearch]<<endl;
		      nsearch+=1;
		    }
		}
	      // going down the signal from the max
	      for(int iii=3;iii<6;iii++)
		{
		  Double_t target=wf_max[npmt]*search_th[iii];
		  if(nsearch==iii && wf[npmt][nn]<target)
		    {
		      search_point[nsearch]=
			(target-wf[npmt][nn-1])/(wf[npmt][nn]-wf[npmt][nn-1])+(nn-1);
		      if(verb)
			cout<<"nsearch="<<nsearch
			    <<"target ="<<target
			    <<"wf["<<npmt<<"]["<<nn<<"]="<<wf[npmt][nn]
			    <<"wf["<<npmt<<"]["<<nn-1<<"]="<<wf[npmt][nn-1]
			    <<"search_point[nsearch]="<<search_point[nsearch]<<endl;
		      nsearch+=1;
		    }
		}	      
	    }
	  wf_FWHM[npmt]=(search_point[4]-search_point[1])*nsperbin;
	  wf_rise[npmt]=(search_point[2]-search_point[0])*nsperbin;
	  wf_fall[npmt]=(search_point[5]-search_point[3])*nsperbin;
	  wf_time[npmt]=search_point[1]*nsperbin;
	}
      
      verbose=kFALSE;
      if(verbose && npmt==229)
      	{
      	  cout<<"evt="<<jentry<<" PMT="<<npmt<<" max_reading= "
                   <<wf_max[npmt]<<" rise time="
      	      <<wf_rise[npmt]<<"  above threshold="<<wf_trig[npmt]<<" read="
      	      <<wf_read[npmt]<<" time="<<wf_time[npmt]<<endl;
      	}
    }
  

}


//////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////
void JulieT::noise()

{
  if (fChain == 0) return;
   
  TH1F *hnoise[1080];

  for(int i=0;i<1080;i++)
    {
      hnoise[i]=new TH1F(Form("noise_%d",i), Form("noise_%d",i), 100,-10,10);

    }
  
  Long64_t nentries = fChain->GetEntries();
  Long64_t nbytes = 0, nb = 0;
  Int_t first_entry=0;
  
  //   nentries=10;
  for (Long64_t jentry=first_entry; jentry<nentries;jentry++) 
    {
      Long64_t ientry = LoadTree(jentry);      
      if (ientry < 0) break;
      nb = fChain->GetEntry(jentry);   nbytes += nb;
      if((jentry%5000)==0)     
      	cout<<" entry "<<jentry<<" out of " <<nentries<<"\n";
      WFanalysis(jentry,10);
      for(int ip=0;ip<1080;ip++)
      	{
	  if(wf_read[ip])
	     for(int j=0;j<numberofsample;j++)
	       hnoise[ip]->Fill(wf[ip][j]);
	     }
	}

  
  TH1F *hnoiseall=new TH1F("hnoiseall","hnoiseall", 100, -5,5);
  for(int ip=0;ip<1080;ip++)
    {
      if(hnoise[ip]->GetEntries()>10)
	hnoiseall->Fill(hnoise[ip]->GetRMS());
      cout<<"pmt ="<<ip<<" row="<<row[ip]<<" col="<<col[ip]<<" noise ="<<hnoise[ip]->GetRMS()
	  <<" nentries="<<hnoise[ip]->GetEntries()<<endl;
    }
  
	  

  TCanvas *c =new TCanvas();
  c->cd();
  hnoiseall->Draw();
  

  return;
  
}

/////////////////////////////////////////////////////////////////////////////
void JulieT::PileUp()
{
  fChain->SetBranchStatus("NPS.cal.fly.adcSampWaveform", false);
  Long64_t nentries = fChain->GetEntries();
  Long64_t nbytes = 0, nb = 0;

  const int npmtarget=6;
  Int_t pmt_target[npmtarget]={540,545,550,555,560,565};
 
  TH1F *hmult[npmtarget];
  for(int i=0;i<npmtarget;i++)
    {
      hmult[i]= new TH1F(Form("hmult_%d",pmt_target[i]),
			 Form("Pile Up for PMT %d in run %s; #of  pulses above threshold detected within 440ns",
			      pmt_target[i],runnumber.Data()),
			 10,-0.25,4.75);
      hmult[i]->SetFillStyle(3005);
      hmult[i]->SetFillColor(1);
    }

  for (Long64_t jentry=0; jentry<nentries;jentry++) 
    {
      Long64_t ientry = LoadTree(jentry);
      if (ientry < 0) break;
      nb = fChain->GetEntry(jentry);   nbytes += nb;
      if((jentry%5000)==0)     
	cout<<" entry "<<jentry<<" out of " <<nentries<<"\n";
      Int_t npulse[npmtarget];
      for (int i=0;i<npmtarget;i++)
	npulse[i]=0;
      for(int i=0; i<Ndata_NPS_cal_fly_adcCounter;i++)
	{
	  for(int j=0;j<npmtarget;j++)
	    if(pmt_target[j]*1.-NPS_cal_fly_adcCounter[i]==0)
	      npulse[j]+=1;
	}
      for (int i=0;i<npmtarget;i++)
	if(npulse[i]!=0)
	  hmult[i]->Fill(npulse[i]);
    }

  TCanvas *c = new TCanvas();
  c->Divide(sqrt(npmtarget)+1,sqrt(npmtarget)+1);
  cout<<runnumber<<" ";
  for(int i=0;i<npmtarget;i++)
    {
      c->cd(i+1);
      hmult[i]->Draw();
      cout<<Form("%4.2f",hmult[i]->GetBinContent(3)/hmult[i]->GetEntries())<<" ";
    }

  c->Print(Form("PileUp_%s.pdf",runnumber.Data()));


  return;
}
   
	  
      
