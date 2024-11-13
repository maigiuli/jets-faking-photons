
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

#include <iostream>
#include <fstream>
#include <sys/stat.h>
#include <cstdio>
#include <cstring>
// mu =0, med=1
// O = 0 etaincl, O = 1 ptincl

void ff_final(const char *filename, const char *R, const char *Rb, int O, int mumed, const char *trigger)
{

    gROOT->SetBatch(kTRUE);
    TFile *file = new TFile(filename);

    TCanvas *canvas2 = new TCanvas("canvas", "Canvas", 800, 600);
    const char *mumed_s;

    if (O == 0)
    {
        const char *opz = "etaincl";
        TFile *fout = new TFile(Form("ff_%s_%s_%s_%s.root", R, Rb, opz, trigger), "recreate");

        TH2F *colorMap = new TH2F(Form("ff_%s_%s_%s", R, Rb, opz), Form("ff_%s_%s_%s", R, Rb, opz), 1, 0, 1, 6, 0, 6);

        for (int i = 3; i < 9; i++)
        {
            const char *stringah;
            if (mumed == 0)
            {
                stringah = Form("hisol_extr_tight_from_loose_DATA_etabin00_ptbin0%d", i);
                mumed_s = "mu";
            };

            if (mumed == 1)
            {
                stringah = Form("hisol_extr_med_tight_from_loose_DATA_etabin00_ptbin0%d", i);
                mumed_s = "med";
            };

            TH1F *h = (TH1F *)file->Get(stringah);

            double val, err;
            val = h->IntegralAndError(0, 102, err);
            Q nSR(val, err);

            // calcolo numero di fake nella CR
            val = h->IntegralAndError(110, 300, err);
            Q nCR(val, err);

            Q ff = nSR / nCR;

            colorMap->SetBinContent(1, i - 2, ff.getVal());
            colorMap->SetBinError(1, i - 2, ff.getErr());
        };

        colorMap->SetZTitle("Fake factor");
        const char *ptbin[6] = {"ptbin03", "ptbin04", "ptbin05", "ptbin06", "ptbin07", "ptbin08"};

        int i = 0;
        for (const char *p : ptbin)
        {
            colorMap->GetYaxis()->SetBinLabel(i + 1, ptbin[i]);
            i += 1;
        }

        canvas2->cd();
        gStyle->SetOptStat(0);
        colorMap->Draw("COLZ texte");
        colorMap->Write();

        canvas2->Update();

        canvas2->SaveAs(Form("ff_final/ff_%s_%s_%s_%s.pdf", R, Rb, opz, trigger));
        fout->Close();
    }

    if (O == 1)
    {

        const char *opz = "ptincl";
        TFile *fout = new TFile(Form("ff_%s_%s_%s_%s.root", R, Rb, opz, trigger), "recreate");

        TH2F *colorMap = new TH2F(Form("ff_%s_%s_%s", R, Rb, opz), Form("ff_%s_%s_%s", R, Rb, opz), 1, 0, 1, 5, 0, 5);

        for (int i = 1; i < 6; i++)
        {

            const char *stringah;
            if (mumed == 0)
            {
                stringah = Form("hisol_extr_tight_from_loose_DATA_etabin0%d_ptbin00", i);
                mumed_s = "mu";
            };

            if (mumed == 1)
            {
                stringah = Form("hisol_extr_med_tight_from_loose_DATA_etabin0%d_ptbin00", i);
                mumed_s = "med";
            };

            TH1F *h = (TH1F *)file->Get(stringah);

            double val, err;
            val = h->IntegralAndError(0, 102, err);
            Q nSR(val, err);

            // calcolo numero di fake nella CR
            val = h->IntegralAndError(110, 300, err);
            // val = h->IntegralAndError(103, 300, err);

            Q nCR(val, err);

            Q ff = nSR / nCR;

            if (i != 3)
            {
                colorMap->SetBinContent(1, i, ff.getVal());
                colorMap->SetBinError(1, i, ff.getErr());
            };
        };

        colorMap->SetZTitle("Fake factor");
        const char *etabin[5] = {"etabin01", "etabin02", "etabin03", "etabin04", "etabin05"};

        int i = 0;
        for (const char *e : etabin)
        {
            colorMap->GetYaxis()->SetBinLabel(i + 1, etabin[i]);
            i += 1;
        }

        canvas2->cd();
        gStyle->SetOptStat(0);
        colorMap->Draw("COLZ texte");
        colorMap->Write();

        canvas2->Update();

        canvas2->SaveAs(Form("ff_final/ff_%s_%s_%s_%s.pdf", R, Rb, opz, trigger));
        fout->Close();
    }

    // voglio grafici di confronto tra i loose per ogni bin
}

