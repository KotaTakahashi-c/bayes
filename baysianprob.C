{
  TRandom3*r=new TRandom3(0);
  TH1D *h=new TH1D("h","Gaus",100,0,20);
  TH1D *h2=new TH1D("h2","Gaus"1050,0,20);
  TH1D *h3=new TH1D("h3","Gaus",100,0,20);
  double x;
  double y;
  int i;
  for(i=0;i<10000;i++){
    x=r->Gaus(3.0,1.0);
    y=r->Gaus(10.0,1.5);
    h->Fill(x+y);
    h2->Fill(x);
    h3->Fill(y);
  }
}
