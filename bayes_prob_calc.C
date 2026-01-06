#include <iostream>
#include <vector>
#include <cmath>
#include "TH1D.h"
#include "TCanvas.h"
#include "TLine.h"

using namespace std;
using namespace TMath;
//parameters
double sigL = 2.  ;
double muL=37. ;
double sigN = 1. ;
double gT0 = 0.1 ;
double gT1 = 100. ;
double Ch0 = 1. ;
double Ch1 = 64.001;

//functions
double M1(double x, double T, double mu,double sigma);
double jeffreys(double T, double T0, double T1);
double Likelihood_M1(TH1D*h, double T, double mu);
double Likelihood_M2(TH1D*h);
double margllh_M1_uniform(TH1D*h, double T0, double T1);
double margllh_M1_jeffreys(TH1D*h, double T0, double T1);
double full_margllh_M1_uniform(TH1D*h, double T0, double T1, double line0, double line1);
double full_margllh_M1_jeffreys(TH1D*h, double T0, double T1, double line0, double line1);

//answer
void bayes_prob_calc(){
  //Canvas seting
  gStyle->SetOptStat(0);
  TCanvas * c1 = new TCanvas("c1","graph of each data set", 1200, 800 );
  c1->SetFillColor(0);

  //1 plot
  int NChannel = 64;
  const vector<double> strength = {1.420, 0.468, 0.763, -1.312, 2.029, 0.086, 1.249, -0.368, -0.657, -1.294, 0.235, -1.92, -0.269, 0.827, -0.685, -0.702, -0.937, 1.331, -1.772, -0.530, 0.330 , 1.205 , 1.613, 0.300, -0.046, -0.026 , -0.519 , 0.924 , 0.230 ,0.877, -0.650 ,-1.004 ,0.248 , -1.169, 0.915, 1.113, 1.463, 2.732, 0.571, 0.865 , -0.849 , -0.171 , 1.031, 1.105, -0.344, -0.087, -0.351 , 1.248 , 0.001 , 0.360, -0.497, -0.072 , 1.094 , -1.425 , 0.283 , -1.526 , -1.174 , -0.558, 1.282 , -0.384 , -0.120, -0.187 , 0.646 , 0.399};
  TH1D*spectrum = new TH1D("spectrum", "", strength.size(), 1, strength.size()+1);
  int bin_index = 1;
  for (const double value : strength){
    spectrum->SetBinContent(bin_index, value);
    bin_index++;
  }
  spectrum->SetMarkerStyle(24);
  spectrum->GetYaxis()->SetTitle("Signal strength [mK]");
  spectrum->GetXaxis()->SetTitle("Frequency [ch]" );
  c1->cd(1);
  spectrum->Draw("PL");

  //2 signal at Ch37
  double llhM2=Likelihood_M2(spectrum);//likelihood of M2
  //2-1 uniform
  double unif = margllh_M1_uniform(spectrum,gT0,gT1);//likelihood of Ch37&Uniform
  double OddsU=unif/llhM2;             //Odds of Ch37&Uniform
  //2-2 jeffreys
  double jeff=margllh_M1_jeffreys(spectrum,gT0,gT1); //likelihood of Ch37&Jeffreys
  double OddsJ=jeff/llhM2;         //Odds of Ch37&Jeffreys  

  //3 no prediction
  //3-1 uniform
  double unif_no=full_margllh_M1_uniform(spectrum,gT0,gT1,Ch0,Ch1);//likelihood of no&Uniform
  double OddsU_no=unif_no/llhM2; //Odds of no&Uniform
  //3-2 jeffreys
  double jeff_no=full_margllh_M1_jeffreys(spectrum,gT0,gT1,Ch0,Ch1);//likelihood of no&Uniform
  double OddsJ_no=jeff_no/llhM2;//Odds of no&Jeffreys

  //4 posterior
  double PM1U=1./(1.+(1./OddsU));//posterir of 2-1
  double PM1J=1./(1.+(1./OddsJ));//posterir of 2-2
  double PM1U_no=1./(1.+(1./OddsU_no));//posterior of 3-1
  double PM1J_no=1./(1.+(1./OddsJ_no));//posterior of 3-2

		     cout<<"answer"<<endl;
		     cout<<"answer 1 : "<<" graph of each data set in canvas"<<endl;
		     cout<<"answer 2"<<endl;
		     cout<<"2-1 : Odds by assuming signal at Ch37 and using Uniform prior is :"<<OddsU<<endl;
		     cout<<"2-2 : Odds by assuming signal at Ch37 and using Jeffreys prior is :"<<OddsJ<<endl;
		     cout<<"answer 3"<<endl;
		     cout<<"3-1 : Odds by assuming no prediction and using Uniform prior is :"<<OddsU_no<<endl;
		     cout<<"3-2 : Odds by assuming no prediction and using Jeffreys prior is :"<<OddsJ_no<<endl;
		     cout<<"answer 4"<<endl;
		     cout<<"posterior probability of 2-1 is :"<<PM1U<<endl;
		     cout<<"posterior probability of 2-2 is :"<<PM1J<<endl;
		     cout<<"posterior probability of 3-1 is :"<<PM1U_no<<endl;
		     cout<<"posterior probability of 3-2 is :"<<PM1J_no<<endl;
}

