{
  TH1F*h=(TH1F*)_file0->Get("GausHist1d");
  h->SetMarkerColor(kRed);
  h->SetMarkerStyle(21);
  h->SetMarkerSize(0.3);
  h->Draw("ep");
}
