
#include "TCanvas.h"
#include "def_tree.h"
#include "HCollector.h"
#include "TFile.h"
#include "TLegend.h"
#include <cmath>
#include "TH1F.h"
#include "TStyle.h"
#include "TLine.h"
#include "Q.h"
#include "functions.h"

#include <map>
#include <vector>
#include <string>
#include <iostream>
#include <fstream>
#include <sys/stat.h>
#include <cstdio>
#include <cstring>
#include "TreeAccess.h"
// #include "TreeAccess_F.h"

using namespace std;

void transverse_mass(const char *filename, const char *histo, int var_int, const char *var_name, const char *var_latex, int Nbin, float min, float max)
{

    // ofstream cout("cout_data.txt");
    const float Lumi = 25.77e3;
    TFile *file1 = new TFile(filename);
    TH2D *histo1 = (TH2D *)file1->Get(histo);

    init_tree();
    // TFile *file = TFile::Open("/storage_tmp/atlas/fanti/darkphoton-run3/data_looseph/user.piazza:user.piazza.v2.data23_13p6TeV.periodAllYear.physics_Main_minitrees_y.merged.root");
    // TTree *tree = dynamic_cast<TTree *>(file->Get("data"));
    // TreeAccess *TA = new TreeAccess("/storage_tmp/atlas/fanti/darkphoton-run3/data_looseph/user.piazza:user.piazza.v2.data23_13p6TeV.periodAllYear.physics_Main_minitrees_y.merged.root", "data", false, Lumi);

    TreeAccess *TA_data = new TreeAccess("/storage_tmp/atlas/fpiazza/monophotonRun3/Ntuples/MC23c_v3_new/merged/data_y.root", "nominal", false, Lumi);
    TreeAccess *TA_yjetsd = new TreeAccess("/storage_tmp/atlas/fpiazza/monophotonRun3/Ntuples/MC23c_v3_new/merged/gammajets_direct_y.root", "nominal", true, Lumi);
    TreeAccess *TA_yjetsf = new TreeAccess("/storage_tmp/atlas/fpiazza/monophotonRun3/Ntuples/MC23c_v3_new/merged/gammajets_frag_y.root", "nominal", true, Lumi);
    TreeAccess *TA_Zjets = new TreeAccess("/storage_tmp/atlas/fpiazza/monophotonRun3/Ntuples/MC23c_v3_new/merged/Zjets_y.root", "nominal", true, Lumi);
    TreeAccess *TA_Wjets = new TreeAccess("/storage_tmp/atlas/fpiazza/monophotonRun3/Ntuples/MC23c_v3_new/merged/Wjets_y.root", "nominal", true, Lumi);
    TreeAccess *TA_dijets = new TreeAccess("/storage_tmp/atlas/fpiazza/monophotonRun3/Ntuples/MC23c_v3_new/merged/dijets_y.root", "nominal", true, Lumi);
    TreeAccess *TA_Zy = new TreeAccess("/storage_tmp/atlas/fpiazza/monophotonRun3/Ntuples/MC23c_v3_new/merged/Zgamma_y.root", "nominal", true, Lumi);
    TreeAccess *TA_Wy = new TreeAccess("/storage_tmp/atlas/fpiazza/monophotonRun3/Ntuples/MC23c_v3_new/merged/Wgamma_y.root", "nominal", true, Lumi);

    vector<TreeAccess *> trees_SR;
    trees_SR.push_back(TA_data);
    trees_SR.push_back(TA_yjetsf);
    trees_SR.push_back(TA_Zjets);
    trees_SR.push_back(TA_Wjets);
    trees_SR.push_back(TA_dijets);

    vector<TreeAccess *> trees_CR;
    trees_CR.push_back(TA_data);
    trees_CR.push_back(TA_yjetsd);
    trees_CR.push_back(TA_yjetsf);
    trees_CR.push_back(TA_Zjets);
    trees_CR.push_back(TA_Wjets);
    trees_CR.push_back(TA_dijets);
    trees_CR.push_back(TA_Zy);
    trees_CR.push_back(TA_Wy);

    // vector<const char *> colors = {"kBlue", "kGreen", "kOrange", "kPurple", "kMagenta", "kCyan"};
    vector<int> colors_SR = {0, 3, 4, 5, 6};
    vector<int> colors_CR = {0, 3, 4, 5, 6, 7, 8, 9};
    vector<const char *> sample_SR = {"data", "yjets_frag", "Zjets", "Wjets", "dijets"};
    vector<const char *> sample_CR = {"data", "yjets_direct", "yjets_frag", "Zjets", "Wjets", "dijets", "Zy", "Wy"};
    int N_sample_SR = 5;
    int N_sample_CR = 8;

    vector<TH1F *> histo_mT_SR;
    for (int i = 0; i < N_sample_SR; i++)
    {
        TH1F *histo = new TH1F(var_name, Form("%s; %s; #", var_name, var_latex), Nbin, min, max);
        histo->SetFillColor(colors_SR[i]);
        histo->SetFillStyle(1001);
        histo_mT_SR.push_back(histo);
    }

    vector<TH1F *> histo_mT_SR_pre;
    for (int i = 0; i < N_sample_SR; i++)
    {
        TH1F *histo = new TH1F(var_name, Form("%s; %s; #", var_name, var_latex), Nbin, min, max);
        histo->SetFillColor(colors_SR[i]);
        histo->SetFillStyle(1001);
        histo_mT_SR_pre.push_back(histo);
    }

    vector<TH1F *> histo_mT_CR;
    for (int i = 0; i < N_sample_CR; i++)
    {
        TH1F *histo = new TH1F(var_name, Form("%s; %s; #", var_name, var_latex), Nbin, min, max);
        histo->SetFillColor(colors_CR[i]);
        histo->SetFillStyle(1001);
        histo_mT_CR.push_back(histo);
    }
    // histo pre selezioni

    vector<TH1F *> histo_mT_CR_pre;
    for (int i = 0; i < N_sample_CR; i++)
    {
        TH1F *histo = new TH1F(var_name, Form("%s; %s; #", var_name, var_latex), Nbin, min, max);
        histo->SetFillColor(colors_CR[i]);
        histo->SetFillStyle(1001);
        histo_mT_CR_pre.push_back(histo);
    }

    THStack *stack_SR = new THStack("stack", Form("%s; %s; #", var_name, var_latex));

    THStack *stack_CR = new THStack("stack", Form("%s; %s; #", var_name, var_latex));

    THStack *stack_SR_pre = new THStack("stack", Form("%s; %s; #", var_name, var_latex));

    THStack *stack_CR_pre = new THStack("stack", Form("%s; %s; #", var_name, var_latex));

    TLegend *legend_SR = new TLegend(0.78, 0.5, 0.98, 0.7);
    TLegend *legend_CR = new TLegend(0.78, 0.5, 0.98, 0.7);
    TLegend *legend_SR_pre = new TLegend(0.78, 0.5, 0.98, 0.7);
    TLegend *legend_CR_pre = new TLegend(0.78, 0.5, 0.98, 0.7);

    const char *var_string;
    int cut = 0;
    // "/users2/gmaineri/master/data_merged.root", "nominal", false, Lumi);
    // TreeAccess *TA = new TreeAccess("Samples/data23_y.root", "nominal", false, Lumi);

    for (int i = 0; i < N_sample_SR; i++)
    {
        unsigned int Nevt = trees_SR[i]->tree->GetEntries();
        cout << Nevt << endl;
        // loop su tutti gli eventi
        for (unsigned int ievt = 0; ievt < Nevt; ++ievt)
        {

            bool pass = trees_SR[i]->load(ievt);

            if ((ievt % 1000) == 0)
            {
                cout << "\r event " << ievt << " of " << Nevt << flush;
            };

            /*if(TA->ph_pt->size()==0)
              continue;
        */
            if (trees_SR[i]->ph_eta->size() == 0)
                continue;
            float weight = trees_SR[i]->mc_tot_weight();
            vector<float> *jet_pt;
            vector<float> *jet_eta;
            vector<float> *jet_phi;
            vector<float> *jet_m;
            int n_jet = trees_SR[i]->n_jet;
            if (n_jet > 1)
            {
                jet_pt = trees_SR[i]->jet_pt;
                //   cout << "pt jet 0 " << TA->jet_ptrees_SR[i]->at(0) << endl;
                jet_eta = trees_SR[i]->jet_eta;
                jet_phi = trees_SR[i]->jet_phi;
                jet_m = trees_SR[i]->jet_m;
                // cout << "n jet > 1 " << endl;
            }

            float pT = trees_SR[i]->ph_pt->at(0);
            float eta = trees_SR[i]->ph_eta->at(0);
            int etatype = get_eta_type(eta);
            float caloisol = trees_SR[i]->ph_topoetcone40->at(0);
            float caloisol_rel = (caloisol - 2450.) / pT;

            float ff = histo1->GetBinContent(1, etatype);

            float dphi_j1_j2 = (n_jet > 1) ? trees_SR[i]->get_dphi_j1_j2(jet_pt, jet_eta, jet_phi, jet_m, n_jet) : 0;

            float var = 0;

            if (var_int == 0)
            {
                var = trees_SR[i]->met_tst_et;
                var_string = "pTmiss";
                cut = TreeAccess::fed_all_nopTmiss;
            };
            if (var_int == 1)
            {
                var = trees_SR[i]->ph_pt->at(0);
                var_string = "phPT";
                cut = TreeAccess::fed_all_nophpT;
            };

            if (var_int == 2)
            {
                var = trees_SR[i]->mT();
                var_string = "mT";
                cut = TreeAccess::fed_all_nomT;
            };
            if (var_int == 3)
            {
                var = trees_SR[i]->dphi_pTmiss_jet();
                var_string = "dphi_ptmiss_jet";
                cut = TreeAccess::fed_all_nodphi_ptmiss_jet;
            };
            if (var_int == 4)
            {
                var = trees_SR[i]->met_tst_sig;
                var_string = "met_sig";
                cut = TreeAccess::fed_all_nomet_sig;
            };
            if (var_int == 5)
            {
                var = trees_SR[i]->met_tst_noJVT_et - trees_SR[i]->met_tst_et;
                var_string = "delta_met";
                cut = TreeAccess::fed_all_nodelta_met;
            };

            // ne mancano tre, 6 7 8
            if (var_int == 9)
            {
                var = dphi_j1_j2;
                var_string = "dphi_j1_j2";
                cut = TreeAccess::fed_dphi_met_jetterm;
            };

            if (etatype == 3)
            {
                continue;
            }

            if (i == 3)
            {
                if (trees_SR[i]->run == 700777)
                    continue;

                if (trees_SR[i]->run == 700778)
                    continue;

                if (trees_SR[i]->run == 700779)
                    continue;
            }

            if (i == 2)
            {

                if (trees_SR[i]->run == 700786)
                    continue;

                if (trees_SR[i]->run == 700787)
                    continue;

                if (trees_SR[i]->run == 700788)
                    continue;
            }
            if (i == 0)
            {
                if (caloisol_rel > 0.1)
                {
                    if (trees_CR[i]->in_cat[TreeAccess::fed_all])
                    {

                        histo_mT_SR_pre[i]->Fill(var, ff * weight);
                    };

                    if (trees_SR[i]->in_cat[cut])
                    {

                        histo_mT_SR[i]->Fill(var, ff * weight);
                    };
                }
            }
            else
            {
                if (caloisol_rel < 0.022)
                {
                    if (trees_SR[i]->in_cat[TreeAccess::fed_all])
                    {

                        histo_mT_SR_pre[i]->Fill(var, weight);
                    };

                    if (trees_SR[i]->in_cat[cut])
                    {

                        histo_mT_SR[i]->Fill(var, weight);
                    };
                };
            };

        } // loop eventi

        cout << "fine loop " << endl;
        if (i != 0)
        {
            stack_SR->Add(histo_mT_SR[i]);

            stack_CR->Add(histo_mT_CR[i]);

            stack_SR_pre->Add(histo_mT_SR_pre[i]);

            stack_CR_pre->Add(histo_mT_CR_pre[i]);
        };

        cout << "stack" << endl;
        legend_SR->AddEntry(histo_mT_SR[i], sample_SR[i], "f");
        legend_CR->AddEntry(histo_mT_CR[i], sample_CR[i], "f");
        legend_SR_pre->AddEntry(histo_mT_SR_pre[i], sample_SR[i], "f");
        legend_CR_pre->AddEntry(histo_mT_CR_pre[i], sample_CR[i], "f");

        cout << "legend" << endl;

    } // loop processo

    TCanvas *canvas = new TCanvas("canvas", "Canvas", 800, 600);
    canvas->cd();
    canvas->SetLogy();
    stack_SR->Draw("histe");
    histo_mT_SR[0]->SetLineColor(2);
    histo_mT_SR[0]->Draw("same");
    legend_SR->Draw("same");
    canvas->SaveAs(Form("%s_SR.pdf", var_string));

    TCanvas *canvas_pre = new TCanvas("canvas", "Canvas", 800, 600);
    canvas_pre->cd();
    canvas_pre->SetLogy(); 

    histo_mT_SR_pre[0]->SetLineColor(2);
    histo_mT_SR_pre[0]->Draw();
    stack_SR_pre->Draw("histe same");
    legend_SR_pre->Draw("same");
    canvas_pre->SaveAs(Form("%s_SR_pre.pdf", var_string));

    // ora quelli con i ff e alcuni run number tolti

    TCanvas *canvas2 = new TCanvas("canvas", "Canvas", 800, 600);
    canvas2->cd();
    histo_mT_CR[0]->SetLineColor(2);

    stack_CR->Draw("hist");
    histo_mT_CR[0]->Draw("same");
    legend_CR->Draw("same");
    canvas2->SaveAs(Form("%s_CR.pdf", var_string));

    TCanvas *canvas2_pre = new TCanvas("canvas", "Canvas", 800, 600);
    canvas2_pre->cd();
    histo_mT_CR_pre[0]->SetLineColor(2);
    histo_mT_CR_pre[0]->Draw();
    stack_CR_pre->Draw("hist same");
    legend_CR_pre->Draw("same");
    canvas2_pre->SaveAs(Form("%s_CR_pre.pdf", var_string));

    delete TA_data;
    delete TA_yjetsd;
    delete TA_yjetsf;
    delete TA_dijets;
    delete TA_Zjets;
    delete TA_Wjets;
    delete TA_Zy;
    delete TA_Wy;
}