//contents of the functions
double M1( double x, double T, double mu, double sigma){
  return T*Exp( -1.0 * pow(x - mu,2) / (2.0* pow(sigma, 2)) );
}
double jeffreys(double T, double T0, double T1){
  return 1./(T*Log(T1/T0));
}
double Likelihood_M1( TH1D * h , double T , double mu ){
  double llh = 1.0;
  double norm = 1./ ( sigN * sqrt(2.*3.14159) );
  for( unsigned i = 1 ; i <= h->GetNbinsX() ; i++ ){
    double d  = h->GetBinContent(i);
    double f  = h->GetBinLowEdge(i);
    double TF = M1( f, T , mu , sigL );
    llh *= norm * Exp( -1.0 * pow(d - TF,2) / (2*pow(sigN,2) ) );
  }
  return llh;
}
double Likelihood_M2(TH1D*h){
  double llh=1.;
  double norm = 1./( sigN * sqrt(2.*3.14159) );
  for( unsigned i = 1 ; i <= h->GetNbinsX() ; i++ ){
    double d  = h->GetBinContent(i);
    llh *= norm * Exp( -1.0 * pow(d,2) / (2*pow(sigN,2) ) );
  }
  return llh;
}
double margllh_M1_uniform(TH1D*h, double T0, double T1){
  double prior =1.0 / ( T1 - T0 );
  double step = (T1-T0)/10000.;
  double T = T0;
  double integral = 0.;
  while(T<=T1){
    integral+=step*prior*Likelihood_M1(h,T,muL);
    T+=step;
  }
  return integral;
}
double margllh_M1_jeffreys(TH1D*h, double T0, double T1){
  double step =(T1-T0)/10000.;
  double T = T0;
  double integral = 0.;
  while(T<=T1){
    double prior=jeffreys(T,T0,T1);
    integral+=step*prior*Likelihood_M1(h,T,muL);
    T+=step;
  }
  return integral;
}
double full_margllh_M1_uniform(TH1D*h, double T0, double T1, double line0, double line1){
  double prior = 1./(T1-T0);
  double Ch_prior = 1./(line1-line0);
  double step = (T1-T0)/10000.;
  double Ch_step=1.;
  double T=T0;
  double Ch=line0;
  double integral=0.;
  while(T<=T1){
    Ch=line0;
    while(Ch<=line1){
      integral+=Ch_step*step*prior*Ch_prior*Likelihood_M1(h,T,Ch);
      Ch+=Ch_step;
    }
    T+=step;
  }
  return integral;
}
double full_margllh_M1_jeffreys(TH1D*h,double T0, double T1, double line0, double line1){
  double step = (T1-T0)/10000.;
  double Ch_prior=1./(line1-line0);
  double Ch_step=1.;
  double Ch=line0;
  double T=T0;
  double integral=0.;
  while(T<=T1){
    Ch=line0;
    while(Ch<=line1){
      double prior=jeffreys(T,T0,T1);
      integral+=Ch_step*Ch_prior*step*prior*Likelihood_M1(h,T,Ch);
      Ch+=Ch_step;
    }
    T+=step;
  }
  return integral;
}

	


 
  
  
  
