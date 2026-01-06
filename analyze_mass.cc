void analyze_mass() {
    // ファイルがすでに開かれているときは _file0 を使う
    TFile *f = gFile;
    if (!f || f->IsZombie()) {
        printf("Error: File not open or corrupted.\n");
        return;
    }

    // 正しいTTree名は "data"
    TTree *tree = (TTree*)f->Get("data");
    if (!tree) {
        printf("Error: TTree 'data' not found.\n");
        return;
    }

    // 条件付き描画: ChargeSign > 0 かつ DotWithBeam > cos(30度)
    double angle_cut = TMath::Cos(TMath::Pi() * 30.0 / 180.0); // ≈ 0.866
    TString cut = Form("ChargeSign > 0 && DotWithBeam > %.4f", angle_cut);

    // ヒストグラムの準備
    tree->Draw("Mass>>h_mass(100, 0.5, 1.5)", cut.Data(), "goff");
    TH1F *h_mass = (TH1F*)gDirectory->Get("h_mass");

    if (!h_mass) {
        printf("Error: Histogram not created.\n");
        return;
    }

    // キャンバス作成と描画
    TCanvas *c1 = new TCanvas("c1", "Filtered Mass", 800, 600);
    h_mass->Draw();

    // 2つのガウスのフィット関数
    TF1 *fitfunc = new TF1("fitfunc", "gaus(0)+gaus(3)", 0.5, 1.5);
    fitfunc->SetParameters(5000, 0.9, 0.02, 3000, 1.2, 0.02);

    h_mass->Fit(fitfunc, "R");

    // 結果の出力
    printf("Peak 1: mean = %.4f, sigma = %.4f\n", fitfunc->GetParameter(1), fitfunc->GetParameter(2));
    printf("Peak 2: mean = %.4f, sigma = %.4f\n", fitfunc->GetParameter(4), fitfunc->GetParameter(5));
    printf("Chi^2 / NDF = %.2f / %d\n", fitfunc->GetChisquare(), fitfunc->GetNDF());
}
