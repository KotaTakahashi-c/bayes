{
  TRandom3*r1=new TRandom3(0);
  TH1D *h1=new TH1D ("h1","centrallimit",10000,0,150);
  double sum=0;
  int i;
    for (i=0;i<10000;i++){
      double x=r1->Gaus(100,1.0);
      sum =sum + x;
      
      h1-Fill(x);
    }
    h1->Fit("gaus");
    
    
