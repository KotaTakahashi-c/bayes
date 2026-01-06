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


}
