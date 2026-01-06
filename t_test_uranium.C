#include <iostream>
#include <vector>
#include <numeric>
#include <cmath>
#include "TMath.h"

// 2つのデータセットの平均値、不偏分散を計算するヘルパー関数
void get_stats(const std::vector<double>& data, double& mean, double& variance) {
    int n = data.size();
    if (n == 0) {
        mean = 0;
        variance = 0;
        return;
    }
    mean = std::accumulate(data.begin(), data.end(), 0.0) / n;
    
    double sq_sum = 0.0;
    for(double val : data) {
        sq_sum += (val - mean) * (val - mean);
    }
    variance = sq_sum / (n - 1);
}

void t_test_uranium() {
    // データセットを定義
    std::vector<double> batch1 = { 13.2, 13.8, 8.7, 9.0, 8.6, 9.9, 14.2, 9.7, 10.7, 8.3, 8.5, 9.2 };
    std::vector<double> batch2 = { 8.9, 9.1, 8.3, 6.0, 7.7, 9.9, 9.9, 8.9 };

    int n1 = batch1.size();
    int n2 = batch2.size();

    double mean1, var1;
    double mean2, var2;

    // 各バッチの平均値と分散を計算
    get_stats(batch1, mean1, var1);
    get_stats(batch2, mean2, var2);

    // Welchのt検定（2つの集団の分散が等しいと仮定しない）
    // t統計量を計算
    double t_stat = (mean1 - mean2) / std::sqrt(var1 / n1 + var2 / n2);

    // 自由度（Welch-Satterthwaiteの式）を計算
    double df_numerator = std::pow((var1 / n1 + var2 / n2), 2);
    double df_denominator = (std::pow(var1 / n1, 2) / (n1 - 1)) + (std::pow(var2 / n2, 2) / (n2 - 1));
    double df = df_numerator / df_denominator;

    // 両側検定のp値を計算
    // p値は「2つのバッチの平均値が同じ」という仮説が正しいとした場合に、
    // 観測された以上の差が生じる確率。
    double p_value = 2.0 * (1.0 - TMath::StudentI(std::abs(t_stat), df));

    // 結果の表示
    std::cout << "--- t-Test Results ---" << std::endl;
    std::cout << "Batch 1: N = " << n1 << ", Mean = " << mean1 << ", StdDev = " << std::sqrt(var1) << std::endl;
    std::cout << "Batch 2: N = " << n2 << ", Mean = " << mean2 << ", StdDev = " << std::sqrt(var2) << std::endl;
    std::cout << "------------------------" << std::endl;
    std::cout << "t-statistic: " << t_stat << std::endl;
    std::cout << "Degrees of Freedom (df): " << df << std::endl;
    std::cout << "p-value (two-tailed): " << p_value << std::endl;
    std::cout << "------------------------" << std::endl;

    // 結論の判定（有意水準を5%とする）
    double alpha = 0.05;
    if (p_value < alpha) {
        std::cout << "Conclusion: p-value is less than " << alpha << ". We reject the null hypothesis." << std::endl;
        std::cout << "The average uranium contamination of the two batches is statistically different." << std::endl;
    } else {
        std::cout << "Conclusion: p-value is greater than " << alpha << ". We fail to reject the null hypothesis." << std::endl;
        std::cout << "There is not enough evidence to say the average uranium contamination is different." << std::endl;
    }
}
