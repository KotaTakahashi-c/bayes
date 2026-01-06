{
  TH1F * h1=(TH1F*)_file0->Get("GausHist1d");
  h1->Draw("ep");
  h1->Fit("gaus");
}
