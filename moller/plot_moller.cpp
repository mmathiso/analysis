using namespace std;

void moller_all() {

  ifstream file;
  file.open("moller_output.txt");
  //file.open("moller_output_improvederrors.txt");
  string word;

  Int_t day;
  Int_t npoint = 0;
  Double_t pol;
  Double_t errtmp;
  Double_t polerr_up;
  Double_t polerr_down;

  TGraphAsymmErrors *g = new TGraphAsymmErrors();
  
  while(file.is_open()==1){
    file >> day >> word >> word >> pol >> errtmp;
    //file >> day >> word >> pol >> errtmp;
    if(errtmp > 0.) {
      polerr_up = errtmp;
      file >> polerr_down;
    }
    else {
      polerr_down = errtmp;
      file >> polerr_up;
    }

    if(file.eof())break;

    g->SetPoint(npoint, day, pol);
    g->SetPointError(npoint, 0.5, 0.5, abs(polerr_down), abs(polerr_up) );
    npoint++;
    
  }

  TGraphAsymmErrors *gClone = (TGraphAsymmErrors*)g->Clone();
  
  TCanvas *c = new TCanvas();
  g->SetFillColor(kBlue);
  g->SetFillStyle(3001);
  g->GetYaxis()->SetRangeUser(0,100);
  g->GetXaxis()->SetRangeUser(0,260);
  g->SetTitle("Polarization over time");
  g->GetXaxis()->SetTitle("Time [days]");
  g->GetYaxis()->SetTitle("Polarization [%]");
  g->SetMarkerColor(kBlue);
  g->SetMarkerStyle(8);
  g->SetMarkerSize(0.5);
  g->Draw("a2");
  g->Draw("px same");

  Double_t evtdays[18] = {47.5, 50.5, 58.5, 60.5, 62.5, 75.5, 77.5, 90.5, 108.5, 123.5, 150.5, 177.5, 185.5, 207.5, 220.5, 236.5, 241.5, 242.5};
    //{47.1, 50.7, 58.8, 60.8, 62.1, 75.1, 77.3, 90.8, 108.8, 123.9, 150.9, 177.8, 185.0, 208.0, 220.9, 236.9, 241.8, 245.9};
  //{51.5, 54.5, 62.5, 64.5, 66.5, 79.5, 81.5, 94.5, 112.5, 127.5, 154.5, 181.5, 189.5, 211.5, 224.5, 240.5, 245.5, 246.5};
  Int_t evttype[18] = {1, 4, 3, 5, 1, 1, 6, 1, 5, 3, 1, 3, 7, 1, 3, 3, 2, 2};
  TLine *l[18];

  for (Int_t i = 0; i < 18; i++){
    l[i] = new TLine(evtdays[i], 0, evtdays[i], 100);
    
    if(evttype[i]==1) l[i]->SetLineColor(kBlack);
    if(evttype[i]==2) {
      l[i]->SetLineColor(kBlack);
      l[i]->SetLineStyle(2);
    }
    if(evttype[i]==3) {
      l[i]->SetLineColor(kBlack);
      l[i]->SetLineStyle(4);
    }
    if(evttype[i]==4) l[i]->SetLineColor(kRed);
    if(evttype[i]==5) l[i]->SetLineColor(kGreen+2);
    if(evttype[i]==6) l[i]->SetLineColor(kOrange);
    if(evttype[i]==7) l[i]->SetLineColor(kMagenta+2);

    l[i]->Draw("same");
  }

  TLegend *leg = new TLegend();
  leg->AddEntry(l[0],"Wien angle change","l");
  leg->AddEntry(l[17],"Pass change","l");
  leg->AddEntry(l[2],"Wien + pass change","l");
  leg->AddEntry(l[1],"Vacuum incident","l");
  leg->AddEntry(l[3],"Heat and reactivation","l");
  leg->AddEntry(l[6],"Kr processing/new cathode","l");
  leg->AddEntry(l[12],"Spot move","l");
  leg->Draw();
  
  
}

void moller(Int_t IHWPstate = 0) {
  //0 -> IHWP OUT
  //1 -> IHWP IN
  TGraphErrors *g;
  TCanvas *c;
  const Int_t nruns = 3;
  Int_t runNumberIn[nruns] = {1930, 1931, 1932};
  Int_t runNumberOut[nruns] = {1934, 1936, 1937};
  Double_t polIn[nruns] = {-84.89, -84.51, -85.73};
  Double_t polOut[nruns] = {85.26, 84.33, 86.11};
  Double_t polErrIn[nruns] = {0.65, 0.72, 0.72};
  Double_t polErrOut[nruns] = {0.88, 0.69, 0.72};
  TF1 *fit;

  g = new TGraphErrors();


  if(IHWPstate) {
    for (Int_t i = 0; i < nruns; i++) {
      g->SetPoint(i, runNumberIn[i], polIn[i]);
      g->SetPointError(i, 0, polErrIn[i]);
    }
  }

  else {
    for (Int_t i = 0; i < nruns; i++) {
      g->SetPoint(i, runNumberOut[i], polOut[i]);
      g->SetPointError(i, 0, polErrOut[i]);
    }
  }

  if (IHWPstate) fit = new TF1("fit", "pol0", runNumberIn[0], runNumberIn[nruns-1]);
  else fit = new TF1("fit", "pol0", runNumberOut[0], runNumberOut[nruns-1]);
  g->Fit("fit","R");
  gStyle->SetOptFit(1);

  c = new TCanvas();
  g->Draw("AP");
  if(IHWPstate) g->SetTitle("IHWP=IN;Run;Polarization (%)");
  else g->SetTitle("IHWP=OUT;Run;Polarization (%)");
  g->SetMarkerStyle(20);
  
}
