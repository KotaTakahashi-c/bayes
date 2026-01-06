#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

double CalcMean( double data[] , int n );
double CalcSampleVar( double data[] , int n );
double CalcStudentTSp( double s1 , int n1, double s2, int n2 );
double CalcStudentTDOF( double s1 , int n1, double s2, int n2 );
void freq_calc_ppm()
{
  double Batch1Uranium[12] = { 13.2 , 13.8, 8.7 , 9.0 , 8.6, 9.9, 14.2 , 9.7 , 10.7 , 8.3 , 8.5 , 9.2 };
  double Batch2Uranium[8] = { 8.9, 9.1 , 8.3 , 6.0 , 7.7 , 9.9 , 9.9 , 8.9 };
  int    n1 = 12 ;
  double mean1  = CalcMean( Batch1Uranium , n1 );
  double Sp1    = CalcSampleVar( Batch1Uranium, n1 );
  int    n2 = 8 ;
  double mean2  = CalcMean( Batch2Uranium , n2 );
  double Sp2    = CalcSampleVar( Batch2Uranium, n2 );
  double StudentTSp = CalcStudentTSp( Sp1 , n1 , Sp2 , n2 );
  double dof = CalcStudentTDOF( Sp1, n1 , Sp2, n2 );
  double T = (mean1-mean2) / sqrt(StudentTSp);
  double pval = TMath::Student( T , dof );

  cout << "p value : " << pval << endl;


}

double CalcStudentTSp( double s1 , int n1 , double s2 , int n2 ){
  double Sp = s1 / n1 ;
  Sp += s2/n2;

  return Sp;
}
double CalcStudentTDOF( double s1, int n1, double s2, int n2 ){
  double numerator = pow( CalcStudentTSp(s1, n1, s2, n2),2.0);
  double denom = pow(s1/n1,2.)/(n1-1);
  denom +=pow(s2/n2,2.)/(n2-1);
  double nu = numerator/denom;

  return nu;
}
double CalcMean( double data[], int n){
  unsigned i = 0;
  double mean = 0.;
  for(i=0 ; i < n ; i++)
    mean +=  data[i];
  mean /= (double) n;

  return mean;
}
double CalcSampleVar(double data[], int n){
  double mean = CalcMean(data , n);
  double Sp = 0.;
  for( unsigned i = 0 ; i<n ; i++)
    Sp += pow( data[i]-mean , 2);
  Sp /= (double) (n-1);

  return Sp;
}
			       
  
