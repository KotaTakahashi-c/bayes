{
  // ROOTファイルを開く
  TFile *file = new TFile("histograms.root");
  if (!file || file->IsZombie()) {
    std::cerr << "ファイルを開けませんでした！" << std::endl;
    return;
  }

  // 2次元ヒストグラムを取得
  TH2F *hist2d = (TH2F*)file->Get("GausHist2d");
  if (!hist2d) {
    std::cerr << "GausHist2d が見つかりません！" << std::endl;
    return;
  }

  // 軸ラベルをつける（面白いものにしてみました）
  hist2d->GetXaxis()->SetTitle("Photon Energy [MeV]");
  hist2d->GetYaxis()->SetTitle("Scattering Angle [deg]");

  // キャンバスを作って2分割する（横に2つ）
  TCanvas *c1 = new TCanvas("c1", "2DHist", 800, 400);
  c1->Divide(2,1);  // 横に2つ分割

  // 左のパネル：カラーマップ表示（COLZ）
  c1->cd(1);
  hist2d->Draw("COLZ");

  // 右のパネル：等高線表示（CONT1）
  c1->cd(2);
  hist2d->Draw("CONT1");
}
