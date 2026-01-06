Last login: Thu May 29 12:51:32 on ttys003
takahashikouta@MacBook-Air ~ % cd root
takahashikouta@MacBook-Air root % ls
#P3root.C# 522        m1seminer  particle_e
takahashikouta@MacBook-Air root % cd particle_e 
takahashikouta@MacBook-Air particle_e % ls
517_2epebeam.png         fit_ep_1.png             histograms.root
a_plot.gif               fit_ep_2.png             output.png
b_random.C               fit_ep_3.png             P3root.C
b_random.C~              fit_ep_4.png             P3root.C~
b_random.png             fit_ep_5.png             photonscatteringtest.gif
baysianprob.C            fit_ep_6.png             poisson_landam.C
baysianprob.C~           fit1_2.png               poisson_landam.C~
double.root              fit1.png                 poisson_random.png
Draw2DHist.C             fit2.png                 randomh.png
Draw2DHist.C~            gauslandam.png           tree.root
takahashikouta@MacBook-Air particle_e % emacs -nw b_random.C
takahashikouta@MacBook-Air particle_e % root -l
root [0] .x b_random.C
root [1] .q
takahashikouta@MacBook-Air particle_e % root -l
root [0] .x b_random.C
root [1] h1->Draw 
ROOT_prompt_1:1:5: error: reference to non-static member function must be called; did you mean to call it with no arguments?
h1->Draw
~~~~^~~~
        ()
