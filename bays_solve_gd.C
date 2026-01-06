using namespace TMath::
{
  double Batch1Uranium[12] = { 13.2 , 13.8, 8.7 , 9.0 , 8.6, 9.9, 14.2 , 9.7 , 10.7 , 8.3 , 8.5 , 9. \2 };
  double Batch2Uranium[8] = { 8.9, 9.1 , 8.3 , 6.0 , 7.7 , 9.9 , 9.9 , 8.9 };
  double mean1 = Mean(12,Batch1Uranium);
  double mean2 = Mean(8,Batch2Uranium);
  double derta = mean1 - mean2;
  double rms1 = RMS(12,Batch1Uranium);
  double rms2 = RMS(8,Batch2Uranium);
  double sigma1 = rms1*rms1;
  double sigma2 = rms2*rms2;
  double derta = mean1-mean2;

  double G


  double p_bayes=
