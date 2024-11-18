#include <iostream>
#include <TFile.h>
#include <TTree.h>
#include "TLegend.h"
#include "TStyle.h"
#include <TCanvas.h>
#include <TH1F.h>
#include <vector>

using namespace std;

void Weight()
{

    vector<int> dijets = {801165, 801166, 801167, 801168, 801169, 801170, 801171, 801172, 801173, 801174};

    vector<int> yjets = {801649, 801650, 801651, 801652, 801653, 801654, 801655, 801656, 801657, 801658, 801659, 801660, 801663, 801664, 801664, 801665, 801666, 801667, 801668, 801669, 801670, 801671, 801672, 801673, 801674, 801675, 801676};

    for (size_t i = 0; i < dijets.size(); ++i)
    {
        cout << dijets[i] << endl;
    };

    TFile *file = TFile::Open("study_fjy_loose_output_tree.root");
    if (!file || file->IsZombie())
    {
        std::cerr << "Errore nell'apertura del file ROOT." << std::endl;
        return;
    }

    // Ottengo il TTree
    TTree *tree = dynamic_cast<TTree *>(file->Get("isolation"));
    if (!tree)
    {
        std::cerr << "TTree non trovato nel file." << std::endl;
        file->Close();
        return;
    }

    int run;
    tree->SetBranchAddress("run", &run);

    cout << "fino a qui" << endl;

    // Imposto il puntatore alla branch "Weight"
    float weight;
    tree->SetBranchAddress("weight", &weight);

    float mconly_weight;
    tree->SetBranchAddress("mconly_weight", &mconly_weight);

    float mc_weight_sum;
    tree->SetBranchAddress("mc_weight_sum", &mc_weight_sum);

    float xsec_ami;
    tree->SetBranchAddress("xsec_ami", &xsec_ami);

    cout << "fino a qui 2" << endl;

    TH1F *histogram = new TH1F("histogram", "Weight", 10000, 0, 10000);
    TH1F *histogram2 = new TH1F("histogram2", "Weight", 10000, 0, 10000);

    TH1F *histogram_only = new TH1F("histogram_only", "mconly_weight", 100, 0, 1);
    TH1F *histogram2_only = new TH1F("histogram2_only", "mconly_weight", 100, -0.1, 0.1);

    TH1F *histogram_sum = new TH1F("histogram_sum", "Weight_sum", 100, 0, 100);
    TH1F *histogram2_sum = new TH1F("histogram2_sum", "Weight_sum", 100, 0, 100);

    TH1F *histogram_xsec = new TH1F("histogram_xsec", "Xsec", 100, 0, 0.001);
    TH1F *histogram2_xsec = new TH1F("histogram2_xsec", "Xsec", 100, 0, 0.001);

    Long64_t nEntries = tree->GetEntries();

    cout << "fino a qui 3" << endl;

    for (Long64_t j = 0; j < nEntries; ++j)
    {
        tree->GetEntry(j);
        if (j % 1000 == 0)
        {
            cout << "\r looping " << j << " of " << nEntries << flush;
        }
        for (size_t i = 0; i < dijets.size(); ++i)
        {
            if (run == dijets[i])
            {
                histogram->Fill(weight);
                histogram_only->Fill(mconly_weight);
                histogram_sum->Fill(mc_weight_sum);
                histogram_xsec->Fill(xsec_ami);
            }
        };
        for (size_t i = 0; i < yjets.size(); ++i)
        {
            if (run == yjets[i])
            {
                histogram2->Fill(weight);
                histogram2_only->Fill(mconly_weight);
                histogram2_sum->Fill(mc_weight_sum);
                histogram2_xsec->Fill(xsec_ami);
            }
        };
    }

    // Creo un canvas per il plot
    TCanvas *canvas = new TCanvas("canvas", "Plot", 800, 600);

    canvas->SetLogy();

    // Disegno l'istogramma sul canvas
    histogram->SetLineColor(kMagenta);
    histogram2->SetLineColor(kBlue);
    histogram->Draw();
    histogram2->Draw("same");

    gStyle->SetOptStat(0);

    TLegend *legend = new TLegend(0.7, 0.8, 0.9, 0.9);
    legend->AddEntry(histogram, "dijets", "f");
    legend->AddEntry(histogram2, "yjets", "f");
    legend->Draw("same");

    // Visualizzo il canvas
    canvas->SaveAs("weight.pdf");

    TCanvas *canvas_only = new TCanvas("canvas", "Plot", 800, 600);

    canvas_only->SetLogy();

    // Disegno l'istogramma sul canvas
    histogram_only->SetLineColor(kMagenta);
    histogram2_only->SetLineColor(kBlue);
    histogram_only->Draw();
    histogram2_only->Draw("same");

    gStyle->SetOptStat(0);
    legend->Draw("same");

    // Visualizzo il canvas
    canvas_only->SaveAs("weight_only.pdf");

    // Creo un canvas per il plot
    TCanvas *canvas_sum = new TCanvas("canvas", "Plot", 800, 600);

    canvas_sum->SetLogy();

    // Disegno l'istogramma sul canvas
    histogram_sum->SetLineColor(kMagenta);
    histogram2_sum->SetLineColor(kBlue);
    histogram2_sum->Draw();
    histogram_sum->Draw("same");

    gStyle->SetOptStat(0);
    legend->Draw("same");

    // Visualizzo il canvas
    canvas_sum->SaveAs("weight_sum.pdf");

    // Creo un canvas per il plot
    TCanvas *canvas_xsec = new TCanvas("canvas", "Plot", 800, 600);

    canvas_xsec->SetLogy();

    // Disegno l'istogramma sul canvas
    histogram_xsec->SetLineColor(kMagenta);
    histogram2_xsec->SetLineColor(kBlue);
    histogram2_xsec->Draw();
    histogram_xsec->Draw("same");

    gStyle->SetOptStat(0);
    legend->Draw("same");

    // Visualizzo il canvas
    canvas_xsec->SaveAs("weight_xsec.pdf");

    // Chiudo il file ROOT
    file->Close();
}
