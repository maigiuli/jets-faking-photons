
#include "TFile.h"
#include "TH1F.h"
#include "TF1.h"
#include "TH2F.h"
#include "TCanvas.h"
#include "TMultiGraph.h"
#include "TGraphErrors.h"

#include "TLatex.h"
#include "TLegend.h"
#include "TStyle.h"
#include "TLine.h"
#include "TROOT.h"
#include "TPaveText.h"
#include "Q.h"
#include "functions.h"

#include <iostream>
#include <fstream>
#include <sys/stat.h>
#include <cstdio>
#include <cstring>

/*
struct region{

    double pTbin;
    double etabin;

    double ff;
    double fferr;
    double P;
    double M;
    void print() const {
        cout << "Regione: eta  " << etabin
                 << ", pT  " << pTbin
                << " . Fakefactor: " << ff
                << "  +- " << fferr
                << "  P: " << P
                << ". Figura di merito M: " << M << std::endl;
    }
    void print(const char* fileName) const {
        ofstream outFile(fileName, std::ios::app);
         if (outFile.is_open()) {
            outFile << "Regione: eta  " << etabin
                 << ", pT  " << pTbin
                << " . Fakefactor: " << ff
                << "  +- " << fferr
                << "  P: " << P
                << ". Figura di merito M: " << M << std::endl;
        outFile.close();
    } else {
        std::cerr << "Impossibile aprire il file " << fileName << " per la scrittura." << std::endl;
    }
    }

};

region get_region(double pTbin, double etabin, vector <region> regions) {
    for (const region& r : regions) {
        // strcmp confronta due stringhe
        if (pTbin == r.pTbin && etabin == r.etabin) {
            return r;
        }
    }
    // Restituisco una CR di default se non trovi una corrispondenza
    return region{0, 0, 0,0,0,0};
}
*/

