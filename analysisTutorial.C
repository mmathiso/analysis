#include "Read_xy_file.C"

Double_t getCounts(TH1F *h, Int_t minBin, Int_t maxBin) {
  Double_t counts=0;

  for(Int_t i=minBin; i<=maxBin; i++){
    counts += h->GetBinContent(i);
  }
  
  return counts;
}

Double_t getMean(TH1F *h, Int_t minBin, Int_t maxBin) {
  Double_t mean=0, sum=0;

  Double_t counts = getCounts(h, minBin, maxBin);
  for(Int_t i=minBin; i<=maxBin; i++){
    sum += (i*h->GetBinContent(i));
  }

  mean = sum/counts;

  return mean;
}

Double_t getMean2(TH1F *h, Int_t minBin, Int_t maxBin) {
  Double_t mean2=0, sum=0;

  Double_t counts = getCounts(h, minBin, maxBin);
  for(Int_t i=minBin; i<=maxBin; i++){
    sum += (i*i*h->GetBinContent(i));
  }

  mean2 = sum/counts;

  return mean2;
}

Double_t getRMS(TH1F *h, Int_t minBin, Int_t maxBin) {
  Double_t RMS=0;
  Double_t mean2 = getMean2(h, minBin, maxBin);
  Double_t mean = getMean(h, minBin, maxBin);

  RMS = sqrt(mean2 - mean*mean); 

  return RMS;
}

Double_t getErrMean(TH1F *h, Int_t minBin, Int_t maxBin) {
  Double_t errMean=0;
  Double_t RMS = getRMS(h, minBin, maxBin);
  Double_t counts = getCounts(h, minBin, maxBin);

  errMean = RMS/sqrt(counts);

  return errMean;
}
