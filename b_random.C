{
  TRandom3*r=new TRandom3(0);
  TH1D *h1=new TH1D ("h1","Binomial",100,0,300);
  TH1D *h2=new TH1D ("h2","Binomial",100,0,300);
  TH1D *h3=new TH1D ("h3","Binomial",100,0,300);
  double x;
  double y;
  int i;
  for(i=0;i<10000;i++){
    x=r->Binomial(100,0.5);
    y=r->Binomial(300,0.5);
    h1->Fill(x+y);
    h2->Fill(x);
    h3->Fill(y);
  }
  h1->Draw();
  h2->Draw("same");
  h3->Draw("same");
  
}