void track_vs_calo_plot_nn()
{

    int Ntrack = 200; // modificare
    int Ncalo = 300;  // modificare

    gROOT->SetBatch(kTRUE);
    TFile *file = new TFile("colormap_calo_vs_track_4_newntuples.root");

    const char *outputDirectory = "nn_track_vs_calo";
    mkdir(outputDirectory, 0755); // Creazione della directory

    const char *phtype_ranges[] = {"trueph", "jetfakeph"};
    const int Nphtype = sizeof(phtype_ranges) / sizeof(phtype_ranges[0]);

    const char *eta_ranges[] = {"eta0", "eta1", "eta2", "eta3", "eta_all"};
    const int Neta = sizeof(eta_ranges) / sizeof(eta_ranges[0]);

    const char *pT_ranges[] = {"pT0", "pT1", "pT2", "pT3", "pt_all"};
    const int NpT = sizeof(pT_ranges) / sizeof(pT_ranges[0]);

    for (int h = 0; h < Nphtype; h++)
    {
        for (int i = 0; i < Neta; i++)
        {
            for (int j = 0; j < NpT; j++)
            {

                TCanvas *c = new TCanvas(Form("%s_%s_%s", phtype_ranges[h], eta_ranges[i], pT_ranges[j]), Form("%s_%s_%s", phtype_ranges[h], eta_ranges[i], pT_ranges[j]), 1200, 800);
                TH2F *hist = (TH2F *)file->Get(Form("h_%s_%s_%s", phtype_ranges[h], eta_ranges[i], pT_ranges[j]));

                for (int i = 0; i <= Ntrack; i += Ntrack / 10.)
                {
                    hist->GetXaxis()->SetBinLabel(i + 1, Form("%.2f", i * 2. / Ntrack));
                }
                for (int i = 0; i <= Ncalo; i += Ncalo / 10.)
                {
                    hist->GetYaxis()->SetBinLabel(i + 1, Form("%.2f", i * 3. / Ncalo - 1.));
                }

                hist->GetXaxis()->SetTitle("p_{T}^{trk20} / p_{T}^{#gamma}");
                hist->GetYaxis()->SetTitle("(E_{T}^{calo40}-2450) / p_{T}^{#gamma}");

                c->cd();

                gPad->SetLogz();
                gStyle->SetOptStat(0);
                hist->Draw("COLZ");
                c->Update();
                std::string colorMapSavePath = std::string(outputDirectory) + "/" + Form("nn_%s_%s_%s.pdf", phtype_ranges[h], eta_ranges[i], pT_ranges[j]);
                c->SaveAs(colorMapSavePath.c_str());
            }
        }
    }

    vector<region> regions;

    double val_inkl_SR;
    double val_inkl_CR;
    double val_inkl_true;

    for (int i = 0; i < Neta; i++)
    {
        for (int j = 0; j < NpT; j++)
        {

            region test;
            test.etabin = i;
            test.pTbin = j;

            TH2F *hist_jetfakeph = (TH2F *)file->Get(Form("h_jetfakeph_%s_%s", eta_ranges[i], pT_ranges[j]));

            TH2F *hist_true = (TH2F *)file->Get(Form("h_trueph_%s_%s", eta_ranges[i], pT_ranges[j]));

            // calcolo numero di fake nella SR, ovvero nella regione "pass" integrando fino a 0.05 in trackisolrel
            double val, err, val2;
            val = hist_jetfakeph->IntegralAndError(1, 5, 1, 102, err);
            //    val2 = hist_jetfakeph_pass->IntegralAndError(1, 6, err);
            cout << val << endl;
            //     cout << val2 << endl;
            Q nFakeSR(val, err);

            // calcolo numero di fake nella CR
            val = hist_jetfakeph->IntegralAndError(1, 200, 103, 300, err);
            Q nFakeCR(val, err);

            // calcolo fake rate
            Q fakerate = nFakeSR / nFakeCR;

            // calcolo numero di true nella CR
            val = hist_true->IntegralAndError(1, 200, 103, 300, err);
            Q ntrueCR(val, err);

            // calcolo purezza
            test.P = ntrueCR.getVal() / nFakeCR.getVal();
            cout << "purezza: " << test.P << endl;
            //  cout << "purezza: " << val2/nFakeCR.getVal() << endl;

            test.ff = fakerate.getVal();
            test.fferr = fakerate.getErr();
            cout << fakerate.getVal() << endl;
            test.M = pow(fakerate.getErr() / test.ff, 2) + pow(test.P / (1 - test.P), 2) + pow(test.ff, 2);

            // test.print("track_vs_calo_plot.txt");
            regions.push_back(test);
        }
    }

    TMultiGraph *mg = new TMultiGraph();

    double pt_medium[4] = {46.5, 51.5, 58.5, 100.5};

    TCanvas *colorMapCanvas = new TCanvas("testCR", "testCR", 800, 600);

    TH2F *colorMap = new TH2F("testCR", "testCR", Neta, 0, Neta, NpT, 0, NpT);

    for (int i = 0; i < Neta - 1; i++)
    {
        TGraphErrors *graph = new TGraphErrors();
        graph->SetLineColor(kBlue);

        TGraphErrors *graph2 = new TGraphErrors();
        graph2->SetLineColor(kBlue);
        for (int j = 0; j < NpT - 1; j++)
        {
            // colorMap->SetBinContent(i + 1, j + 1, region.ff/prov.ff);
            const region &region = get_region(j, i, regions);
            graph->SetPoint(j, pt_medium[j], region.ff);
            graph->SetPointError(j, 0, region.fferr);
            graph2->SetPoint(j, pt_medium[j], region.P);
            graph2->SetPointError(j, 0, region.P);
        }
        mg->Add(graph);
        graph->SetTitle(eta_ranges[i]);
        graph->SetMarkerColor(kOrange);
        graph->SetMarkerStyle(kFullSquare);
        graph->SetMarkerSize(1.3);
        graph->GetXaxis()->SetTitle("pT (GeV)");
        graph->GetYaxis()->SetTitle("ff");
        graph2->SetTitle(eta_ranges[i]);
        graph2->SetMarkerColor(kOrange);
        graph2->SetMarkerStyle(kFullSquare);
        graph2->SetMarkerSize(1.3);
        graph2->GetXaxis()->SetTitle("pT (GeV)");
        graph2->GetYaxis()->SetTitle("ff");

        TF1 *fitFunc = new TF1(Form("fitFunc_%d", i), "[0] + [1]*x", 46.5, 130.5);
        fitFunc->SetParameters(1, 1);
        graph->Fit(fitFunc, "Q");
        graph2->Fit(fitFunc, "Q");
        TCanvas *canvas = new TCanvas("canvas", "Canvas", 800, 600);
        canvas->cd();
        TLegend *legend = new TLegend(0.7, 0.7, 0.9, 0.9);
        legend->AddEntry(graph, "Fake factors", "p");
        legend->AddEntry(fitFunc, "Fit", "l");
        // canvas->GetXaxis()->SetRangeUser(45, 150);
        graph->Draw("ap");
        fitFunc->Draw("same");
        legend->Draw("same");
        graph->GetXaxis()->SetRange(5, 300);
        gPad->Update();
        TLine *line = new TLine(48.5, gPad->GetUymin(), 48.5, gPad->GetUymax());
        line->SetLineColor(kBlue);
        line->SetLineWidth(3);
        line->Draw();
        TLine *line2 = new TLine(54.5, gPad->GetUymin(), 54.5, gPad->GetUymax());
        line2->SetLineColor(kBlue);
        line2->SetLineWidth(3);
        line2->Draw();
        TLine *line3 = new TLine(64.5, gPad->GetUymin(), 64.5, gPad->GetUymax());
        line3->SetLineColor(kBlue);
        line3->SetLineWidth(3);
        line3->Draw();
        canvas->Update();
        canvas->SaveAs(Form("nn_stability_%s.pdf", eta_ranges[i]));

        TCanvas *canvas2 = new TCanvas("canvas2", "Canvas2", 800, 600);
        canvas2->cd();
        TLegend *legend2 = new TLegend(0.7, 0.8, 0.9, 0.9);
        legend2->AddEntry(graph, "Purity", "p");
        legend2->AddEntry(fitFunc, "Fit", "l");
        graph2->Draw("ap");
        fitFunc->Draw("same");
        legend2->Draw("same");
        graph2->GetXaxis()->SetRange(5, 300);
        gPad->Update();
        TLine *line4 = new TLine(48.5, gPad->GetUymin(), 48.5, gPad->GetUymax());
        line4->SetLineColor(kBlue);
        line4->SetLineWidth(3);
        line4->Draw();
        TLine *line5 = new TLine(54.5, gPad->GetUymin(), 54.5, gPad->GetUymax());
        line5->SetLineColor(kBlue);
        line5->SetLineWidth(3);
        line5->Draw();
        TLine *line6 = new TLine(64.5, gPad->GetUymin(), 64.5, gPad->GetUymax());
        line6->SetLineColor(kBlue);
        line6->SetLineWidth(3);
        line6->Draw();
        canvas2->Update();
        canvas2->SaveAs(Form("nn_stability_P_%s_nn.pdf", eta_ranges[i]));
    }

    mg->GetXaxis()->SetTitle("pT");
    mg->GetYaxis()->SetTitle("ff");

    mg->SetTitle("Stability check");

    TCanvas *canvas = new TCanvas("canvas", "Canvas", 800, 600);

    // Disegna il grafico 3D
    gStyle->SetHistLineColor(kWhite);
    mg->Draw("AP fb l3d");
    canvas->SaveAs("nn_mg.pdf");

    for (int i = 0; i < Neta; i++)
    {
        for (int j = 0; j < NpT; j++)
        {
            const region &region = get_region(j, i, regions);
            colorMap->SetBinContent(i + 1, j + 1, region.ff);
            colorMap->SetBinError(i + 1, j + 1, region.fferr);
        }
    }
    colorMap->SetMinimum(0.0);
    colorMap->SetMaximum(3.5);
    colorMap->SetZTitle("Fake factor");
    for (int i = 0; i < Neta; i++)
    {
        colorMap->GetXaxis()->SetBinLabel(i + 1, eta_ranges[i]);
    }
    for (int j = 0; j < NpT; j++)
    {
        colorMap->GetYaxis()->SetBinLabel(j + 1, pT_ranges[j]);
    }

    colorMapCanvas->cd();
    gStyle->SetOptStat(0);
    colorMap->Draw("COLZ texte");

    colorMapCanvas->Update();
    std::string colorMapSavePath = "nn_testCR_colormap_4.pdf";
    colorMapCanvas->SaveAs(colorMapSavePath.c_str());

    TCanvas *colorMapCanvas_P = new TCanvas("testCR_P", "testCR_P", 800, 600);

    TH2F *colorMap_P = new TH2F("testCR_P", "testCR_P", Neta, 0, Neta, NpT, 0, NpT);

    for (int i = 0; i < Neta; i++)
    {
        for (int j = 0; j < NpT; j++)
        {
            const region &region = get_region(j, i, regions);
            // colorMap_P->SetBinContent(i + 1, j + 1, region.P/prov.P);
            colorMap_P->SetBinContent(i + 1, j + 1, region.P);
            //  colorMap->SetBinError(i + 1, j + 1, region.fferr);
        }
    }

    colorMap_P->SetMinimum(0.0);
    colorMap_P->SetMaximum(5.4);
    colorMap_P->SetZTitle("Purity");
    for (int i = 0; i < Neta; i++)
    {
        colorMap_P->GetXaxis()->SetBinLabel(i + 1, eta_ranges[i]);
    }
    for (int j = 0; j < NpT; j++)
    {
        colorMap_P->GetYaxis()->SetBinLabel(j + 1, pT_ranges[j]);
    }

    colorMapCanvas_P->cd();
    gStyle->SetOptStat(0);
    colorMap_P->Draw("COLZ text");

    colorMapCanvas_P->Update();
    std::string colorMapSavePath_P = "nn_testCR_colormap_P_4.pdf";
    colorMapCanvas_P->SaveAs(colorMapSavePath_P.c_str());
}
