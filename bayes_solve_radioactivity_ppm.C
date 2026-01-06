#include <iostream>
#include <vector>
#include <cmath>
#include "TH1D.h"
#include "TCanvas.h"
#include "TLine.h"

using namespace std;

vector<double> batch1 = {13.2 , 13.8, 8.7 , 9.0 , 8.6, 9.9, 14.2 , 9.7 , 10.7 , 8.3 , 8.5 , 9.2};
vector<double> batch2 = {8.9, 9.1 , 8.3 , 6.0 , 7.7 , 9.9 , 9.9 , 8.9};

double log_likelihood(const vector<double>& data, double mu, double sigma) {
    double ll = 0.0;
    for (double x : data) {
        double res = -0.5 * pow((x - mu) / sigma, 2) - log(sqrt(2 * M_PI) * sigma);
        ll += res;
    }
    return ll;
}

double prior_mu(double mu) {
    return exp(-0.5 * pow(mu / 5.0, 2)) / (sqrt(2 * M_PI) * 5.0); // N(0,5)
}

double prior_sigma(double sigma) {
    return (sigma > 0) ? exp(-0.5 * pow(sigma / 2.0, 2)) / (sqrt(2 * M_PI) * 2.0) : 0; // Half-N(0,2)
}

void bayes_solve_radioactivity_ppm() {
    // 險育ｮ礼ｯ�峇
    double delta_min = -5.0, delta_max = 10.0;
    int n_delta = 100;
    TH1D* h_delta = new TH1D("h_delta", "#delta = #mu_{1} - #mu_{2};#delta (ppm);Posterior Density", n_delta, delta_min, delta_max);

    // 遨榊�遽�峇繝ｻ繧ｹ繝�ャ繝�
    double mu2_min = 5, mu2_max = 15;
    double sigma1_min = 0.5, sigma1_max = 5.0;
    double sigma2_min = 0.5, sigma2_max = 5.0;

    int N_mu2 = 30, N_s1 = 20, N_s2 = 20;

    double d_mu2 = (mu2_max - mu2_min) / N_mu2;
    double d_s1 = (sigma1_max - sigma1_min) / N_s1;
    double d_s2 = (sigma2_max - sigma2_min) / N_s2;

    for (int i = 1; i <= n_delta; ++i) {
        double delta = h_delta->GetBinCenter(i);
        double posterior = 0.0;

        for (int imu = 0; imu < N_mu2; ++imu) {
            double mu2 = mu2_min + (imu + 0.5) * d_mu2;
            double mu1 = delta + mu2;

            for (int is1 = 0; is1 < N_s1; ++is1) {
                double s1 = sigma1_min + (is1 + 0.5) * d_s1;
                for (int is2 = 0; is2 < N_s2; ++is2) {
                    double s2 = sigma2_min + (is2 + 0.5) * d_s2;

                    double log_like1 = log_likelihood(batch1, mu1, s1);
                    double log_like2 = log_likelihood(batch2, mu2, s2);
                    double log_prior = log(prior_mu(mu1)) + log(prior_mu(mu2)) + log(prior_sigma(s1)) + log(prior_sigma(s2));

                    double weight = exp(log_like1 + log_like2 + log_prior);
                    posterior += weight * d_mu2 * d_s1 * d_s2;
                }
            }
        }
        h_delta->SetBinContent(i, posterior);
    }

    // 豁｣隕丞喧
    h_delta->Scale(1.0 / h_delta->Integral("width"));

    // 謠冗判
    TCanvas* c = new TCanvas("c", "Posterior of delta", 800, 600);
    h_delta->SetLineColor(kBlue + 1);
    h_delta->SetLineWidth(2);
    h_delta->Draw("HIST");

    TLine* zero = new TLine(0, 0, 0, h_delta->GetMaximum());
    zero->SetLineColor(kRed);
    zero->SetLineStyle(2);
    zero->SetLineWidth(2);
    zero->Draw("SAME");

    c->Update();
}
