// clt_uniform.C  -------------------------------------------------------
//  一様乱数の和が n→∞ で正規分布に近づく様子を示す ROOT マクロ
//  Kota Takahashi 2025-06-13
// ---------------------------------------------------------------------
void clt_uniform()
{
  const int nTrials = 100000;       // 乱数発生回数
  const std::vector<int> Ns = {1,2,3,5,100};   // 足し合わせる個数
  TRandom3 rng(0);                  // 時刻シードのメルセンヌ・ツイスタ

  // ---------- ヒストグラムを準備 ----------
  std::vector<TH1D*> h;  h.reserve(Ns.size());
  for (int n : Ns) {
    TString name = Form("hN%d", n);
    TString title = Form("Sum of %d U(0,1);x;Probability", n);
    // 和の取り得る範囲は [0, n]
    h.push_back(new TH1D(name, title, 100, 0, n));
  }

  // ---------- 乱数を発生してヒストグラムへ ----------
  for (int i = 0; i < nTrials; ++i) {
    double sum = 0.0;
    for (size_t k = 0; k < Ns.size(); ++k) {
      sum += rng.Uniform();               // U(0,1)
      h[k]->Fill(sum);                    // k 番目の N のヒストへ
    }
  }
  for (auto* hist : h) hist->Scale(1.0 / hist->GetEntries());  // 確率規格化

  // ---------- 描画 ----------
  gStyle->SetOptStat(0);
  TCanvas* c = new TCanvas("c", "Central Limit Theorem: uniform sums", 1200, 800);
  c->Divide(3, 2);                       // 2 行 3 列（5 枚使用）

  int pad = 1;
  for (size_t k = 0; k < Ns.size(); ++k) {
    int n = Ns[k];
    c->cd(pad++);

    h[k]->SetLineColor(kBlue+1);
    h[k]->Draw("hist");

    // 同平均・分散のガウスを重ねる
    double mu    = n * 0.5;
    double sigma = sqrt(n / 12.0);       // Var[U(0,1)] = 1/12
    TF1* g = new TF1(Form("gN%d", n), "gaus", 0, n);
    g->SetParameters(1.0 / (sigma * sqrt(2 * TMath::Pi())), mu, sigma);
    g->SetLineColor(kRed);
    g->SetLineWidth(2);
    g->Draw("same");

    // 凡例
    TLegend* leg = new TLegend(0.55, 0.75, 0.88, 0.88);
    leg->AddEntry(h[k],  Form("Sum of %d U(0,1)", n), "l");
    leg->AddEntry(g,     "Gaussian #rightarrow CLT",  "l");
    leg->Draw();
  }

  c->SaveAs("clt_uniform.pdf");          // PDF で保存
}
