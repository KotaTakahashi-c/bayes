/// 
//
//  20250609 rvw 
//
//
//


double uniform_sample( TRandom3 *, int );
double uniform_gaus( TRandom3 *, int );
double uniform_gaus_fixed( TRandom3 * r , int sample );
double uniform_gaus_pois( TRandom3 * r , int sample );
double landau( TRandom3 * r , int sample );

int method = 3;


void clt_draw()
{
  int nTrials = 100000 ; // number of times average is taken 
  const int nSamples = 10  ;
  unsigned i,j ;

  TCanvas * cmain = new TCanvas("cmain", "--Main Canvas--", 1600, 1200 );
  cmain->SetFillColor(0);
  cmain->Divide(  3 , 4 );

  TRandom3 * rr = new TRandom3(0);
 
  int nBins = 100;
  float lo  = -1.0;
  float hi  = 2.0;

  TH1D * h = new TH1D("h", "", nBins , lo , hi );
  TH1D * SampleDist[ nSamples]; 
  
  stringstream ss; 
  for( i = 0 ; i < nSamples ; i++ )
  {
     ss.str(""); ss << "hSample_" << i ;
     SampleDist[i] = new TH1D( ss.str().c_str() , "", 1000, -2.0, 2.0 );
     SampleDist[i]->SetLineColor( i+1 );
     SampleDist[i]->SetFillColor( i+1 );
     SampleDist[i]->SetLineWidth( 3 );
     cout << ss.str() << endl;
  }


  for( i = 0 ; i < nTrials ; i++ ) {
    
     double sum = 0.0; 
     double c; 
     for( j = 0 ; j < nSamples ; j++ ) {

        if (method == 1 ) c = uniform_sample( rr, j );
        if (method == 2 ) c = uniform_gaus( rr, j );
        if (method == 3 ) c = uniform_gaus_fixed( rr, j );
        if (method == 4 ) c = uniform_gaus_pois( rr, j );
        if (method == 5 ) c = landau( rr, j );

        SampleDist[j]->Fill( c );
        sum += c;
     }

     sum /= nSamples;

     h->Fill( sum );
  }
  
  
  for( j = 0 ; j < nSamples ; j++ ) {
     cmain->cd(j+1);
     SampleDist[j]->Draw();
  }

  TVirtualPad * p = cmain->cd( nSamples+1 );
  p->SetLogy(0);
  h->Draw();

  h->Fit("gaus");


}


double uniform_sample( TRandom3 * r , int sample ) {
   return r->Uniform(0.,1.0);
}


double uniform_gaus( TRandom3 * r , int sample ) {
   if ( r->Uniform() > 0.5 ) 
     return r->Uniform(0.,1.0);
   else 
     return r->Gaus(0.,0.5);
}
 
double uniform_gaus_fixed( TRandom3 * r , int sample ) {
   if( sample < 4 )
     return r->Uniform(0.,1.0);
   else 
     return r->Gaus(0.,0.5);
}


double uniform_gaus_pois( TRandom3 * r , int sample ) {
    if ( sample < 4 )
     return -r->Uniform(0.,1.0);

   double c = r->Uniform() ;
   if( c < 0.25  )
     return r->Uniform(0.,1.0);
   else if ( c < 0.75 )
     return -r->Exp(0.3);
   else 
     return r->Gaus(0.,0.5);
}

double uniform_gaus_pois_fixed( TRandom3 * r , int sample ) {
   if( sample < 4 )
     return r->Uniform(0.,1.0);
   else if (sample < 8 )
     return r->Exp(0.3);
   else 
     return r->Gaus(0.,0.5);
}

double landau( TRandom3 * r , int sample )
{
   return r->Landau(0., 0.1 );
}
