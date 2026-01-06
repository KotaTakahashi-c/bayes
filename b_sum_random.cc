{
  TRandom3*r2=new TRandom3(0);
  TH1D *h4 =new TH1D ("h4","Binomial",100,0,300);
  double z;
  int i;
  for(i=0;i<10000;i++){
    z=r->Binomial(400,0.5);
    h4->Fill(z);
  }
  h4->Draw("same");

}
			  
