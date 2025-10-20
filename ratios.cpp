#include "readReport.cpp"
//#include "src/getCharge.cpp" not used - SHMS only
#include "getHMSCharge.cpp"

void fixRange(TH1F *h){


  double min=0;
  double max=0;
  bool foundmin=0;
  bool foundmax=0;
  bool foundpeak=0;
  for(int i=0; i < h->GetNbinsX(); i++) {
    double val = h ->GetBinContent(i);
    if(val==h->GetMaximum())foundpeak=1;
    if(!foundmin && val>0){min=h->GetBinCenter(i);foundmin=1;}
    if(foundpeak==1 && foundmin && !foundmax && val==0){max=h->GetBinCenter(i);foundmax=1;}
  }
  cout<<"Found Min and max to be \t"<<min<<"  "<<max<<endl;
  Double_t fact=h->GetBinWidth(0);
  h->GetXaxis()->SetRangeUser(min-3*fact,max+3*fact);
  cout << "Setting range to \t"<< min-3*fact << "  " << max+3*fact << endl;
  return;
}

void ratios(string kin = "x60_2", string tgt="LH2", Int_t listNumber = 1, bool dummySub=1, bool positronSub=0, bool use_zCut=0, string spec="hms",   bool rebin=true){
  gStyle->SetOptStat(0); // add o and u if you want to check over/underflow
                              // there hasn't been any so far
  //string kin=tgt+angle+"deg"+mom; 
  string kintgt = kin+"_"+tgt;
  string kindummy = kin+"_Dummy";
  cout << "Kinematic is : "<<kintgt<<endl;
  if(dummySub!=1) cout << "Skipping dummy subtraction." << endl;
  if(positronSub) cout << "Including positron subtraction." << endl;
  Int_t DRAW=1;
  bool drawDummy=true;
  bool scale_em=false;
  bool simpleScale=false;
  rebin=false;

  /*  I think I was going to 
  int xbins_l =12;
  double start =-10.;
  double xbins[xbins_l];
  cout << "Will we rebin?"<<rebin;
  cout << "i"  << "xbin[i]"<<endl;
  for(int i=0; i<xbins_l; i++){
  xbins[i]=start+i*3;
  cout << i <<"\t"<< xbins[i] << endl;
  }
  */

  // histos
  // hm* MC
  // hd* Data
  // he* Dummy (empty)
  // hp* Positron
  // hs* Data - dummy - positron (if applicable)

  //*****MC Histograms*****
  TFile *fm=new TFile(Form("worksim/%s_5_mcreweight.root",kintgt.c_str()));
  //if(use_zCut) fm = Form("worksim/%s_1_mcreweight.root",kintgt.c_str());

  if(!fm->IsOpen())return;
  TH1F *hmd=(TH1F*)fm->Get("delWt");
  TH1F *hmy=(TH1F*)fm->Get("yWt");
  TH1F *hmz=(TH1F*)fm->Get("zWt");
  TH1F *hmxp=(TH1F*)fm->Get("xpWt");
  TH1F *hmyp=(TH1F*)fm->Get("ypWt");
  TH1F *hmxfp=(TH1F*)fm->Get("xfpWt");
  TH1F *hmyfp=(TH1F*)fm->Get("yfpWt");
  TH1F *hmxpfp=(TH1F*)fm->Get("xpfpWt");
  TH1F *hmypfp=(TH1F*)fm->Get("ypfpWt");
  TH1F *hmw2=(TH1F*)fm->Get("w2Wt2");
  TH1F *hmq2=(TH1F*)fm->Get("q2Wt");
  TH1F *hmxb=(TH1F*)fm->Get("xbWt");
  TH2F *hmxptarVyptar=(TH2F*)fm->Get("mc_xptarVyptar");
  TH2F *hmxVy=(TH2F*)fm->Get("mc_xVy");
  TH2F *hmxpVyp=(TH2F*)fm->Get("mc_xpVyp");
  TH2F *hmxVxp=(TH2F*)fm->Get("mc_xVxp");
  TH2F *hmypVy=(TH2F*)fm->Get("mc_ypVy");
  TH2F *hmyptarVytar=(TH2F*)fm->Get("mc_yptarVytar");
 //****Data Histograms***** 
  TFile *fd=new TFile(Form("worksim/%s_%i_dataYield.root",kintgt.c_str(),listNumber));
 if(!fd->IsOpen())return;

 TH1F *hdd=(TH1F*)fd->Get("hdd");
 TH1F *hdd_stat=(TH1F*)hdd->Clone();
 hdd_stat->SetName("hdd_stat");
 // TH1F *herr=(TH1F*)fd->Get("herr");
 TH1F *herr=(TH1F*)fd->Get("herr_pt2pt");
 TH1F *hdy=(TH1F*)fd->Get("hyd");
 TH1F *hdz=(TH1F*)fd->Get("hzd");
 TH1F *hdxp=(TH1F*)fd->Get("hxpd");
 TH1F *hdyp=(TH1F*)fd->Get("hypd");
 TH1F *hdxfp=(TH1F*)fd->Get("hxfp");
 TH1F *hdyfp=(TH1F*)fd->Get("hyfp");
 TH1F *hdxpfp=(TH1F*)fd->Get("hxpfp");
 TH1F *hdypfp=(TH1F*)fd->Get("hypfp");
 TH1F *hdw2=(TH1F*)fd->Get("hw2d_calc2");
 TH1F *hdq2=(TH1F*)fd->Get("hq2d_calc");
 TH1F *hdxb=(TH1F*)fd->Get("hxb");
 TH2F *hdxptarVyptar=(TH2F*)fd->Get("xptarVyptar");
 TH2F *hdxVy=(TH2F*)fd->Get("xVy");
 TH2F *hdxpVyp=(TH2F*)fd->Get("xpVyp");
 TH2F *hdxVxp=(TH2F*)fd->Get("xVxp");
 TH2F *hdypVy=(TH2F*)fd->Get("ypVy");
 TH2F *hdyptarVytar=(TH2F*)fd->Get("yptarVytar");

 TH1F *hdw2_stat=(TH1F*)hdw2->Clone();
 hdw2_stat->SetName("hdw2_stat");
 TH1F *hdq2_stat=(TH1F*)hdq2->Clone();
 hdq2_stat->SetName("hdq2_stat");
 // TH1F *hsys=(TH1F*)fd->Get("herrBand");
 // TH1F *hsysR=(TH1F*)fd->Get("herrBandR");
 TH1F *hsys=(TH1F*)fd->Get("herr_global");
 TH1F *hsysR=(TH1F*)fd->Get("herr_globalR");
 TH1F *herr_live=(TH1F*)fd->Get("herr_live");
 TH1F *herr_boil=(TH1F*)fd->Get("herr_boil");
 TH1F *hBoilCorr=(TH1F*)fd->Get("hBoilCorr");

 herr->Divide(hdd);
 hsys->Divide(hdd);
 hsysR->Divide(hdd);
 herr_live->Divide(hdd);
 herr_boil->Divide(hdd);
 hBoilCorr->Divide(hdd);

 double densityCorr=hBoilCorr->GetBinContent(30);
 cout << " The boiling factor is "<<densityCorr<<endl;

 if(rebin)
{
   hdd->Rebin(3);
   hdd_stat->Rebin(3);
   hmd->Rebin(3);
   hdw2->Rebin(3);
   hdw2_stat->Rebin(3);
   hmw2->Rebin(3);
   hdq2->Rebin(3);
   hdq2_stat->Rebin(3);
   hmq2->Rebin(3);
   herr->Rebin(3);
   hsys->Rebin(3);
   hsysR->Rebin(3);
   herr_live->Rebin(3);
   herr_boil->Rebin(3);
   hBoilCorr->Rebin(3);

   herr->Scale(1/3.);
   hsys->Scale(1/3.);
   hsysR->Scale(1/3.);
   herr_live->Scale(1/3.);
   herr_boil->Scale(1/3.);
   hBoilCorr->Scale(1/3.);

   densityCorr=hBoilCorr->GetBinContent(10);
 }
 //=============================
 // add point to point errors to statisical
 //=============================
 int nbins=hdd->GetNbinsX();
 for(int i=0;i<nbins;i++){
   double content=hdd->GetBinContent(i);
   double statErr=hdd->GetBinError(i)/content;
   double ptErr=herr->GetBinContent(i);
   double total=sqrt(statErr*statErr+ptErr*ptErr)*content;
   if(content!=0){
     hdd->SetBinError(i,total);
     //     cout<< "Stat: "<<statErr<<"Pt2pt: "<<ptErr<<"Total: "<<total<<endl;
   } 
 }

 nbins=hdw2->GetNbinsX();
 for(int i=0;i<nbins;i++){
   double content=hdw2->GetBinContent(i);
   double ptErr=herr->GetBinContent(30);
   if(rebin)ptErr=herr->GetBinContent(10);
   double statErr=hdw2->GetBinError(i)/content;
   double total=sqrt(statErr*statErr+ptErr*ptErr)*content;
   if(content!=0){
     hdw2->SetBinError(i,total);
     //     cout<< "Stat: "<<statErr<<"Pt2pt: "<<ptErr<<"Total: "<<total<<endl;
   } 
 }

 nbins=hdq2->GetNbinsX();
 for(int i=0;i<nbins;i++){
   double content=hdq2->GetBinContent(i);
   double ptErr=herr->GetBinContent(30);
   if(rebin)ptErr=herr->GetBinContent(10);
   double statErr=hdq2->GetBinError(i)/content;
   double total=sqrt(statErr*statErr+ptErr*ptErr)*content;
   if(content!=0){
     hdq2->GetBinError(i,total);
     //     cout<< "Stat: "<<statErr<<"Pt2pt: "<<ptErr<<"Total: "<<total<<endl;
   }
 }


 //=============================
 // Charge Normalize data yields
 //=============================
 Float_t charge=0;
 //if(spec=="shms")charge=getCharge(tgt,angle,mom);
 if(spec=="hms")charge=getHMSCharge(kintgt,listNumber);
 cout << "The Charge is: "<<charge<<endl;

 //charge=charge*densityCorr;   //this was to remove the density correction
 hdd->Scale(1./charge);
 hdd_stat->Scale(1./charge);
 hdy->Scale(1./charge);
 hdz->Scale(1./charge);
 hdxp->Scale(1./charge);
 hdyp->Scale(1./charge);
 hdxfp->Scale(1./charge);
 hdyfp->Scale(1./charge);
 hdxpfp->Scale(1./charge);
 hdypfp->Scale(1./charge);
 hdw2->Scale(1./charge);
 hdw2_stat->Scale(1./charge);
 hdq2->Scale(1./charge);
 hdq2_stat->Scale(1./charge);
 hdxb->Scale(1./charge);
 hdxptarVyptar->Scale(1./charge);
 hdxVy->Scale(1./charge);
 hdxpVyp->Scale(1./charge);
 hdxVxp->Scale(1./charge);
 hdypVy->Scale(1./charge);
 hdyptarVytar->Scale(1./charge);

 // Clone data histos to subtract dummy
 TH1F *hsd=(TH1F*)hdd->Clone();
 TH1F *hsd_stat=(TH1F*)hdd_stat->Clone();
 TH1F *hsy=(TH1F*)hdy->Clone();
 TH1F *hsz=(TH1F*)hdz->Clone();
 TH1F *hsxp=(TH1F*)hdxp->Clone();
 TH1F *hsyp=(TH1F*)hdyp->Clone();
 TH1F *hsxfp=(TH1F*)hdxfp->Clone();
 TH1F *hsyfp=(TH1F*)hdyfp->Clone();
 TH1F *hsxpfp=(TH1F*)hdxpfp->Clone();
 TH1F *hsypfp=(TH1F*)hdypfp->Clone();
 TH1F *hsw2=(TH1F*)hdw2->Clone();
 TH1F *hsw2_stat=(TH1F*)hdw2->Clone();
 TH1F *hsq2=(TH1F*)hdq2->Clone();
 TH1F *hsq2_stat=(TH1F*)hdq2->Clone();
 TH1F *hsxb=(TH1F*)hdxb->Clone();
 TH2F *hsxptarVyptar=(TH2F*)hdxptarVyptar->Clone();
 TH2F *hsxVy=(TH2F*)hdxVy->Clone();
 TH2F *hsxpVyp=(TH2F*)hdxpVyp->Clone();
 TH2F *hsxVxp=(TH2F*)hdxVxp->Clone();
 TH2F *hsypVy=(TH2F*)hdypVy->Clone();
 TH2F *hsyptarVytar=(TH2F*)hdyptarVytar->Clone();
 
 hsd->SetName("hsd");
 hsy->SetName("hsy");
 hsz->SetName("hsz");
 hsxp->SetName("hsxp");
 hsyp->SetName("hsyp");
 hsxfp->SetName("hsxfp");
 hsyfp->SetName("hsyfp");
 hsxpfp->SetName("hsxpfp");
 hsypfp->SetName("hsypfp");
 hsw2->SetName("hsw2");
 hsq2->SetName("hsq2");
 hsxb->SetName("hsxb");
 hsxptarVyptar->SetName("hsxptarVyptar");
 hsxVy->SetName("hsxVy");
 hsxpVyp->SetName("hsxpVyp");
 hsxVxp->SetName("hsxVxp");
 hsypVy->SetName("hsypVy");
 hsyptarVytar->SetName("hsyptarVytar");
 hsq2_stat->SetName("hsq2_stat");
 hsw2_stat->SetName("hsw2_stat");
 hsd_stat->SetName("hsd_stat");

 cout << "Charge normalized data"<<endl;
 cout <<"d data="<<hsd->Integral()<<endl;
 cout <<"y data="<<hsy->Integral()<<endl;
 cout <<"z data="<<hsz->Integral()<<endl;
 cout <<"yp data="<<hsyp->Integral()<<endl;
 cout <<"xp data="<<hsxp->Integral()<<endl;
 cout <<"w2 data="<<hsw2->Integral()<<endl;
 cout <<"q2 data="<<hsq2->Integral()<<endl;
 cout <<"xb data="<<hsxb->Integral()<<endl;

 //=============================
 // Dummy normalized data yields
 //=============================
   Float_t charged=0;
   if(spec=="hms" && dummySub)
     {
       charged=getHMSCharge(kindummy,1);
     /*if(kin=="h21deg3p3"||kin=="d21deg3p3"){
	 charged+=readReport(1641,"BCM4C charge");
       }
       if(kin=="h21deg4p0"||kin=="d21deg4p0"){
	 charged+=readReport(1628,"BCM4C charge");
	 charged+=readReport(1629,"BCM4C charge");
       }
       if(kin=="h21deg4p5"||kin=="d21deg4p5"){
	 charged+=readReport(1609,"BCM4C charge");
	 charged+=readReport(1610,"BCM4C charge");
       }
       if(kin=="h21deg5p1"||kin=="d21deg5p1"){
	 charged+=readReport(1596,"BCM4C charge");
       }
       if(kin=="h21deg5p7"||kin=="d21deg5p7"){
	 charged+=readReport(1573,"BCM4C charge");
	 }*/
       }
   //if(spec=="shms")charged=getCharge("al",angle,mom);

   TH1F *hed, *hey, *hez, *hexp, *heyp, *hexfp, *heyfp, *hexpfp, *heypfp, *hew2, *heq2, *hexb, *heerr, *hed_stat, *hew2_stat, *heq2_stat;
   TH2F *hexptarVyptar, *hexVy, *hexpVyp, *hexVxp, *heypVy, *heyptarVytar;
   if(tgt!="c" && dummySub)
   {
     //if(simpleScale)dummyFile="al"+angle+"deg"+mom+"_no"; 
     TFile *fdum=new TFile(Form("worksim/%s_%sscal_1_dataYield.root",kindummy.c_str(),tgt.c_str()));

     if(!fdum->IsOpen())return;
     //*****Dummy Histos *****
     hed=(TH1F*)fdum->Get("hdd");
     hed_stat=(TH1F*)hed->Clone();
     //     heerr=(TH1F*)fdum->Get("herr");
     heerr=(TH1F*)fdum->Get("herr_pt2pt");
     hey=(TH1F*)fdum->Get("hyd");
     hez=(TH1F*)fdum->Get("hzd");
     hexp=(TH1F*)fdum->Get("hxpd");
     heyp=(TH1F*)fdum->Get("hypd");
     hexfp=(TH1F*)fdum->Get("hxfp");
     heyfp=(TH1F*)fdum->Get("hyfp");
     hexpfp=(TH1F*)fdum->Get("hxpfp");
     heypfp=(TH1F*)fdum->Get("hypfp");
     hew2=(TH1F*)fdum->Get("hw2d_calc2");
     hew2_stat=(TH1F*)hew2->Clone();
     heq2=(TH1F*)fdum->Get("hq2d_calc");
     heq2_stat=(TH1F*)heq2->Clone();
     hexb=(TH1F*)fdum->Get("hxb");
     hexptarVyptar=(TH2F*)fdum->Get("xptarVyptar");
     hexVy=(TH2F*)fdum->Get("xVy");
     hexpVyp=(TH2F*)fdum->Get("xpVyp");
     hexVxp=(TH2F*)fdum->Get("xVxp");
     heypVy=(TH2F*)fdum->Get("ypVy");
     heyptarVytar=(TH2F*)fdum->Get("yptarVytar");


     hed->SetName("hed");
     hed_stat->SetName("hed_stat");
     heerr->SetName("heerr");
     hey->SetName("hey");
     hez->SetName("hez");
     hexp->SetName("hexp");
     heyp->SetName("heyp");
     hexfp->SetName("hexfp");
     heyfp->SetName("heyfp");
     hexpfp->SetName("hexpfp");
     heypfp->SetName("heypfp");
     hew2->SetName("hew2");
     hew2_stat->SetName("hew2_stat");
     heq2->SetName("heq2");
     heq2_stat->SetName("heq2_stat");
     hexb->SetName("hexb");
     hexptarVyptar->SetName("hexptarVyptar");
     hexVy->SetName("hexVy");
     hexpVyp->SetName("hexpVyp");
     hexVxp->SetName("hexVxp");
     heypVy->SetName("heypVy");
     heyptarVytar->SetName("heyptarVytar");

     if(rebin){
       hed->Rebin(3);
       hed_stat->Rebin(3);
       heerr->Rebin(3);
       heerr->Scale(1/3.);
       hew2->Rebin(3);
       hew2_stat->Rebin(3);
       heq2->Rebin(3);
       heq2_stat->Rebin(3);
     }
     //=============================
     // add point to point errors to statisical
     //=============================
     heerr->Divide(hed);
     for(int i=0;i<nbins;i++){
       double content=hed->GetBinContent(i);
       double statErr=hed->GetBinError(i)/content;
       double ptErr=heerr->GetBinContent(i);
       double total=sqrt(statErr*statErr+ptErr*ptErr)*content;
       if(content!=0){
	 //	 cout<< "Stat: "<<statErr<<"Pt2pt: "<<ptErr<<"Total: "<<total<<endl;
	 hed->SetBinError(i,total);
       }
     }

     nbins=hew2->GetNbinsX();
     for(int i=0;i<nbins;i++){
       double content=hew2->GetBinContent(i);
       double ptErr=heerr->GetBinContent(30);
       if(rebin)ptErr=heerr->GetBinContent(10);
       double statErr=hew2->GetBinError(i)/content;
       double total=sqrt(statErr*statErr+ptErr*ptErr)*content;
       if(content!=0){
	 hew2->SetBinError(i,total);
	 //     cout<< "Stat: "<<statErr<<"Pt2pt: "<<ptErr<<"Total: "<<total<<endl;
       } 
     }

     nbins=heq2->GetNbinsX();
     for(int i=0;i<nbins;i++){
       double content=heq2->GetBinContent(i);
       double ptErr=heerr->GetBinContent(30);
       if(rebin)ptErr=heerr->GetBinContent(10);
       double statErr=heq2->GetBinError(i)/content;
       double total=sqrt(statErr*statErr+ptErr*ptErr)*content;
       if(content!=0){
	 heq2->SetBinError(i,total);
	 //     cout<< "Stat: "<<statErr<<"Pt2pt: "<<ptErr<<"Total: "<<total<<endl;
       }
     }

     hed->Scale(1./charged);
     hed_stat->Scale(1./charged);
     hey->Scale(1./charged);
     hez->Scale(1./charged);
     hexp->Scale(1./charged);
     heyp->Scale(1./charged);
     hexfp->Scale(1./charged);
     heyfp->Scale(1./charged);
     hexpfp->Scale(1./charged);
     heypfp->Scale(1./charged);
     hew2->Scale(1./charged);
     hew2_stat->Scale(1./charged);
     heq2->Scale(1./charged);
     heq2_stat->Scale(1./charged);
     hexb->Scale(1./charged);
     hexptarVyptar->Scale(1./charged);
     hexVy->Scale(1./charged);
     hexpVyp->Scale(1./charged);
     hexVxp->Scale(1./charged);
     heypVy->Scale(1./charged);
     heyptarVytar->Scale(1./charged);
   }
      if(tgt!="c" && dummySub)cout << "Before scaling dummy hdd="<<  hdd->GetBinContent(30) << "  and hed= " << hed->GetBinContent(30) <<"  and hsd= " << hsd->GetBinContent(30) <<endl;

 if(tgt!="c" && dummySub && simpleScale)
   {
     
     if(tgt=="h"){   
       hed->Scale(1/3.789);
       hey->Scale(1/3.789);
       hez->Scale(1/3.789);
       hexp->Scale(1/3.789);
       heyp->Scale(1/3.789);
       hew2->Scale(1/3.789);
       heq2->Scale(1/3.789);
       hexb->Scale(1/3.789);

       //hed->Scale(.296);
       //       hey->Scale(.296);
       //       hexp->Scale(.296);
       //       heyp->Scale(.296);
       //       hew2->Scale(.296);
     }
     if(tgt=="d"){
       hed->Scale(1/4.063);
       hey->Scale(1/4.063);
       hez->Scale(1/4.063);
       hexp->Scale(1/4.063);
       heyp->Scale(1/4.063);
       hew2->Scale(1/4.063);
       heq2->Scale(1/4.063);
       hexb->Scale(1/4.063);
     }
   }
    
 if(tgt!="c" && dummySub){ 
   cout << "Before dummy subtraction hdd="<<  hdd->GetBinContent(30) <<  "  and hed= " << hed->GetBinContent(30) <<"  and hsd= " << hsd->GetBinContent(30) <<endl;

   // Dummy subtraction
   hsd->Add(hed,-1);
   hsd_stat->Add(hed_stat,-1);
   hsy->Add(hey,-1);
   hsz->Add(hez,-1);
   hsxp->Add(hexp,-1);
   hsyp->Add(heyp,-1);
   hsxfp->Add(hexfp,-1);
   hsyfp->Add(heyfp,-1);
   hsxpfp->Add(hexpfp,-1);
   hsypfp->Add(heypfp,-1);
   hsw2->Add(hew2,-1);
   hsw2_stat->Add(hew2_stat,-1);
   hsq2->Add(heq2,-1);
   hsq2_stat->Add(heq2_stat,-1);
   hsxb->Add(hexb,-1);
   hsxptarVyptar->Add(hexptarVyptar,-1);
   hsxVy->Add(hexVy,-1);
   hsxpVyp->Add(hexpVyp,-1);
   hsxVxp->Add(hexVxp,-1);
   hsypVy->Add(heypVy,-1);
   hsyptarVytar->Add(heyptarVytar,-1);

   cout << "After dummy subtraction hdd="<<  hdd->GetBinContent(30) <<  "  and hed= " << hed->GetBinContent(30) <<"  and hsd= " << hsd->GetBinContent(30) <<endl;

 }

 //====================================
 // Positron run normalized data yields
 //====================================

 TH1F *hpd, *hpy, *hpz, *hpxp, *hpyp, *hpxfp, *hpyfp, *hpxpfp, *hpypfp, *hpw2, *hpq2, *hpxb, *hperr, *hpd_stat, *hpw2_stat, *hpq2_stat;
 TH2F *hpxptarVyptar, *hpxVy, *hpxpVyp, *hpxVxp, *hpypVy, *hpyptarVytar;
 Float_t chargep = 0;

 if(positronSub) {
   if(tgt=="loop3") chargep=getHMSCharge(kin+"_LH2_pos",1);
   else chargep=getHMSCharge(kintgt+"_pos",1);
       
   
   TFile *fpos=new TFile(Form("worksim/%s_pos_1_dataYield.root",kintgt.c_str()));
   if(tgt=="loop3") fpos=new TFile(Form("worksim/%s_LH2_pos_1_dataYield.root",kin.c_str()));

   if(!fpos->IsOpen())return;
   //*****Positron Histos *****
   hpd=(TH1F*)fpos->Get("hdd");
   hpd_stat=(TH1F*)hed->Clone();
   //     heerr=(TH1F*)fpos->Get("herr");
   hperr=(TH1F*)fpos->Get("herr_pt2pt");
   hpy=(TH1F*)fpos->Get("hyd");
   hpz=(TH1F*)fpos->Get("hzd");
   hpxp=(TH1F*)fpos->Get("hxpd");
   hpyp=(TH1F*)fpos->Get("hypd");
   hpxfp=(TH1F*)fpos->Get("hxfp");
   hpyfp=(TH1F*)fpos->Get("hyfp");
   hpxpfp=(TH1F*)fpos->Get("hxpfp");
   hpypfp=(TH1F*)fpos->Get("hypfp");
   hpw2=(TH1F*)fpos->Get("hw2d_calc2");
   hpw2_stat=(TH1F*)hpw2->Clone();
   hpq2=(TH1F*)fpos->Get("hq2d_calc");
   hpq2_stat=(TH1F*)hpq2->Clone();
   hpxb=(TH1F*)fpos->Get("hxb");
   hpxptarVyptar=(TH2F*)fpos->Get("xptarVyptar");
   hpxVy=(TH2F*)fpos->Get("xVy");
   hpxpVyp=(TH2F*)fpos->Get("xpVyp");
   hpxVxp=(TH2F*)fpos->Get("xVxp");
   hpypVy=(TH2F*)fpos->Get("ypVy");
   hpyptarVytar=(TH2F*)fpos->Get("yptarVytar");
   
   
   hpd->SetName("hpd");
   hpd_stat->SetName("hpd_stat");
   hperr->SetName("hperr");
   hpy->SetName("hpy");
   hpz->SetName("hpz");
   hpxp->SetName("hpxp");
   hpyp->SetName("hpyp");
   hpxfp->SetName("hpxfp");
   hpyfp->SetName("hpyfp");
   hpxpfp->SetName("hpxpfp");
   hpypfp->SetName("hpypfp");
   hpw2->SetName("hpw2");
   hpw2_stat->SetName("hpw2_stat");
   hpq2->SetName("hpq2");
   hpq2_stat->SetName("hpq2_stat");
   hpxb->SetName("hpxb");
   hpxptarVyptar->SetName("hpxptarVyptar");
   hpxVy->SetName("hpxVy");
   hpxpVyp->SetName("hpxpVyp");
   hpxVxp->SetName("hpxVxp");
   hpypVy->SetName("hpypVy");
   hpyptarVytar->SetName("hpyptarVytar");
   
   if(rebin){
     hpd->Rebin(3);
     hpd_stat->Rebin(3);
     hperr->Rebin(3);
     hperr->Scale(1/3.);
     hpw2->Rebin(3);
     hpw2_stat->Rebin(3);
     hpq2->Rebin(3);
     hpq2_stat->Rebin(3);
   }
     //=============================
     // add point to point errors to statisical
     //=============================
     hperr->Divide(hpd);
     for(int i=0;i<nbins;i++){
       double content=hpd->GetBinContent(i);
       double statErr=hpd->GetBinError(i)/content;
       double ptErr=hperr->GetBinContent(i);
       double total=sqrt(statErr*statErr+ptErr*ptErr)*content;
       if(content!=0){
	 //	 cout<< "Stat: "<<statErr<<"Pt2pt: "<<ptErr<<"Total: "<<total<<endl;
	 hpd->SetBinError(i,total);
       }
     }

     nbins=hpw2->GetNbinsX();
     for(int i=0;i<nbins;i++){
       double content=hpw2->GetBinContent(i);
       double ptErr=hperr->GetBinContent(30);
       if(rebin)ptErr=hperr->GetBinContent(10);
       double statErr=hpw2->GetBinError(i)/content;
       double total=sqrt(statErr*statErr+ptErr*ptErr)*content;
       if(content!=0){
	 hpw2->SetBinError(i,total);
	 //     cout<< "Stat: "<<statErr<<"Pt2pt: "<<ptErr<<"Total: "<<total<<endl;
       } 
     }

     nbins=hpq2->GetNbinsX();
     for(int i=0;i<nbins;i++){
       double content=hpq2->GetBinContent(i);
       double ptErr=hperr->GetBinContent(30);
       if(rebin)ptErr=hperr->GetBinContent(10);
       double statErr=hpq2->GetBinError(i)/content;
       double total=sqrt(statErr*statErr+ptErr*ptErr)*content;
       if(content!=0){
	 hpq2->SetBinError(i,total);
	 //     cout<< "Stat: "<<statErr<<"Pt2pt: "<<ptErr<<"Total: "<<total<<endl;
       }
     }

     hpd->Scale(1./chargep);
     hpd_stat->Scale(1./chargep);
     hpy->Scale(1./chargep);
     hpz->Scale(1./chargep);
     hpxp->Scale(1./chargep);
     hpyp->Scale(1./chargep);
     hpxfp->Scale(1./chargep);
     hpyfp->Scale(1./chargep);
     hpxpfp->Scale(1./chargep);
     hpypfp->Scale(1./chargep);
     hpw2->Scale(1./chargep);
     hpw2_stat->Scale(1./chargep);
     hpq2->Scale(1./chargep);
     hpq2_stat->Scale(1./chargep);
     hpxb->Scale(1./chargep);
     hpxptarVyptar->Scale(1./chargep);
     hpxVy->Scale(1./chargep);
     hpxpVyp->Scale(1./chargep);
     hpxVxp->Scale(1./chargep);
     hpypVy->Scale(1./chargep);
     hpyptarVytar->Scale(1./chargep);
       
   cout << "Before positron subtraction hsd="<<  hsd->GetBinContent(30) <<  "  and hpd= " << hpd->GetBinContent(30) << endl;

   // Positron subtraction
   hsd->Add(hpd,-1);
   hsd_stat->Add(hpd_stat,-1);
   hsy->Add(hpy,-1);
   hsz->Add(hpz,-1);
   hsxp->Add(hpxp,-1);
   hsyp->Add(hpyp,-1);
   hsxfp->Add(hpxfp,-1);
   hsyfp->Add(hpyfp,-1);
   hsxpfp->Add(hpxpfp,-1);
   hsypfp->Add(hpypfp,-1);
   hsw2->Add(hpw2,-1);
   hsw2_stat->Add(hpw2_stat,-1);
   hsq2->Add(hpq2,-1);
   hsq2_stat->Add(hpq2_stat,-1);
   hsxb->Add(hpxb,-1);
   hsxptarVyptar->Add(hpxptarVyptar,-1);
   hsxVy->Add(hpxVy,-1);
   hsxpVyp->Add(hpxpVyp,-1);
   hsxVxp->Add(hpxVxp,-1);
   hsypVy->Add(hpypVy,-1);
   hsyptarVytar->Add(hpyptarVytar,-1);

   cout << "After positron subtraction hsd="<<  hsd->GetBinContent(30) <<  "  and hpd= " << hpd->GetBinContent(30) << endl;

 }
   

 cout<<"After subtracting dummy";
 if(positronSub) cout << " and positrons";
 cout << endl;
 cout <<"d data="<<hsd->Integral()<<endl;
 cout <<"y data="<<hsy->Integral()<<endl;
 cout <<"z data="<<hsy->Integral()<<endl;
 cout <<"yp data="<<hsyp->Integral()<<endl;
 cout <<"xp data="<<hsxp->Integral()<<endl;
 cout <<"w2 data="<<hsw2->Integral()<<endl;
 cout <<"q2 data="<<hsq2->Integral()<<endl;
 cout <<"xb data="<<hsxb->Integral()<<endl;

 cout<<"After boiling correction"<<endl;
 hsd->Scale(1./densityCorr);
 hsd_stat->Scale(1./densityCorr); 
 hsy->Scale(1./densityCorr);
 hsz->Scale(1./densityCorr);
 hsyp->Scale(1./densityCorr);
 hsxp->Scale(1./densityCorr);
 hsxfp->Scale(1./densityCorr);
 hsyfp->Scale(1./densityCorr);
 hsxpfp->Scale(1./densityCorr);
 hsypfp->Scale(1./densityCorr);
 hsw2->Scale(1./densityCorr); 
 hsw2_stat->Scale(1./densityCorr); 
 hsq2->Scale(1./densityCorr);
 hsq2_stat->Scale(1./densityCorr);
 hsxb->Scale(1./densityCorr);
 hsxptarVyptar->Scale(1./densityCorr);
 hsxVy->Scale(1./densityCorr);
 hsxpVyp->Scale(1./densityCorr);
 hsxVxp->Scale(1./densityCorr);
 hsypVy->Scale(1./densityCorr);
 hsyptarVytar->Scale(1./densityCorr);

 cout<<"After applying boiling correction"<<endl;
 cout <<"d data="<<hsd->Integral()<<endl;
 cout <<"y data="<<hsy->Integral()<<endl;
 cout <<"z data="<<hsz->Integral()<<endl;
 cout <<"yp data="<<hsyp->Integral()<<endl;
 cout <<"xp data="<<hsxp->Integral()<<endl; 
 cout <<"w2 data="<<hsw2->Integral()<<endl;
 cout <<"q2 data="<<hsq2->Integral()<<endl;
 cout <<"xb data="<<hsxb->Integral()<<endl;
 
  TH1F *hrd=(TH1F*)hsd->Clone();
  TH1F *hrd_stat=(TH1F*)hsd_stat->Clone();
  hrd->SetName("hrd");
  hrd_stat->SetName("hrd_stat");
  //  RATIO DATA/MC
  hrd->Divide(hmd);
  hrd_stat->Divide(hmd);

  TH2F *hrxptarVyptar=(TH2F*)hsxptarVyptar->Clone(); //technically a subtraction, not a ratio
  TH2F *hmxptarVyptarCopy=(TH2F*)hmxptarVyptar->Clone();
  hrxptarVyptar->SetName("hrxptarVyptar");
  hrxptarVyptar->SetTitle("Data-MC, X'_{tar} (mr) vs Y'_{tar} (mr)");
  hrxptarVyptar->Scale(1./hrxptarVyptar->Integral());
  hmxptarVyptarCopy->Scale(1./hmxptarVyptarCopy->Integral());
  hrxptarVyptar->Add(hmxptarVyptarCopy,-1);

  TH2F *hryptarVytar=(TH2F*)hsyptarVytar->Clone();
  TH2F *hmyptarVytarCopy=(TH2F*)hmyptarVytar->Clone();
  hryptarVytar->SetName("hryptarVytar");
  hryptarVytar->SetTitle("Data-MC Y'_{tar} (mr) vs Y_{tar} (cm)");
  hryptarVytar->Scale(1./hryptarVytar->Integral());
  hmyptarVytarCopy->Scale(1./hmyptarVytarCopy->Integral());
  hryptarVytar->Add(hmyptarVytarCopy,-1);

  TH2F *hrxVy=(TH2F*)hsxVy->Clone();
  TH2F *hmxVyCopy=(TH2F*)hmxVy->Clone();
  hrxVy->SetName("hrxVy");
  hrxVy->SetTitle("Data-MC X_{fp} (cm) vs Y_{fp} (cm)");
  hrxVy->Scale(1./hrxVy->Integral());
  hmxVyCopy->Scale(1./hmxVyCopy->Integral());
  hrxVy->Add(hmxVyCopy,-1);

  TH2F *hrxpVyp=(TH2F*)hsxpVyp->Clone();
  TH2F *hmxpVypCopy=(TH2F*)hmxpVyp->Clone();
  hrxpVyp->SetName("hrxpVyp");
  hrxpVyp->SetTitle("Data-MC X'_{fp} (rad) vs Y'_{fp} (rad)");
  hrxpVyp->Scale(1./hrxpVyp->Integral());
  hmxpVypCopy->Scale(1./hmxpVypCopy->Integral());
  hrxpVyp->Add(hmxpVypCopy,-1);

  TH2F *hrxVxp=(TH2F*)hsxVxp->Clone();
  TH2F *hmxVxpCopy=(TH2F*)hmxVxp->Clone();
  hrxVxp->SetName("hrxVxp");
  hrxVxp->SetTitle("Data-MC X_{fp} (cm) vs X'_{fp} (rad)");
  hrxVxp->Scale(1./hrxVxp->Integral());
  hmxVxpCopy->Scale(1./hmxVxpCopy->Integral());
  hrxVxp->Add(hmxVxpCopy,-1);

  TH2F *hrypVy=(TH2F*)hsypVy->Clone();
  TH2F *hmypVyCopy=(TH2F*)hmypVy->Clone();
  hrypVy->SetName("hrypVy");
  hrypVy->SetTitle("Data-MC Y'_{fp} (rad) vs Y_{fp} (cm)");
  hrypVy->Scale(1./hrypVy->Integral());
  hmypVyCopy->Scale(1./hmypVyCopy->Integral());
  hrypVy->Add(hmypVyCopy,-1);


 //  Foramatting
 hrd->SetTitle("Ratio Data/MC");
 hsd->SetTitle("dp/p (%)");
 hmy->SetTitle("Y_{tar} (cm)");
 hmz->SetTitle("Z_{react} (cm)");
 hsxp->SetTitle("X'_{tar} (mr)");
 hsyp->SetTitle("Y'_{tar} (mr)");
 hsxfp->SetTitle("X_{fp} (cm)");
 hsyfp->SetTitle("Y_{fp} (cm)");
 hsxpfp->SetTitle("X'_{fp} (rad)");
 hsypfp->SetTitle("Y'_{fp} (rad)");
 hsw2->SetTitle("W^{2} (GeV^{2})");
 hsq2->SetTitle("Q^{2} (GeV^{2})");
 hsxb->SetTitle("x_{B}");
 hsxptarVyptar->SetTitle("Data X'_{tar} (mr) vs Y'_{tar} (mr)");
 hmxptarVyptar->SetTitle("MC X'_{tar} (mr) vs Y'_{tar} (mr)");
 hsxVy->SetTitle("Data X_{fp} (cm) vs Y_{fp} (cm)");
 hmxVy->SetTitle("MC X_{fp} (cm) vs Y_{fp} (cm)");
 hsxpVyp->SetTitle("Data X'_{fp} (rad) vs Y'_{fp} (rad)");
 hmxpVyp->SetTitle("MC X'_{fp} (rad) vs Y'_{fp} (rad)");
 hsxVxp->SetTitle("Data X_{fp} (cm) vs X'_{fp} (rad)");
 hmxVxp->SetTitle("MC X_{fp} (cm) vs X'_{fp} (rad)");
 hsypVy->SetTitle("Data Y'_{fp} (rad) vs Y_{fp} (cm)");
 hmypVy->SetTitle("MC Y'_{fp} (rad) vs Y_{fp} (cm)");
 hsyptarVytar->SetTitle("Data Y'_{tar} (mr) vs Y_{tar} (cm)");
 hmyptarVytar->SetTitle("MC Y'_{tar} (mr) vs Y_{tar} (cm)");

 hdd->SetLineColor(kBlack);
 hdy->SetLineColor(kBlack);
 hdz->SetLineColor(kBlack);
 hdxp->SetLineColor(kBlack);
 hdyp->SetLineColor(kBlack);
 hdw2->SetLineColor(kBlack);
 hdq2->SetLineColor(kBlack);
 hdxb->SetLineColor(kBlack);

 hmd->SetLineColor(kRed);
 hmy->SetLineColor(kRed);
 hmz->SetLineColor(kRed);
 hmxp->SetLineColor(kRed);
 hmyp->SetLineColor(kRed);
 hmxfp->SetLineColor(kRed);
 hmyfp->SetLineColor(kRed);
 hmxpfp->SetLineColor(kRed);
 hmypfp->SetLineColor(kRed);
 hmw2->SetLineColor(kRed);
 hmq2->SetLineColor(kRed);
 hmxb->SetLineColor(kRed);

 hmd->SetFillStyle(3002);
 hmd->SetFillColor(kRed);
 hmy->SetFillStyle(3002);
 hmy->SetFillColor(kRed);
 hmz->SetFillStyle(3002);
 hmz->SetFillColor(kRed);
 hmxp->SetFillStyle(3002);
 hmxp->SetFillColor(kRed);
 hmyp->SetFillStyle(3002);
 hmyp->SetFillColor(kRed);
 hmxfp->SetFillStyle(3002);
 hmxfp->SetFillColor(kRed);
 hmyfp->SetFillStyle(3002);
 hmyfp->SetFillColor(kRed);
 hmxpfp->SetFillStyle(3002);
 hmxpfp->SetFillColor(kRed);
 hmypfp->SetFillStyle(3002);
 hmypfp->SetFillColor(kRed);
 hmw2->SetFillStyle(3002);
 hmw2->SetFillColor(kRed);
 hmq2->SetFillStyle(3002);
 hmq2->SetFillColor(kRed);
 hmxb->SetFillStyle(3002);
 hmxb->SetFillColor(kRed);

 hsd->SetMarkerStyle(21);
 hsy->SetMarkerStyle(21);
 hsz->SetMarkerStyle(21);
 hsxp->SetMarkerStyle(21);
 hsyp->SetMarkerStyle(21);
 hsxfp->SetMarkerStyle(21);
 hsyfp->SetMarkerStyle(21);
 hsxpfp->SetMarkerStyle(21);
 hsypfp->SetMarkerStyle(21);
 hsw2->SetMarkerStyle(21);
 hsq2->SetMarkerStyle(21);
 hsxb->SetMarkerStyle(21);

 hsd->SetMarkerSize(.5);
 hsy->SetMarkerSize(.5);
 hsz->SetMarkerSize(.5);
 hsxp->SetMarkerSize(.5);
 hsyp->SetMarkerSize(.5);
 hsxfp->SetMarkerSize(.5);
 hsyfp->SetMarkerSize(.5);
 hsxpfp->SetMarkerSize(.5);
 hsypfp->SetMarkerSize(.5);
 hsw2->SetMarkerSize(.5);
 hsq2->SetMarkerSize(.5);
 hsxb->SetMarkerSize(.5);

 hsd->SetLineColor(kBlue);
 hsy->SetLineColor(kBlue);
 hsz->SetLineColor(kBlue);
 hsxp->SetLineColor(kBlue);
 hsyp->SetLineColor(kBlue);
 hsxfp->SetLineColor(kBlue);
 hsyfp->SetLineColor(kBlue);
 hsxpfp->SetLineColor(kBlue);
 hsypfp->SetLineColor(kBlue);
 hsw2->SetLineColor(kBlue);
 hsq2->SetLineColor(kBlue);
 hsxb->SetLineColor(kBlue);

 hsd->SetMarkerColor(kBlue);
 hsy->SetMarkerColor(kBlue);
 hsz->SetMarkerColor(kBlue);
 hsxp->SetMarkerColor(kBlue);
 hsyp->SetMarkerColor(kBlue);
 hsxfp->SetMarkerColor(kBlue);
 hsyfp->SetMarkerColor(kBlue);
 hsxpfp->SetMarkerColor(kBlue);
 hsypfp->SetMarkerColor(kBlue);
 hsw2->SetMarkerColor(kBlue);
 hsq2->SetMarkerColor(kBlue);
 hsxb->SetMarkerColor(kBlue);

 if(tgt!="c" && dummySub)
   {
     hed->SetLineColor(kMagenta);
     hey->SetLineColor(kMagenta);
     hez->SetLineColor(kMagenta);
     hexp->SetLineColor(kMagenta);
     heyp->SetLineColor(kMagenta);
     hexfp->SetLineColor(kMagenta);
     heyfp->SetLineColor(kMagenta);
     hexpfp->SetLineColor(kMagenta);
     heypfp->SetLineColor(kMagenta);
     hew2->SetLineColor(kMagenta);
     heq2->SetLineColor(kMagenta);
     hexb->SetLineColor(kMagenta);
     
     hed->SetFillStyle(3003);
     hed->SetFillColor(kMagenta);
     hey->SetFillStyle(3003);
     hey->SetFillColor(kMagenta);
     hez->SetFillStyle(3003);
     hez->SetFillColor(kMagenta);
     hexp->SetFillStyle(3003);
     hexp->SetFillColor(kMagenta);
     heyp->SetFillStyle(3003);
     heyp->SetFillColor(kMagenta);
     hexfp->SetFillStyle(3003);
     hexfp->SetFillColor(kMagenta);
     heyfp->SetFillStyle(3003);
     heyfp->SetFillColor(kMagenta);
     hexpfp->SetFillStyle(3003);
     hexpfp->SetFillColor(kMagenta);
     heypfp->SetFillStyle(3003);
     heypfp->SetFillColor(kMagenta);
     hew2->SetFillStyle(3003);
     hew2->SetFillColor(kMagenta);
     heq2->SetFillStyle(3003);
     heq2->SetFillColor(kMagenta);
     hexb->SetFillStyle(3003);
     hexb->SetFillColor(kMagenta);
   }

 if(positronSub)
   {
     hpd->SetLineColor(kGreen+2);
     hpy->SetLineColor(kGreen+2);
     hpz->SetLineColor(kGreen+2);
     hpxp->SetLineColor(kGreen+2);
     hpyp->SetLineColor(kGreen+2);
     hpxfp->SetLineColor(kGreen+2);
     hpyfp->SetLineColor(kGreen+2);
     hpxpfp->SetLineColor(kGreen+2);
     hpypfp->SetLineColor(kGreen+2);
     hpw2->SetLineColor(kGreen+2);
     hpq2->SetLineColor(kGreen+2);
     hpxb->SetLineColor(kGreen+2);
     
     hpd->SetFillStyle(3003);
     hpd->SetFillColor(kGreen+2);
     hpy->SetFillStyle(3003);
     hpy->SetFillColor(kGreen+2);
     hpz->SetFillStyle(3003);
     hpz->SetFillColor(kGreen+2);
     hpxp->SetFillStyle(3003);
     hpxp->SetFillColor(kGreen+2);
     hpyp->SetFillStyle(3003);
     hpyp->SetFillColor(kGreen+2);
     hpxfp->SetFillStyle(3003);
     hpxfp->SetFillColor(kGreen+2);
     hpyfp->SetFillStyle(3003);
     hpyfp->SetFillColor(kGreen+2);
     hpxpfp->SetFillStyle(3003);
     hpxpfp->SetFillColor(kGreen+2);
     hpypfp->SetFillStyle(3003);
     hpypfp->SetFillStyle(kGreen+2);
     hpw2->SetFillStyle(3003);
     hpw2->SetFillColor(kGreen+2);
     hpq2->SetFillStyle(3003);
     hpq2->SetFillColor(kGreen+2);
     hpxb->SetFillStyle(3003);
     hpxb->SetFillColor(kGreen+2);
   }

 hrd->GetYaxis()->SetRangeUser(0.9,1.1); 
 // hrd->GetYaxis()->SetRangeUser(0.8,1.20); 
 // hsw2->GetXaxis()->SetRangeUser(-5,15); 
 // hsw2->GetXaxis()->SetRangeUser(0,15); 
 // hsw2->GetXaxis()->SetRangeUser(8,15); 
 hsd->GetXaxis()->SetRangeUser(-11,23); 
 hrd->GetXaxis()->SetRangeUser(-11,23); 
 if(spec=="hms")
   {
 hsd->GetXaxis()->SetRangeUser(-10,10); 
 hrd->GetXaxis()->SetRangeUser(-10,10); 
   }
 hsxp->GetXaxis()->SetRangeUser(-100,100); 
 hsyp->GetXaxis()->SetRangeUser(-50,50);
 hsxpfp->GetXaxis()->SetRangeUser(-0.1,0.1);
 hsypfp->GetXaxis()->SetRangeUser(-0.05,0.05);
 hmy->GetXaxis()->SetRangeUser(-5,5); 
 if(tgt=="c") hmy->GetXaxis()->SetRangeUser(-1.5,1.5); 
 hmz->GetXaxis()->SetRangeUser(-8,8);
 // hsy->GetXaxis()->SetRangeUser(-5,5); 

 cout << "After formatting"<<endl;
 cout <<"d data="<<hsd->Integral()<<endl;
 cout <<"y data="<<hsy->Integral()<<endl;
 cout <<"z data="<<hsz->Integral()<<endl;
 cout <<"yp data="<<hsyp->Integral()<<endl;
 cout <<"xp data="<<hsxp->Integral()<<endl;
 cout <<"w2 data="<<hsw2->Integral()<<endl;
 cout <<"q2 data="<<hsq2->Integral()<<endl;
 cout <<"xb data="<<hsxb->Integral()<<endl;

 cout <<"d mc="<<hmd->Integral()<<endl;
 cout <<"y mc="<<hmy->Integral()<<endl;
 cout <<"z mc="<<hmz->Integral()<<endl;
 cout <<"yp mc="<<hmyp->Integral()<<endl;
 cout <<"xp mc="<<hmxp->Integral()<<endl;
 cout <<"w2 mc="<<hmw2->Integral()<<endl;
 cout <<"q2 mc="<<hmq2->Integral()<<endl;
 cout <<"xb mc="<<hmxb->Integral()<<endl;

 cout <<"d data/mc="<<hsd->Integral()/hmd->Integral()<<endl;
 cout <<"y data/mc="<<hsy->Integral()/hmy->Integral()<<endl;
 cout <<"z data/mc="<<hsz->Integral()/hmz->Integral()<<endl;
 cout <<"yp data/mc="<<hsyp->Integral()/hmyp->Integral()<<endl;
 cout <<"xp data/mc="<<hsxp->Integral()/hmxp->Integral()<<endl;
 cout <<"w2 data/mc="<<hsw2->Integral()/hmw2->Integral()<<endl;
 cout <<"q2 data/mc="<<hsq2->Integral()/hmq2->Integral()<<endl;
 cout <<"xb data/mc="<<hsxb->Integral()/hmxb->Integral()<<endl;

 Double_t fact=hsd->Integral()/hmd->Integral();
 // fact=1;
 
 if (DRAW==1)
   {
     if(scale_em)
       {
	 hsd->Scale(1/fact);
	 hsy->Scale(1/fact);
	 hsz->Scale(1/fact);
	 hsxp->Scale(1/fact);
	 hsyp->Scale(1/fact);
	 //	 hsw2->Scale(1/fact);
	 //      hsq2->Scale(1/fact);
	 //      hsxb->Scale(1/fact);
       }
     // Drawing
     TCanvas *c1=new TCanvas("c1","c1",900,600);
     //TCanvas *c1=new TCanvas("c1","c1",900,300);
     TCanvas *c2=new TCanvas("c2","c2",900,600);
     TCanvas *c3=new TCanvas("c3","c3",900,600);
     TCanvas *c4=new TCanvas("c4","c4",900,600);
     TCanvas *c5=new TCanvas("c5","c5",900,600);
     TCanvas *c6=new TCanvas("c6","c6",900,600);
     c1->Divide(3,2);
     //c1->Divide(3,1);
     c2->Divide(3,2);
     c3->Divide(3,2);
     c4->Divide(3,2);
     c5->Divide(3,2);
     c6->Divide(3,2);
     c1->cd(5);
     //c1->cd(2);
     hsd->Draw("E");
     hmd->Draw("HIST E same");
     hsd->GetYaxis()->SetRangeUser(0.,1.1*max(hsd->GetMaximum(),hmd->GetMaximum()));
     //fixRange(hsd);
     if(dummySub && drawDummy) hed->Draw("HIST E same");
     if(positronSub) hpd->Draw("HIST E same");
     

     TLegend *leg=new TLegend(.3,.1,.7,.3);

     //     TLegend *leg=new TLegend(.3,.6,.7,.9);  standard

     //     TLegend *leg=new TLegend(.12,.62,.5,.85);

     //     TLegend *leg=new TLegend(.5,.6,.9,.9);
     leg->AddEntry(hmd,"MC","lfp");
     //     leg->AddEntry(hdd,"Data","lfp");
     if(dummySub){
       //leg->AddEntry(hdd,"Data","lfp");
       leg->AddEntry(hsd,"Data-Dummy","lfp");
       if(drawDummy) leg->AddEntry(hed,"Dummy","lfp");
     }
     else leg->AddEntry(hsd,"Data","lfp");
     if(positronSub) leg->AddEntry(hpd,"Positron","lfp");
       //     leg->SetHeader(Form("Scale data/mc=%2.4f",fact));
     c1->cd(6);
     //c1->cd(3);
     hrd->Draw();
     gStyle->SetOptFit(1);
     TF1 *rfit = new TF1("rfit","pol1");
     hrd->Fit("rfit");
     //fixRange(hrd);
     //hrd->Draw();
     leg->Draw("same");
     hrd->GetYaxis()->SetRangeUser(rfit->GetParameter(0)-0.1,rfit->GetParameter(0)+0.1);
     
     c1->cd(1);
     hmz->Draw("HIST E");
     hsz->Draw("E same");
     //fixRange(hsz);
     if(dummySub && drawDummy)hez->Draw("same HIST E");
     if(positronSub)hpz->Draw("same HIST E");

     c1->cd(2);
     hsw2->Draw("E");
     hmw2->Draw("HIST E same");
     fixRange(hsw2);
     if(dummySub && drawDummy)hew2->Draw("same HIST E");
     if(positronSub)hpw2->Draw("same HIST E");
     hsw2->GetYaxis()->SetRangeUser(0.,1.1*max(hsw2->GetMaximum(),hmw2->GetMaximum()));

     c1->cd(3);
     hsq2->Draw("E");
     hmq2->Draw("HIST E same");
     fixRange(hsq2);
     if(dummySub && drawDummy)heq2->Draw("same HIST E");
     if(positronSub)hpq2->Draw("same HIST E");
     hsq2->GetYaxis()->SetRangeUser(0.,1.1*max(hsq2->GetMaximum(),hmq2->GetMaximum()));

     c1->cd(4);
     hsxb->Draw("E");
     hmxb->Draw("HIST E same");
     fixRange(hsxb);
     if(dummySub && drawDummy)hexb->Draw("same HIST E");
     if(positronSub)hpxb->Draw("same HIST E");
     hsxb->GetYaxis()->SetRangeUser(0.,1.1*max(hsxb->GetMaximum(),hmxb->GetMaximum()));

     //     TPaveText *pt=new TPaveText(0.38,.3,.58,.55,"NDC");
     TPaveText *pt=new TPaveText(0.25,.45,.50,.55,"NDC");
     pt->AddText(Form("%s_%i",kintgt.c_str(),listNumber));
     //     pt->AddText("Std; z target 3mm upstream");
     //     pt->AddText("Std; Spec. X' -3mr");
     //     pt->AddText("no_offset ROOTfiles");
     //     pt->SetFillColor(20);
     c1->cd(4);
     //c1->cd(2);
     pt->Draw("BR");
     //c1->SaveAs(Form("%s_%i_ratios_test.pdf",kintgt.c_str(),listNumber));
     
     c2->cd(1);
     hmy->Draw("HIST E");
     hsy->Draw("E same");
     //fixRange(hsy);
     if(dummySub && drawDummy)hey->Draw("same HIST E");
     if(positronSub)hpy->Draw("same HIST E");

     c2->cd(3);
     hsxp->Draw("E");
     hmxp->Draw("HIST E same");
     //fixRange(hsxp);
     if(dummySub && drawDummy)hexp->Draw("same HIST E");
     if(positronSub)hpxp->Draw("same HIST E");
     hsxp->GetYaxis()->SetRangeUser(0.,1.1*max(hsxp->GetMaximum(),hmxp->GetMaximum()));

     c2->cd(2);
     hsyp->Draw("E");
     hmyp->Draw("HIST E same");
     //fixRange(hsyp);
     if(dummySub && drawDummy)heyp->Draw("same HIST E");
     if(positronSub)hpyp->Draw("same HIST E");
     hsyp->GetYaxis()->SetRangeUser(0.,1.1*max(hsyp->GetMaximum(),hmyp->GetMaximum()));
     /*
     //    Figure for write up
     TCanvas *c2=new TCanvas("c2","c2",1200,600);
     c2->Divide(2,1);
     c2->cd(1);
     hsd->GetXaxis()->SetTitle("Delta");
     hsd->SetTitle("Charge Normalized Yield");
     hrd->GetXaxis()->SetTitle("Delta");
     hsd->Draw("E");
     hsd->GetYaxis()->SetRangeUser(0,1.6);
     hdd->Draw("E same");
     hmd->Draw("HIST E same");
     leg->Draw("same");
     if(tgt!="c")hed->Draw("HIST E same");
     pt->Draw("BR");
     c2->cd(2);
     hrd->Draw();
     c2->SaveAs("deltaHistos.pdf");
     */

     c2->cd(4);
     hsyfp->Draw("E");
     hmyfp->Draw("HIST E same");
     fixRange(hsyfp);
     if(dummySub && drawDummy)heyfp->Draw("same HIST E");
     if(positronSub)hpyfp->Draw("same HIST E");
     hsyfp->GetYaxis()->SetRangeUser(0.,1.1*max(hsyfp->GetMaximum(),hmyfp->GetMaximum()));

     c2->cd(6);
     hsxpfp->Draw("E");
     hmxpfp->Draw("HIST E same");
     fixRange(hsxpfp);
     if(dummySub && drawDummy)hexpfp->Draw("same HIST E");
     if(positronSub)hpxpfp->Draw("same HIST E");
     hsxpfp->GetYaxis()->SetRangeUser(0.,1.1*max(hsxpfp->GetMaximum(),hmxpfp->GetMaximum()));

     c2->cd(5);
     hsypfp->Draw("E");
     hmypfp->Draw("HIST E same");
     fixRange(hsypfp);
     if(dummySub && drawDummy)heypfp->Draw("same HIST E");
     if(positronSub)hpypfp->Draw("same HIST E");
     hsypfp->GetYaxis()->SetRangeUser(0.,1.1*max(hsypfp->GetMaximum(),hmypfp->GetMaximum()));

     c3->cd(1);
     hsxfp->Draw("E");
     hmxfp->Draw("HIST E same");
     fixRange(hsxfp);
     if(dummySub && drawDummy)hexfp->Draw("same HIST E");
     if(positronSub)hpxfp->Draw("same HIST E");
     hsxfp->GetYaxis()->SetRangeUser(0.,1.1*max(hsxfp->GetMaximum(),hmxfp->GetMaximum()));
     
     if (dummySub){
       c3->cd(2);
       hdz->Draw("HIST E");
       hdz->SetTitle("z_{react} Data Subtraction");
       hez->Draw("HIST E same");
       if (positronSub) hpz->Draw("HIST E same");
       //hsz->Draw("E same");
       hdz->GetXaxis()->SetRangeUser(-8,8);

       TLegend *leg2 = new TLegend(.6,.8,.9,.9);
       leg2->AddEntry(hdz,"Data","lfp");
       //leg2->AddEntry(hsz,"Data - Dummy","f");
       leg2->AddEntry(hez,"Dummy","lfp");
       if (positronSub) leg2->AddEntry(hpz,"Positron","lfp");
       leg2->Draw("same");
     }

     c4->cd(1);
     hsxptarVyptar->Draw("colz1");

     c4->cd(2);
     hmxptarVyptar->Draw("colz1");

     c4->cd(3);
     hrxptarVyptar->Draw("colz1");

     TCutG *cutg1=new TCutG("cutg1",5);
     cutg1->SetPoint(0,-40.,-100.);
     cutg1->SetPoint(1,-40.,100.);
     cutg1->SetPoint(2,-30.,100.);
     cutg1->SetPoint(3,-30.,-100.);
     cutg1->SetPoint(4,-40.,-100.);
     TH1D *hsxptarVyptarCut1=(TH1D*)hsxptarVyptar->ProjectionY("hsxptarVyptarCut1",0,-1,"[cutg1]");

     TCutG *cutg2=new TCutG("cutg2",5);
     cutg2->SetPoint(0,-30.,-100.);
     cutg2->SetPoint(1,-30.,100.);
     cutg2->SetPoint(2,-20.,100.);
     cutg2->SetPoint(3,-20.,-100.);
     cutg2->SetPoint(4,-30.,-100.);
     TH1D *hsxptarVyptarCut2=(TH1D*)hsxptarVyptar->ProjectionY("hsxptarVyptarCut2",0,-1,"[cutg2]");

     TCutG *cutg3=new TCutG("cutg3",5);
     cutg3->SetPoint(0,-20.,-100.);
     cutg3->SetPoint(1,-20.,100.);
     cutg3->SetPoint(2,-10.,100.);
     cutg3->SetPoint(3,-10.,-100.);
     cutg3->SetPoint(4,-20.,-100.);
     TH1D *hsxptarVyptarCut3=(TH1D*)hsxptarVyptar->ProjectionY("hsxptarVyptarCut3",0,-1,"[cutg3]");

     TCutG *cutg4=new TCutG("cutg4",5);
     cutg4->SetPoint(0,-10.,-100.);
     cutg4->SetPoint(1,-10.,100.);
     cutg4->SetPoint(2,0.,100.);
     cutg4->SetPoint(3,0.,-100.);
     cutg4->SetPoint(4,-10.,-100.);
     TH1D *hsxptarVyptarCut4=(TH1D*)hsxptarVyptar->ProjectionY("hsxptarVyptarCut4",0,-1,"[cutg4]");

     TCutG *cutg5=new TCutG("cutg5",5);
     cutg5->SetPoint(0,0.,-100.);
     cutg5->SetPoint(1,0.,100.);
     cutg5->SetPoint(2,10.,100.);
     cutg5->SetPoint(3,10.,-100.);
     cutg5->SetPoint(4,0.,-100.);
     TH1D *hsxptarVyptarCut5=(TH1D*)hsxptarVyptar->ProjectionY("hsxptarVyptarCut5",0,-1,"[cutg5]");

     TCutG *cutg6=new TCutG("cutg6",5);
     cutg6->SetPoint(0,10.,-100.);
     cutg6->SetPoint(1,10.,100.);
     cutg6->SetPoint(2,20.,100.);
     cutg6->SetPoint(3,20.,-100.);
     cutg6->SetPoint(4,10.,-100.);
     TH1D *hsxptarVyptarCut6=(TH1D*)hsxptarVyptar->ProjectionY("hsxptarVyptarCut6",0,-1,"[cutg6]");

     TCutG *cutg7=new TCutG("cutg7",5);
     cutg7->SetPoint(0,20.,-100.);
     cutg7->SetPoint(1,20.,100.);
     cutg7->SetPoint(2,30.,100.);
     cutg7->SetPoint(3,30.,-100.);
     cutg7->SetPoint(4,20.,-100.);
     TH1D *hsxptarVyptarCut7=(TH1D*)hsxptarVyptar->ProjectionY("hsxptarVyptarCut7",0,-1,"[cutg7]");

     TCutG *cutg8=new TCutG("cutg8",5);
     cutg8->SetPoint(0,30.,-100.);
     cutg8->SetPoint(1,30.,100.);
     cutg8->SetPoint(2,40.,100.);
     cutg8->SetPoint(3,40.,-100.);
     cutg8->SetPoint(4,30.,-100.);
     TH1D *hsxptarVyptarCut8=(TH1D*)hsxptarVyptar->ProjectionY("hsxptarVyptarCut8",0,-1,"[cutg8]");

     c3->cd(3);
     hsxptarVyptarCut1->GetXaxis()->SetRangeUser(-100.,100.);
     hsxptarVyptarCut1->Draw("HIST SAME");
     hsxptarVyptarCut1->SetLineColor(1);
     hsxptarVyptarCut2->Draw("HIST SAME");
     hsxptarVyptarCut2->SetLineColor(2);
     hsxptarVyptarCut3->Draw("HIST SAME");
     hsxptarVyptarCut3->SetLineColor(3);
     hsxptarVyptarCut4->Draw("HIST SAME");
     hsxptarVyptarCut4->SetLineColor(4);
     hsxptarVyptarCut5->Draw("HIST SAME");
     hsxptarVyptarCut5->SetLineColor(5);
     hsxptarVyptarCut6->Draw("HIST SAME");
     hsxptarVyptarCut6->SetLineColor(6);
     hsxptarVyptarCut7->Draw("HIST SAME");
     hsxptarVyptarCut7->SetLineColor(7);
     hsxptarVyptarCut8->Draw("HIST SAME");
     hsxptarVyptarCut8->SetLineColor(8);

     Double_t histmax[8] = {hsxptarVyptarCut1->GetMaximum(),hsxptarVyptarCut2->GetMaximum(),hsxptarVyptarCut3->GetMaximum(),hsxptarVyptarCut4->GetMaximum(),hsxptarVyptarCut5->GetMaximum(),hsxptarVyptarCut6->GetMaximum(),hsxptarVyptarCut7->GetMaximum(),hsxptarVyptarCut8->GetMaximum()};
     hsxptarVyptarCut1->GetYaxis()->SetRangeUser(0.,1.1* *max_element(histmax,histmax+8));
   

     c4->cd(4);
     hsyptarVytar->Draw("colz1");
     c4->cd(5);
     hmyptarVytar->Draw("colz1");    
     c4->cd(6);
     hryptarVytar->Draw("colz1");
     
     c5->cd(1);
     hsxVy->Draw("colz1");
     c5->cd(2);
     hmxVy->Draw("colz1");    
     c5->cd(3);
     hrxVy->Draw("colz1");     
     c5->cd(4);
     hsxpVyp->Draw("colz1");     
     c5->cd(5);
     hmxpVyp->Draw("colz1");
     c5->cd(6);
     hrxpVyp->Draw("colz1");
     
     c6->cd(1);
     hsxVxp->Draw("colz1");    
     c6->cd(2);
     hmxVxp->Draw("colz1");     
     c6->cd(3);
     hrxVxp->Draw("colz1");     
     c6->cd(4);
     hsypVy->Draw("colz1");   
     c6->cd(5);
     hmypVy->Draw("colz1");   
     c6->cd(6);
     hrypVy->Draw("colz1");

     
     c1->Print(Form("%s_%i_ratios_test.pdf(",kintgt.c_str(),listNumber));
     c2->Print(Form("%s_%i_ratios_test.pdf",kintgt.c_str(),listNumber));
     c3->Print(Form("%s_%i_ratios_test.pdf",kintgt.c_str(),listNumber));
     c4->Print(Form("%s_%i_ratios_test.pdf",kintgt.c_str(),listNumber));
     c5->Print(Form("%s_%i_ratios_test.pdf",kintgt.c_str(),listNumber));
     c6->Print(Form("%s_%i_ratios_test.pdf)",kintgt.c_str(),listNumber));
 
   }
 
 TFile *oFile=new TFile(Form("%s_%i_ratios_test.root",kintgt.c_str(),listNumber),"RECREATE");

 hdd->Write("hdd");
 hdd_stat->Write("hdd_stat");
 hdy->Write("hdy");
 hdz->Write("hdz");
 hdxp->Write("hdxp");
 hdyp->Write("hdyp");
 hdxfp->Write("hdxfp");
 hdyfp->Write("hdyfp");
 hdxpfp->Write("hdxpfp");
 hdypfp->Write("hdypfp");
 hdw2->Write("hdw2");
 hdw2_stat->Write("hdw2_stat");
 hdq2->Write("hdq2");
 hdq2_stat->Write("hdq2_stat");
 hdxb->Write("hdxb");
 hdxptarVyptar->Write("hdxptarVyptar");
 hdxVy->Write("hdxVy");
 hdxpVyp->Write("hdxpVyp");
 hdxVxp->Write("hdxVxp");
 hdypVy->Write("hdypVy");
 hdyptarVytar->Write("hdyptarVytar");
 hsys->Write("hsys");
 hsysR->Write("hsysR");
 herr_live->Write("herr_live");
 herr_boil->Write("herr_boil");
 if(dummySub)
   {
     hed->Write("hed");
     hed_stat->Write("hed_stat");
     hey->Write("hey");
     hez->Write("hez");
     hexp->Write("hexp");
     heyp->Write("heyp");
     hexfp->Write("hexfp");
     heyfp->Write("heyfp");
     hexpfp->Write("hexpfp");
     heypfp->Write("heypfp");
     hew2->Write("hew2");
     hew2_stat->Write("hew2_stat");
     heq2->Write("heq2");
     heq2_stat->Write("heq2_stat");
     hexb->Write("hexb");
     hexptarVyptar->Write("hexptarVyptar");
     hexVy->Write("hexVy");
     hexpVyp->Write("hexpVyp");
     hexVxp->Write("hexVxp");
     heypVy->Write("heypVy");
     heyptarVytar->Write("heyptarVytar");
   }

 if(positronSub)
   {
     hpd->Write("hpd");
     hpd_stat->Write("hpd_stat");
     hpy->Write("hpy");
     hpz->Write("hpz");
     hpxp->Write("hpxp");
     hpyp->Write("hpyp");
     hpxfp->Write("hpxfp");
     hpyfp->Write("hpyfp");
     hpxpfp->Write("hpxpfp");
     hpypfp->Write("hpypfp");
     hpw2->Write("hpw2");
     hpw2_stat->Write("hpw2_stat");
     hpq2->Write("hpq2");
     hpq2_stat->Write("hpq2_stat");
     hpxb->Write("hpxb");
     hpxptarVyptar->Write("hpxptarVyptar");
     hpxVy->Write("hpxVy");
     hpxpVyp->Write("hpxpVyp");
     hpxVxp->Write("hpxVxp");
     hpypVy->Write("hpypVy");
     hpyptarVytar->Write("hpyptarVytar");
   }

 hsd->Write("hsd");
 hsd_stat->Write("hsd_stat");
 hsy->Write("hsy");
 hsz->Write("hsz");
 hsxp->Write("hsxp");
 hsyp->Write("hsyp");
 hsxfp->Write("hsxfp");
 hsyfp->Write("hsyfp");
 hsxpfp->Write("hsxpfp");
 hsypfp->Write("hsypfp");
 hsw2->Write("hsw2");
 hsw2_stat->Write("hsw2_stat");
 hsq2->Write("hsq2");
 hsq2_stat->Write("hsq2_stat");
 hsxb->Write("hsxb");
 hsxptarVyptar->Write("hsxptarVyptar");
 hsxVy->Write("hsxVy");
 hsxpVyp->Write("hsxpVyp");
 hsxVxp->Write("hsxVxp");
 hsypVy->Write("hsypVy");
 hsyptarVytar->Write("hsyptarVytar");

 hmd->Write("hmd");
 hmy->Write("hmy");
 hmz->Write("hmz");
 hmxp->Write("hmxp");
 hmyp->Write("hmyp");
 hmxfp->Write("hmxfp");
 hmyfp->Write("hmyfp");
 hmxpfp->Write("hmxpfp");
 hmypfp->Write("hmypfp");
 hmw2->Write("hmw2");
 hmq2->Write("hmq2");
 hmxb->Write("hmxb");
 hmxptarVyptar->Write("hmxptarVyptar");
 hmxVy->Write("hmxVy");
 hmxpVyp->Write("hmxpVyp");
 hmxVxp->Write("hmxVxp");
 hmypVy->Write("hmypVy");
 hmyptarVytar->Write("hmyptarVytar");

 hrd->Write("hrd");
 hrd_stat->Write("hrd_stat");
 hrxptarVyptar->Write("hrxptarVyptar");
 hrxVy->Write("hrxVy");
 hrxpVyp->Write("hrxpVyp");
 hrxVxp->Write("hrxVxp");
 hrypVy->Write("hrypVy");
 hryptarVytar->Write("hryptarVytar");
 
 oFile->Close();

 cout << "The very end     hdd="<<  hdd->GetBinContent(30);
 if(dummySub) cout << "  and hed= " << hed->GetBinContent(30);
 if(positronSub) cout << "  and hpd= " << hpd->GetBinContent(30);
 cout << "  and hsd= " << hsd->GetBinContent(30) <<endl;
 
 cout<<fixed<<setprecision(4);
 cout <<endl<<"Delta Histigrams Integrals"<<endl;
 cout <<"Only trust this if DRAW=0"<<endl;
 cout << "RawData\t\t";
 if(dummySub)cout << "Dummy\t\t";
 if(positronSub)cout << "Positron\t\t";
 cout << "DummySub\t\tMC"<<endl;
 cout << hdd->Integral()<<"\t";
 if(dummySub)cout << hed->Integral()<<"\t";
 if(positronSub)cout << hpd->Integral()<<"\t";
 cout << hsd->Integral()<<"\t";
 cout << hmd->Integral()<<endl;
 
 return;
}

