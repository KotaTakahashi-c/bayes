
//  This solution was provided by Grok 
//  and modified slightly 
//
//
//


void grok_centralLimitTheorem() {
    // Set up random number generator
    TRandom3 rand(0); // Seed = 0 for reproducibility

    // Parameters for uniform distributions
    Double_t mean = 0.5;   // Desired mean of each uniform distribution
    Double_t variance = 1.0 / 12.0; // Desired variance (for uniform, variance = (b-a)^2 / 12)
    Double_t width = TMath::Sqrt(12 * variance); // Width of uniform distribution
    Double_t a = mean - width / 2.0; // Lower bound
    Double_t b = mean + width / 2.0; // Upper bound

    // Number of distributions and trials
    Int_t nDistributions = 10;
    Int_t nTrials = 100000;

    // Create histogram for averages
    TH1D *hAvg = new TH1D("hAvg", "Distribution of Averages (CLT);Value;Counts", 100, -5, 5);

    // Create histograms for individual distributions
    TH1D *hDist[nDistributions];
    for (Int_t i = 0; i < nDistributions; i++) {
        TString histName = TString::Format("hDist%d", i + 1);
        TString histTitle = TString::Format("Uniform Distribution %d;Value;Counts", i + 1);
        hDist[i] = new TH1D(histName, histTitle, 1000, -5, 5);
    }

    // Generate random numbers, fill individual histograms, and compute averages
    for (Int_t i = 0; i < nTrials; i++) {
        Double_t sum = 0.0;
        for (Int_t j = 0; j < nDistributions; j++) {
             Double_t value ;
            if( j < 3 )
              value = rand.Uniform(a, b); // Generate random number from uniform [a, b]
            else 
              value = rand.Gaus(a, b); // Generate random number from uniform [a, b]
            hDist[j]->Fill(value); // Fill individual histogram
            sum += value; // Add to sum for average
        }
        Double_t avg = sum / nDistributions; // Compute average
        hAvg->Fill(avg); // Fill average histogram
    }

    // Create canvas with multiple pads
    TCanvas *c1 = new TCanvas("c1", "Central Limit Theorem and Uniform Distributions", 1200, 800);
    c1->Divide(int (nDistributions)/2, int (nDistributions / 3)); // 3x2 grid for 5 individual histograms + 1 average histogram

    // Plot individual distributions
    for (Int_t i = 0; i < nDistributions; i++) {
        c1->cd(i + 1);
        hDist[i]->SetLineColor(kBlue);
        hDist[i]->SetFillColor(kBlue);
        hDist[i]->SetFillStyle(3001);
        hDist[i]->Draw();
    }

    // Plot average distribution
    c1->cd(nDistributions + 1);
    hAvg->SetLineColor(kBlue);
    hAvg->SetFillColor(kBlue);
    hAvg->SetFillStyle(3001);
    hAvg->Draw();

    // Fit a Gaussian to the average histogram
    TF1 *gausFit = new TF1("gausFit", "gaus", -5, 5);
    hAvg->Fit(gausFit, "R");
    gausFit->SetLineColor(kRed);
    gausFit->Draw("same");

    // Add legend to average histogram
    TLegend *leg = new TLegend(0.7, 0.7, 0.9, 0.9);
    leg->AddEntry(hAvg, "Averages", "f");
    leg->AddEntry(gausFit, "Gaussian Fit", "l");
    leg->Draw();

    // Save the plot
    c1->SaveAs("clt_uniform_with_individual.png");
}