root [2] h1->Draw(); 
Info in <TCanvas::MakeDefCanvas>:  created default TCanvas with name c1
root [3] h2->Draw("same");
root [4] h3->Draw("same");
root [5] h1->Fit("gaus");
****************************************
Minimizer is Minuit2 / Migrad
Chi2                      =      38.6972
NDf                       =           46
Edm                       =  3.39691e-08
NCalls                    =           57
Constant                  =      606.953   +/-   7.46041     
Mean                      =      75.4381   +/-   0.0657534   
Sigma                     =      6.54883   +/-   0.0467665    	 (limited)
root [6] h2->Fit("gaus");
****************************************
Minimizer is Minuit2 / Migrad
Chi2                      =      41.2577
NDf                       =           36
Edm                       =  6.58922e-07
NCalls                    =           52
Constant                  =      808.442   +/-   9.79967     
Mean                      =      50.4993   +/-   0.0494012   
Sigma                     =      4.91469   +/-   0.0335582    	 (limited)
root [7] h3->Fit("gaus");
****************************************
Minimizer is Minuit2 / Migrad
Chi2                      =      31.6762
NDf                       =           27
Edm                       =  5.31227e-10
NCalls                    =           59
Constant                  =      924.486   +/-   11.4205     
Mean                      =      25.4527   +/-   0.0434832   
Sigma                     =      4.30561   +/-   0.0314437    	 (limited)
root [8] .q
takahashikouta@MacBook-Air particle_e % root -l
root [0] .x b_random.C
root [1] h1->Draw();
Info in <TCanvas::MakeDefCanvas>:  created default TCanvas with name c1
root [2] .q
takahashikouta@MacBook-Air particle_e % root -l
root [0] .x b_random.C
root [1] h1->Draw();
Info in <TCanvas::MakeDefCanvas>:  created default TCanvas with name c1
root [2] .q
takahashikouta@MacBook-Air particle_e % root -l
root [0] .x b_random.C
root [1] h1->Draw();
Info in <TCanvas::MakeDefCanvas>:  created default TCanvas with name c1
root [2] h2->Draw("same");
root [3] h3->Fit("gaus");
****************************************
Minimizer is Minuit2 / Migrad
Chi2                      =      1058.63
NDf                       =           37
Edm                       =  1.47444e-06
NCalls                    =           70
Constant                  =      723.659   +/-   9.49091     
Mean                      =      75.2142   +/-   0.0786973   
Sigma                     =      7.39471   +/-   0.0574185    	 (limited)
root [4] h1->Draw();
root [5] h2->Draw("same");
root [6] h3->Draw("same");
root [7] h1->Fit("gaus");
****************************************
Minimizer is Minuit2 / Migrad
Chi2                      =      1163.18
NDf                       =           36
Edm                       =  1.13712e-06
NCalls                    =           68
Constant                  =       592.49   +/-   7.81749     
Mean                      =      125.167   +/-   0.0965812   
Sigma                     =      8.91399   +/-   0.0710599    	 (limited)
root [8] h2->Fit("gaus");
****************************************
Minimizer is Minuit2 / Migrad
Chi2                      =      1174.28
NDf                       =           22
Edm                       =   9.9971e-09
NCalls                    =           69
Constant                  =      1052.82   +/-   13.7366     
Mean                      =      50.1162   +/-   0.0535318   
Sigma                     =      5.01788   +/-   0.0379853    	 (limited)
root [9] h3->Fit("gaus");
****************************************
Minimizer is Minuit2 / Migrad
Chi2                      =      1058.63
NDf                       =           37
Edm                       =  1.47396e-06
NCalls                    =           66
Constant                  =      723.659   +/-   9.49091     
Mean                      =      75.2142   +/-   0.0786973   
Sigma                     =      7.39471   +/-   0.0574185    	 (limited)
root [10] .q
takahashikouta@MacBook-Air particle_e % root -l
root [0] .x b_random.C
root [1] h1->Draw();
Info in <TCanvas::MakeDefCanvas>:  created default TCanvas with name c1
root [2] h2->Draw("same");
root [3] h3->Draw("same");
root [4] .q
takahashikouta@MacBook-Air particle_e % root -l
root [0] .x b_random.C
root [1] h1->draw();
ROOT_prompt_1:1:5: error: no member named 'draw' in 'TH1D'
h1->draw();
~~  ^
root [2] h1->Draw();
Info in <TCanvas::MakeDefCanvas>:  created default TCanvas with name c1
root [3] h2->Draw("same");
root [4] h3->Draw("same");
root [5] h1->Fit("gaus");
****************************************
Minimizer is Minuit2 / Migrad
Chi2                      =      30.0614
NDf                       =           24
Edm                       =  2.56852e-08
NCalls                    =           57
Constant                  =      1197.68   +/-   14.4401     
Mean                      =      200.409   +/-   0.0998666   
Sigma                     =      9.96369   +/-   0.0669725    	 (limited)
root [7] h2->Fit("gaus");
****************************************
Minimizer is Minuit2 / Migrad
Chi2                      =       20.629
NDf                       =           11
Edm                       =  1.31293e-05
NCalls                    =           51
Constant                  =       2358.5   +/-   28.395      
Mean                      =      50.4961   +/-   0.0508361   
Sigma                     =      5.06411   +/-   0.0338875    	 (limited)
root [8] h3->Fit("gaus");
****************************************
Minimizer is Minuit2 / Migrad
Chi2                      =      24.0455
NDf                       =           21
Edm                       =  8.48973e-06
NCalls                    =           52
Constant                  =       1388.5   +/-   16.8797     
Mean                      =      150.404   +/-   0.0863698   
Sigma                     =      8.59915   +/-   0.0593434    	 (limited)
root [9] TRandom3*r2=new TRandom3(0);
root [10] TH1D*h4=new TH1D("h4","Binomial",100,0,300);
root [11] double z;
root [12] int i;
root [13] .q
takahashikouta@MacBook-Air particle_e % root -l 
root [0] .x b_random.C
Info in <TCanvas::MakeDefCanvas>:  created default TCanvas with name c1
root [1] .q
takahashikouta@MacBook-Air particle_e % root -l
root [0] .x b_random.C
Info in <TCanvas::MakeDefCanvas>:  created default TCanvas with name c1
root [1] .x b_sum_random.cc
/Users/takahashikouta/root/particle_e/./b_sum_random.cc:7:10: error: expected ')'
  fot(i=0;i<10000;i++){
         ^
/Users/takahashikouta/root/particle_e/./b_sum_random.cc:7:6: note: to match this '('
  fot(i=0;i<10000;i++){
     ^
/Users/takahashikouta/root/particle_e/./b_sum_random.cc:7:22: error: expected ';' after expression
  fot(i=0;i<10000;i++){
                     ^
                     ;
/Users/takahashikouta/root/particle_e/./b_sum_random.cc:7:22: error: expected expression
root [2] .q
takahashikouta@MacBook-Air particle_e % root -l
root [0] .x b_random.C
Info in <TCanvas::MakeDefCanvas>:  created default TCanvas with name c1
root [1] .x b_sum_random.cc
/Users/takahashikouta/root/particle_e/./b_sum_random.cc:7:10: error: expected ')'
  fot(i=0;i<10000;i++){
         ^
/Users/takahashikouta/root/particle_e/./b_sum_random.cc:7:6: note: to match this '('
  fot(i=0;i<10000;i++){
     ^
/Users/takahashikouta/root/particle_e/./b_sum_random.cc:7:22: error: expected ';' after expression
  fot(i=0;i<10000;i++){
                     ^
                     ;
/Users/takahashikouta/root/particle_e/./b_sum_random.cc:7:22: error: expected expression
root [2] .q
takahashikouta@MacBook-Air particle_e % root -l  
root [0] .x b_random.C
Info in <TCanvas::MakeDefCanvas>:  created default TCanvas with name c1
root [1] .x b_sum_random.cc
root [2] h1->SetLineColor(kRed);
root [3] h1->SerLineWidth(2);
ROOT_prompt_3:1:5: error: no member named 'SerLineWidth' in 'TH1D'
h1->SerLineWidth(2);
~~  ^
root [4] h1->SetLineWidth(2);
root [5] h2->SetLineWidth(2);
root [6] h2->SetLineColor(kRed);
root [7] h2->SetLineStyle(2);
root [8] h1->Draw("same");
root [9] h2->Draw("same");
root [10] h4->SetLineColor(kRed);
root [11] h4->SetLineStyle(2);
root [12] h4->SetLineWidth(2);
root [13] h4->Draw("same");
root [14] h4->SetLineColor(kBlue);
root [15] h4->Draw("same");
root [16] c1->SaveAs("b_sum_random.png")
Info in <TCanvas::Print>: file b_sum_random.png has been created
root [17] .q
takahashikouta@MacBook-Air particle_e %
