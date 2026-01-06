double sigL = 2.0  ; // two channels
double muL  = 37.0 ;  //channel number of signal predicted by M1
double sigN = 1.0  ; // mK , channel noise
//double gT0  = -4.0  ; // mK
//double gT1  = 4.0; // mK
double gT0  = 0.1  ; // mK
double gT1  = 100.0; // mK
//double gT1  = 100.0; // mK

double Ch0  = 1.0    ;
double Ch1  = 64.001 ; 


double M1( double x, double T, double mu, double sigma) 
{
  return T*TMath::Exp( -1.0 * pow(x - mu,2) / (2.0* pow(sigma, 2)) );
}


// for an input data set h and an assumed temperature T
double Likelihood_M1( TH1D * h , double T , double mu = muL ) 
{
   double llh = 1.0;
 
   double norm = 1./ ( sigN * sqrt(2.*3.14159) );
  
   for( unsigned i = 1 ; i <= h->GetNbinsX() ; i++ )
   {
      double d  = h->GetBinContent(i);
      double f  = h->GetBinLowEdge(i); 
      double TF = M1( f, T , mu , sigL ); 

      llh *= norm * TMath::Exp( -1.0 * pow(d - TF,2) / (2*pow(sigN,2) ) );
   } 

   return llh;
}

// for an input data set h and an assumed temperature T
double Likelihood_M2( TH1D * h ) 
{
   double llh = 1.0;
 
   double norm = 1./ ( sigN * sqrt(2.*3.14159) );
  
   for( unsigned i = 1 ; i <= h->GetNbinsX() ; i++ )
   {
      double d  = h->GetBinContent(i);
      llh *= norm * TMath::Exp( -1.0 * pow(d,2) / (2*pow(sigN,2) ) );
   } 

   return llh;
}


double margllh_M1_uniform( TH1D * h , double T0, double T1 )
{
   double prior = 1.0 / ( T1 - T0 );

   //step size
   double step = (T1 - T0)/ 10000.0;
     
   double T = T0;
   double integral = 0.0;
   while( T <= T1 )
   {
      integral += step * prior * Likelihood_M1( h , T );
      T += step ;
   }
   
   return integral;
} 

double full_marg_M1_uniform( TH1D * h , double T0, double T1 , double line0, double line1 )
{
   double prior = 1.0 / ( T1 - T0 );

   double Ch_prior = 1.0 / ( line1 - line0 );

   //step size
   double step    = (T1 - T0)/ 10000.0;
   double Ch_step = 1.0;
     
   double T = T0;
   double Ch = line0;
   double integral = 0.0;
   while( T <= T1 )
   {
     Ch = line0;
     while( Ch <= line1 )
    {
      integral += Ch_step * step * prior * Ch_prior * Likelihood_M1( h , T , Ch );
      T  += step ;
      Ch += Ch_step;
     }

   } 
   
   return integral;
} 



double jeffreys( double T, double T0 , double T1 )
{
    return 1.0 / ( T * TMath::Log( T1 / T0 ) );

    //modified at a=0.1
    //double a = 0.1;
    //return 1.0 / ( (T-a) * TMath::Log( 1.0 + T1 / a ) );
}


double margllh_M1_jeffreys( TH1D * h , double T0, double T1 )
{

   //step size
   double step = (T1 - T0)/ 10000.0;
     
   double T = T0;
   double integral = 0.0;
   while( T <= T1 )
   {
      double prior = jeffreys( T, T0 , T1 );
      integral += step * prior * Likelihood_M1( h , T );
      T += step ;
   }

   return integral;
} 


double full_marg_M1_jeffreys( TH1D * h , double T0, double T1, double line0, double line1 )
{

   //step size
   double step     = (T1 - T0)/ 10000.0;
   double Ch_prior = 1.0 / ( line1 - line0 ); 
   double Ch_step  = 1.0 ;
   double Ch = line0;
     
   double T = T0;
   double integral = 0.0;
   while( T <= T1 )
   {
     Ch = line0;
     while( Ch <= line1 )
     {
        double prior = jeffreys( T, T0 , T1 );
        integral += Ch_step * Ch_prior * step * prior * Likelihood_M1( h , T , Ch );
        T  += step ;
        Ch += Ch_step ;
     }
   }

   return integral;
} 

