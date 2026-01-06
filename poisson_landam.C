{
  TRandom3*r=new TRandom3(0);
  TH1D *h1=new TH1D ("h1","Poisson",100,0,100);
  TH1D *h2=new TH1D ("h2","Poisson",100,0,100);
  TH1D *h3=new TH1D ("h3","Poisson",100,0,100);
  double x;
  double y;
  int i;
  for(i=0;i<10000;i++){
    x=r->Poisson(5.0);
    y=r->Poisson(50.0);
    h1->Fill(x+y);
    h2->Fill(x);
    h3->Fill(y);
  }
}