void ratiosvTime() {

  TGraphErrors *gh = new TGraphErrors();
  TGraphErrors *gd = new TGraphErrors();
  
  
  fstream file;
  file.open("ratios_summary.txt", ios::in);

  Int_t npointh=0, npointd=0;
  
  while(1){
    Double_t time, yield, err;
    string word, target;
    file >> word >> target >> word >> word >> time >> yield >> word >> err;
    if(target=="LH2"||target=="loop3"){
      gh->SetPoint(npointh, time, yield);
      gh->SetPointError(npointh, 0, err);
      npointh++;
    }
    if(target=="LD2"){
      gd->SetPoint(npointd, time, yield);
      gd->SetPointError(npointd, 0, err);
      npointd++;
    }
    if(file.eof()) break;
  }

  file.close();

  TCanvas *ch = new TCanvas();
  gh->Draw("AP");
  gh->SetTitle("Hydrogen DIS Yield Over Time");
  gh->SetMarkerStyle(8);
  gh->GetXaxis()->SetRangeUser(0, 240);
  gh->GetYaxis()->SetRangeUser(0, 1.1);
  gh->GetXaxis()->SetTitle("Time (Days)");
  gh->GetYaxis()->SetTitle("Ratio Data/Predicted MC Yield");

  TLine *lh1 = new TLine(74, 0, 74, 1.1);
  lh1->SetLineColor(kBlack);
  lh1->SetLineWidth(2);
  lh1->Draw();

  TLine *lh2 = new TLine(108, 0, 108, 1.1);
  lh2->SetLineColor(kBlack);
  lh2->SetLineWidth(2);
  lh2->Draw();
  
  TLine *lh3 = new TLine(211, 0, 211, 0.925);
  lh3->SetLineColor(kRed);
  lh3->SetLineWidth(2);
  lh3->Draw();

  TLatex *hsad = new TLatex();
  hsad->SetNDC();
  hsad->SetTextSize(0.05);
  hsad->DrawLatex(0.35, 0.7, "SAD");


  gh->Fit("pol1", "", "", 0, 210);
  gStyle->SetOptFit(1);

  TCanvas *cd = new TCanvas();
  gd->Draw("AP");
  gd->SetTitle("Deuterium DIS Yield Over Time");
  gd->SetMarkerStyle(8);
  gd->GetXaxis()->SetRangeUser(0, 240);
  gd->GetYaxis()->SetRangeUser(0, 1.1);
  gd->GetXaxis()->SetTitle("Time (Days)");
  gd->GetYaxis()->SetTitle("Ratio Data/Predicted MC Yield");

  TLine *ld1 = new TLine(74, 0, 74, 1.1);
  ld1->SetLineColor(kBlack);
  ld1->SetLineWidth(2);
  ld1->Draw();

  TLine *ld2 = new TLine(108, 0, 108, 1.1);
  ld2->SetLineColor(kBlack);
  ld2->SetLineWidth(2);
  ld2->Draw();

  TLatex *dsad = new TLatex();
  dsad->SetNDC();
  dsad->SetTextSize(0.05);
  dsad->DrawLatex(0.35, 0.7, "SAD");

  gd->Fit("pol1", "", "", 0, 210);
  
  return;
}