void bayes_solve_temp_m1_zemi()
{
   // rvw start 
   gStyle->SetOptStat(0);
 

   TCanvas * c1 = new TCanvas("c1","", 1200, 800 );
   c1->SetFillColor(0);
   c1->Divide(2,2);
 
   // Questions 
   /*
      64 frequency channels have been measured in units of mK.
      There are two models, M1 and M2.

      M1 predicts a new Gaussian signal line with width \sigma = 2 channels, but the strength (in mK) is not predicted.
      Noise in each channel is known to be 1.0mK

      M2 predicts no such signal - the data is only noise.

     -)  Plot graph of each data set 
     -)  Compute Odds Ratio O_{12} for M2 relative to M_2 
         Assume M1 predicts the signal at Ch. 37 
         Do this for both a Uniform prior and Jeffrey's prior for the strength of M1's signal.
     -)  How does the Odds Ratio change if M1 does not predict at signal at Ch. 37
     -)  What is the posterior probability of both models

   */


   int NChannel = 64 ;   
 
    // Data Set 2
     double strength[64]  = { 1.420 , 0.468, 0.762, -1.312,  2.029, 0.086 , 1.249 , -0.368 , -0.657 , -1.294 , 0.235 , -1.92, -0.269 , 0.827 , -0.685 , -0.702 ,
                            -0.937, 1.331, -1.772, -0.530, 0.330 , 1.205 , 1.613, 0.300, -0.046, -0.026 , -0.519 , 0.924 , 0.230 , 0.877, -0.650 ,-1.004 , 
                            0.248 , -1.169, 0.915, 1.113, 1.463, 2.732, 0.571, 0.865 , -0.849 , -0.171 , 1.031, 1.105, -0.344, -0.087, -0.351 , 1.248 , 
                            0.001 , 0.360, -0.497, -0.072 , 1.094 , -1.425 , 0.283 , -1.526 , -1.174 , -0.558, 1.282 , -0.384 , -0.120 , -0.187 , 0.646 , 0.399 }; 
  


   TH1D * spectrum = new TH1D( "spectrum","", NChannel, 1, NChannel+1 );

   for( unsigned i = 0 ; i < NChannel ; i++ ) 
     spectrum->SetBinContent(i+1 , strength[i] );


// a) 
   spectrum->SetMarkerStyle(24);
   spectrum->GetYaxis()->SetTitle("Signal strength [mK]");
   spectrum->GetXaxis()->SetTitle("Frequency [ch]" );

   c1->cd(1);
   spectrum->Draw("PL");
   
   //mK
   TH1D * llh = new TH1D("llh", "Likelihood P(D | M1, T ) ", 500, 0.0 , 5.0 );
   llh->GetXaxis()->SetTitle("T [mK]");
   llh->GetYaxis()->SetTitle("llh M1");

   double maxLLH = -100.0;
   double maxT   = 0.0;
   for( unsigned i = 1 ; i <= llh->GetNbinsX() ; i++ ) 
   {
      double T = llh->GetBinLowEdge(i);
      double l = Likelihood_M1( spectrum, T);
      llh->SetBinContent(i , l);
 
      if ( l > maxLLH ) { maxLLH = l ; maxT = T ; }
   } 
  
   cout << "Max LLH: " << maxLLH << " at T: " << maxT << endl;   
   c1->cd(2);

   llh->Draw("");
 
   cout << "Max LLH: " << maxLLH << " at T: " << maxT << endl;   
   c1->cd(2);
  

   // rvw
   TH1D * pT_unif = new TH1D("pT_unif", "M1 Posterior Signal Strength ", 500,  gT0 , 5.0 + gT0 ); 
   TH1D * pT_jeff = new TH1D("pT_jeff", "M1 Posteior Signal Strength " , 500,  gT0 , 5.0 + gT0 ); 

   pT_jeff->GetXaxis()->SetTitle("T [mK]");
   pT_unif->GetXaxis()->SetTitle("T [mK]");

   // compute posteriors for two different priors
   for( unsigned i = 1 ; i <= pT_unif->GetNbinsX() ; i++ ) 
   {
      double T      = pT_unif->GetBinLowEdge(i);

      double Jprior = jeffreys( T, gT0 , gT1 );
      double Uprior = 1./( gT1-gT0);
      double l      = Likelihood_M1( spectrum, T);

      cout << l << " " << T << " " << Jprior << " " << Uprior << " " << Jprior * l << endl;
      pT_unif->SetBinContent(i , Uprior * l * 1.0e70);
      pT_jeff->SetBinContent(i , Jprior * l * 1.0e70);

   } 

   /// normalize to equal areas
   double lu = pT_unif->Integral();
   double lj = pT_jeff->Integral();

   pT_unif->Scale( 1.0 / lu );
   pT_jeff->Scale( 1.0 / lj );


   pT_unif->SetLineColor(kRed+2);  
   pT_unif->SetLineStyle(2);
   pT_unif->SetLineWidth(3);
   pT_jeff->SetLineColor(kCyan+2);  
   pT_jeff->SetLineWidth(3);

   c1->cd(3);
   TLegend * leg = new TLegend( 0.7, 0.7, 0.9 , 0.9);
   leg->SetFillColor(0);

   leg->AddEntry( pT_unif , " Uniform Prior " ); 
   leg->AddEntry( pT_jeff , " Jefferey's Prior " ); 

   pT_unif->Draw("C");
   pT_jeff->Draw("Csame");

   leg->Draw();
   
  




   cout << endl;
   cout << endl;
   cout << endl;
   cout << " =============== Assuming Predicted Line at Ch : "  << muL << endl;  

//   b)  Compute posterior p for M1 for Jeffrey's and uniform prior assuming M1 predicts line 
//       at ch 37. Let's take prior range to be 0.1 to 100mK 

    double llhM2 = Likelihood_M2( spectrum ); 
 
    double unif  = margllh_M1_uniform( spectrum , gT0, gT1 );
    double Ounif = unif / maxLLH;
    double OddsU = unif / llhM2 ; 
    double PM1U  = 1./ ( 1.0 + (1.0/OddsU) );

    double jeff = margllh_M1_jeffreys( spectrum, gT0 , gT1 );
    double Ojeff = jeff / maxLLH ;
    double OddsJ = jeff / llhM2 ; 
    double PM1J  = 1./ ( 1.0 + (1.0/OddsJ) );

    cout << "M1 Max LLh            : " << maxLLH << " at T: " << maxT << endl;   
    cout << "M2 LLh                : " << llhM2 << endl;
    cout << endl;
    cout << "M1 Marginal LLh (unif): " << unif  << endl;
    cout << " occam factor         : "    << Ounif    << endl;
    cout << " Odds (M1/M2)         : "    << OddsU    << endl;
    cout << " Posterior Prob       : "    << PM1U << endl;

    cout << endl;
    cout << "M1 Marginal LLh (jeff): " << jeff  << endl;
    cout << " occam factor         : "    << Ojeff << endl;
    cout << " Odds (M1/M2)         : "    << OddsJ    << endl;
    cout << " Posterior Prob       : "    << PM1J << endl;


   cout << " =============== Assuming Different Priors on M1 Line Prediction ========= " << endl;

    unif = full_marg_M1_uniform( spectrum, gT0, gT1, Ch0 , Ch1 );
    Ounif = unif / maxLLH;
    OddsU = unif / llhM2 ; 
    PM1U  = 1./ ( 1.0 + (1.0/OddsU) );

    jeff = full_marg_M1_jeffreys( spectrum, gT0 , gT1 , Ch0, Ch1 );
    Ojeff = jeff / maxLLH ;
    OddsJ = jeff / llhM2 ; 
    PM1J  = 1./ ( 1.0 + (1.0/OddsJ) );

    cout << "M2 LLh                : " << llhM2 << endl;
    cout << endl;
    cout << "M1 Marginal LLh (unif): " << unif  << endl;
    cout << " occam factor         : "    << Ounif    << endl;
    cout << " Odds (M1/M2)         : "    << OddsU    << endl;
    cout << " Posterior Prob       : "    << PM1U << endl;

    cout << endl;
    cout << "M1 Marginal LLh (jeff): " << jeff  << endl;
    cout << " occam factor         : "    << Ojeff << endl;
    cout << " Odds (M1/M2)         : "    << OddsJ    << endl;
    cout << " Posterior Prob       : "    << PM1J << endl;


}
