double CalcMean( double data[] , int n );
double CalcSampleVar( double data[] , int n );
double CalcStudentTSp( double s1 , int n1, double s2, int n2 );
double CalcStudentTDOF( double s1 , int n1, double s2, int n2 );

void freq_solve_radioactivity_ppm()
{

  /* 
   * Super-Kamiokande (Super-K) is now dissolving Gd2(SO4)3 into its water to observe neutrons. 
   * Neutron capture on Gd creates a cascade of mulitple gamma rays with a total energy of 
   * about 8 MeV. This requires multiple tons of the gadolinium compound.
   * The compound may be contaminated with uranium, whose decay products are a background for 
   * the experiment. It is important to have miminal, uniform backgrounds, so quality control is important.
   * 
   * The company supplying the gadolinium claims that all batches (100 kg each) are made the same way 
   * and therefore have the same contamination.  
   *
   * Super-K measured the background from two batches described below.
   *
   * Do these batches have the same *average* uranium contamination? 
   * You can assume there is negligible error on the individual measurements.
   * 
   */

   // 12 samples were measured from Batch1 ( units: ppm )
   double Batch1Uranium[12] = { 13.2 , 13.8, 8.7 , 9.0 , 8.6, 9.9, 14.2 , 9.7 , 10.7 , 8.3 , 8.5 , 9.2 }; 


   // 8 samples were measured from Batch2 ( units: ppm ) 
   double Batch2Uranium[8] = { 8.9, 9.1 , 8.3 , 6.0 , 7.7 , 9.9 , 9.9 , 8.9 };


   int    n1 = 12 ;
   double mean1  = CalcMean( Batch1Uranium , n1 );
   double Sp1    = CalcSampleVar( Batch1Uranium, n1 );

   int    n2 = 8 ;
   double mean2  = CalcMean( Batch2Uranium , n2 );
   double Sp2    = CalcSampleVar( Batch2Uranium, n2 );

 
   double StudentTSp = CalcStudentTSp( Sp1 , n1 , Sp2 , n2 );
   double dof = CalcStudentTDOF( Sp1, n1 , Sp2, n2 );

   // assumes difference in mu1 and mu2 is zero
   double T = (mean1-mean2) / sqrt(StudentTSp);

   double pval = TMath::Student( T, dof );

   //printf(" mean1: %d %f \n", mean1, mean1  ); 
   cout << "---------------------------" << endl;
   cout << " Mean1: " << mean1 << endl;
   cout << "   Sp1: " << Sp1   << endl;
   cout << "---------------------------" << endl;
   cout << "Mean2: " << mean2 << endl;
   cout << "   Sp2: " << Sp2   << endl;
   cout << endl;
   cout << endl;

   cout << "---------------------------" << endl;
   cout << " StudentT Sp : " << StudentTSp << endl;
   cout << " StudentT DOF: " << dof << endl;
   cout << " StudentT t  : " << T   << endl;
   cout << "---------------------------" << endl;
   cout << "Two sided p-value: " << endl;
   cout << "  pval: " << pval << endl;

}

double CalcStudentTSp( double s1 , int n1, double s2, int n2 )
{
   double Sp = s1 /n1 ;
   Sp += s2/n2;

   return Sp;
}

double CalcStudentTDOF( double s1 , int n1, double s2, int n2 )
{
   double numerator = pow( CalcStudentTSp( s1, n1, s2, n2 ), 2.0 );
   
// 10^15
//  10 * 10 * 10 ... 
// pow( 10, 15) ; 
// 1.41415 = sqrt(2) ; 
// 1.414 = pow( 2, 0.5 );


   double denom =  pow( s1/n1 , 2.)/(n1-1);
          denom += pow( s2/n2 , 2.)/(n2-1);

   double nu = numerator / denom;

   return nu;
}


double CalcMean( double data[] , int n )
{
   unsigned i = 0 ;
   double mean = 0.;
   // mean calculation
   for( i = 0 ; i < n ; i++ ) 
     mean += data[i] ; 
   mean /= (double) n ;

  return mean;

}


double CalcSampleVar( double data[] , int n )
{

  double mean = CalcMean( data , n );
  double Sp = 0.;

  for( unsigned i = 0 ; i < n ; i++ ) 
    Sp += pow( data[i] - mean , 2.);

  Sp /= (double) (n - 1 );

  return Sp;
}