void ff_final_all()
{

    // mu =0, med=1
    // O = 0 etaincl, O = 1 ptincl
    ff_final("extr_final_final/study_fjy_isol_transforms_output_R=0.58_Rb=1.02_100.000000__trigger_lept_new.root", "R=0.58", "R=1.02", 1, 1, "lept");
    ff_final("extr_final_final/study_fjy_isol_transforms_output_R=0.79_Rb=1.02_100.000000__trigger_lept_new.root", "R=0.79", "R=1.02", 1, 1, "lept");
    ff_final("extr_final_final/study_fjy_isol_transforms_output_R=1.00_Rb=1.02_100.000000__trigger_lept_new.root", "R=1.00", "R=1.02", 1, 1, "lept");
    ff_final("extr_final_final/study_fjy_isol_transforms_output_R=0.79_Rb=1.04_100.000000__trigger_lept_new.root", "R=0.79", "R=1.04", 1, 1, "lept");
    ff_final("extr_final_final/study_fjy_isol_transforms_output_R=0.79_Rb=1.00_100.000000__trigger_lept_new.root", "R=0.79", "R=1.00", 1, 1, "lept");

    ff_final("extr_final_final/study_fjy_isol_transforms_output_R=0.82_Rb=1.06_100.000000__trigger_met90_new.root", "R=0.82", "R=1.06", 0, 1, "met90");
    ff_final("extr_final_final/study_fjy_isol_transforms_output_R=0.82_Rb=1.12_100.000000__trigger_met90_new.root", "R=0.82", "R=1.12", 0, 1, "met90");
    ff_final("extr_final_final/study_fjy_isol_transforms_output_R=0.82_Rb=1.00_100.000000__trigger_met90_new.root", "R=0.82", "R=1.00", 0, 1, "met90");
    ff_final("extr_final_final/study_fjy_isol_transforms_output_R=0.64_Rb=1.06_100.000000__trigger_met90_new.root", "R=0.64", "R=1.06", 0, 1, "met90");
    ff_final("extr_final_final/study_fjy_isol_transforms_output_R=1.00_Rb=1.06_100.000000__trigger_met90_new.root", "R=1.00", "R=1.06", 0, 1, "met90");

    ff_final("extr_final_final/study_fjy_isol_transforms_output_R=1.10_Rb=1.36_100.000000__trigger_g50_met70_mt80_new.root", "R=1.10", "R=1.36", 0, 1, "g50_met70_mt80");
    ff_final("extr_final_final/study_fjy_isol_transforms_output_R=1.10_Rb=1.72_100.000000__trigger_g50_met70_mt80_new.root", "R=1.10", "R=1.72", 0, 1, "g50_met70_mt80");
    ff_final("extr_final_final/study_fjy_isol_transforms_output_R=1.10_Rb=1.00_100.000000__trigger_g50_met70_mt80_new.root", "R=1.10", "R=1.00", 0, 1, "g50_met70_mt80");
    ff_final("extr_final_final/study_fjy_isol_transforms_output_R=1.20_Rb=1.36_100.000000__trigger_g50_met70_mt80_new.root", "R=1.20", "R=1.36", 0, 1, "g50_met70_mt80");
    ff_final("extr_final_final/study_fjy_isol_transforms_output_R=1.00_Rb=1.36_100.000000__trigger_g50_met70_mt80_new.root", "R=1.00", "R=1.36", 0, 1, "g50_met70_mt80");

    ff_final("extr_final_final/study_fjy_isol_transforms_output_R=1.06_Rb=1.28_100.000000__trigger_g50_met70_mt80_new.root", "R=1.06", "R=1.28", 1, 1, "g50_met70_mt80");
    ff_final("extr_final_final/study_fjy_isol_transforms_output_R=1.00_Rb=1.28_100.000000__trigger_g50_met70_mt80_new.root", "R=1.00", "R=1.28", 1, 1, "g50_met70_mt80");
    ff_final("extr_final_final/study_fjy_isol_transforms_output_R=1.12_Rb=1.28_100.000000__trigger_g50_met70_mt80_new.root", "R=1.12", "R=1.28", 1, 1, "g50_met70_mt80");
    ff_final("extr_final_final/study_fjy_isol_transforms_output_R=1.06_Rb=1.00_100.000000__trigger_g50_met70_mt80_new.root", "R=1.06", "R=1.00", 1, 1, "g50_met70_mt80");
    ff_final("extr_final_final/study_fjy_isol_transforms_output_R=1.06_Rb=1.56_100.000000__trigger_g50_met70_mt80_new.root", "R=1.06", "R=1.56", 1, 1, "g50_met70_mt80");
    // void ff_final(const char *filename, const char *R, int O, int mumed)
}