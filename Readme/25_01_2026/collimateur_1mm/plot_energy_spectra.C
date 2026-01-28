/*******************************************************************************
 * plot_energy_spectra.C
 * 
 * Script ROOT pour tracer les spectres en énergie dans chaque plan de scoring
 * Séparation des particules PRIMAIRES et SECONDAIRES
 *
 * Usage : root -l 'plot_energy_spectra.C("output.root")'
 *
 * Structure des TTrees:
 * - plane_passages         : Plan 1 (z=18 mm)  - branches: ekin_keV (Double_t), parentID
 * - ScorePlane2_passages   : Plan 2 (z=28 mm)
 * - ScorePlane3_passages   : Plan 3 (z=38 mm)
 * - ScorePlane4_passages   : Plan 4 (z=68 mm)
 * - ScorePlane5_passages   : Plan 5 (z=118 mm)
 * - ScorePlane6_passages   : Plan 6 (z=168 mm)
 *
 * IMPORTANT: ekin_keV est stocké en Double_t (float64), pas Float_t !
 ******************************************************************************/

void plot_energy_spectra(const char* filename = "output.root") {
    
    // Configuration du style
    gStyle->SetOptStat(0);
    gStyle->SetOptTitle(1);
    gStyle->SetHistLineWidth(2);
    
    // Paramètres
    const int nPlanes = 6;
    const double zPlanes[nPlanes] = {18, 28, 38, 68, 118, 168};
    const char* treeNames[nPlanes] = {
        "plane_passages",
        "ScorePlane2_passages",
        "ScorePlane3_passages",
        "ScorePlane4_passages",
        "ScorePlane5_passages",
        "ScorePlane6_passages"
    };
    const int colors[nPlanes] = {kBlue, kRed, kGreen+2, kMagenta, kOrange+1, kCyan+1};
    
    // Paramètres histogrammes
    const int nBins = 100;
    const double Emin = 0.0;   // keV
    const double Emax = 60.0;  // keV
    
    // Ouverture du fichier
    TFile* file = TFile::Open(filename, "READ");
    if (!file || file->IsZombie()) {
        cout << "Erreur: Impossible d'ouvrir " << filename << endl;
        return;
    }
    cout << "Fichier ouvert: " << filename << endl;
    
    // Création des histogrammes - PRIMAIRES
    TH1F* hEprimary[nPlanes];
    for (int i = 0; i < nPlanes; i++) {
        hEprimary[i] = new TH1F(Form("hEprim_P%d", i+1),
                                Form("Plan %d (z = %.0f mm) - Primaires;E (keV);Counts", i+1, zPlanes[i]),
                                nBins, Emin, Emax);
        hEprimary[i]->SetLineColor(colors[i]);
        hEprimary[i]->SetFillColor(colors[i]);
        hEprimary[i]->SetFillStyle(3004);
        hEprimary[i]->SetLineWidth(2);
    }
    
    // Création des histogrammes - SECONDAIRES
    TH1F* hEsecondary[nPlanes];
    for (int i = 0; i < nPlanes; i++) {
        hEsecondary[i] = new TH1F(Form("hEsec_P%d", i+1),
                                  Form("Plan %d (z = %.0f mm) - Secondaires;E (keV);Counts", i+1, zPlanes[i]),
                                  nBins, Emin, Emax);
        hEsecondary[i]->SetLineColor(colors[i]);
        hEsecondary[i]->SetFillColor(colors[i]);
        hEsecondary[i]->SetFillStyle(3005);
        hEsecondary[i]->SetLineWidth(2);
    }
    
    // Lecture des données
    cout << "\n=== Lecture des plans de scoring ===" << endl;
    
    for (int i = 0; i < nPlanes; i++) {
        TTree* tree = (TTree*)file->Get(treeNames[i]);
        
        if (!tree) {
            cout << "  Plan " << i+1 << ": TTree '" << treeNames[i] << "' non trouve!" << endl;
            continue;
        }
        
        // Variables - CORRECTION: Double_t au lieu de Float_t !
        Double_t ekin_keV;
        Int_t parentID;
        
        tree->SetBranchAddress("ekin_keV", &ekin_keV);
        tree->SetBranchAddress("parentID", &parentID);
        
        // Compteurs
        int nPrim = 0, nSec = 0;
        
        // Remplissage
        Long64_t nEntries = tree->GetEntries();
        for (Long64_t j = 0; j < nEntries; j++) {
            tree->GetEntry(j);
            
            if (parentID == 0) {
                // Particule PRIMAIRE
                hEprimary[i]->Fill(ekin_keV);
                nPrim++;
            } else {
                // Particule SECONDAIRE
                hEsecondary[i]->Fill(ekin_keV);
                nSec++;
            }
        }
        
        cout << Form("  Plan %d (z=%3.0f mm): Primaires=%4d (<E>=%.1f keV), Secondaires=%4d", 
                     i+1, zPlanes[i], nPrim, hEprimary[i]->GetMean(), nSec);
        if (nSec > 0) cout << Form(" (<E>=%.1f keV)", hEsecondary[i]->GetMean());
        cout << endl;
    }
    
    // ========================================================================
    // Canvas 1: Spectres PRIMAIRES - Les 6 plans séparément (3x2)
    // ========================================================================
    TCanvas* c1 = new TCanvas("c1", "Spectres primaires par plan", 1400, 900);
    c1->Divide(3, 2);
    
    for (int i = 0; i < nPlanes; i++) {
        c1->cd(i+1);
        gPad->SetLogy();
        gPad->SetGrid();
        gPad->SetLeftMargin(0.12);
        
        if (hEprimary[i]->GetEntries() > 0) {
            hEprimary[i]->SetMinimum(0.5);
            hEprimary[i]->Draw("HIST");
            
            TLatex* tex = new TLatex();
            tex->SetNDC();
            tex->SetTextSize(0.04);
            tex->DrawLatex(0.55, 0.85, Form("N = %.0f", hEprimary[i]->GetEntries()));
            tex->DrawLatex(0.55, 0.78, Form("<E> = %.1f keV", hEprimary[i]->GetMean()));
        } else {
            TLatex* tex = new TLatex(0.5, 0.5, "Pas de donnees");
            tex->SetNDC();
            tex->SetTextAlign(22);
            tex->Draw();
        }
    }
    
    c1->SaveAs("energy_spectra_primaries_byplane.png");
    cout << "\nSauvegarde: energy_spectra_primaries_byplane.png" << endl;
    
    // ========================================================================
    // Canvas 2: Spectres SECONDAIRES - Les 6 plans séparément (3x2)
    // ========================================================================
    TCanvas* c2 = new TCanvas("c2", "Spectres secondaires par plan", 1400, 900);
    c2->Divide(3, 2);
    
    for (int i = 0; i < nPlanes; i++) {
        c2->cd(i+1);
        gPad->SetLogy();
        gPad->SetGrid();
        gPad->SetLeftMargin(0.12);
        
        if (hEsecondary[i]->GetEntries() > 0) {
            hEsecondary[i]->SetMinimum(0.5);
            hEsecondary[i]->Draw("HIST");
            
            TLatex* tex = new TLatex();
            tex->SetNDC();
            tex->SetTextSize(0.04);
            tex->DrawLatex(0.55, 0.85, Form("N = %.0f", hEsecondary[i]->GetEntries()));
            tex->DrawLatex(0.55, 0.78, Form("<E> = %.1f keV", hEsecondary[i]->GetMean()));
        } else {
            TLatex* tex = new TLatex(0.5, 0.5, "Pas de secondaires");
            tex->SetNDC();
            tex->SetTextAlign(22);
            tex->SetTextSize(0.05);
            tex->Draw();
        }
    }
    
    c2->SaveAs("energy_spectra_secondaries_byplane.png");
    cout << "Sauvegarde: energy_spectra_secondaries_byplane.png" << endl;
    
    // ========================================================================
    // Canvas 3: Comparaison PRIMAIRES - Superposition des 6 plans
    // ========================================================================
    TCanvas* c3 = new TCanvas("c3", "Comparaison primaires", 1000, 700);
    c3->SetLogy();
    c3->SetGrid();
    c3->SetLeftMargin(0.12);
    
    double maxY = 0;
    for (int i = 0; i < nPlanes; i++) {
        if (hEprimary[i]->GetMaximum() > maxY) maxY = hEprimary[i]->GetMaximum();
    }
    
    bool first = true;
    for (int i = 0; i < nPlanes; i++) {
        if (hEprimary[i]->GetEntries() > 0) {
            TH1F* hClone = (TH1F*)hEprimary[i]->Clone(Form("hClonePrim%d", i));
            hClone->SetFillStyle(0);
            
            if (first) {
                hClone->SetTitle("Spectres PRIMAIRES - Tous les plans;E (keV);Counts");
                hClone->SetMaximum(maxY * 2);
                hClone->SetMinimum(0.5);
                hClone->Draw("HIST");
                first = false;
            } else {
                hClone->Draw("HIST SAME");
            }
        }
    }
    
    TLegend* leg3 = new TLegend(0.65, 0.50, 0.88, 0.88);
    leg3->SetBorderSize(0);
    leg3->SetFillStyle(0);
    leg3->SetHeader("PRIMAIRES", "C");
    for (int i = 0; i < nPlanes; i++) {
        leg3->AddEntry(hEprimary[i], Form("Plan %d (z=%.0f mm) N=%.0f", 
                       i+1, zPlanes[i], hEprimary[i]->GetEntries()), "l");
    }
    leg3->Draw();
    
    c3->SaveAs("energy_spectra_primaries_comparison.png");
    cout << "Sauvegarde: energy_spectra_primaries_comparison.png" << endl;
    
    // ========================================================================
    // Canvas 4: Comparaison SECONDAIRES - Superposition des 6 plans
    // ========================================================================
    TCanvas* c4 = new TCanvas("c4", "Comparaison secondaires", 1000, 700);
    c4->SetLogy();
    c4->SetGrid();
    c4->SetLeftMargin(0.12);
    
    maxY = 0;
    for (int i = 0; i < nPlanes; i++) {
        if (hEsecondary[i]->GetMaximum() > maxY) maxY = hEsecondary[i]->GetMaximum();
    }
    
    first = true;
    bool hasSecondaries = false;
    for (int i = 0; i < nPlanes; i++) {
        if (hEsecondary[i]->GetEntries() > 0) {
            hasSecondaries = true;
            TH1F* hClone = (TH1F*)hEsecondary[i]->Clone(Form("hCloneSec%d", i));
            hClone->SetFillStyle(0);
            
            if (first) {
                hClone->SetTitle("Spectres SECONDAIRES - Tous les plans;E (keV);Counts");
                hClone->SetMaximum(maxY * 2);
                hClone->SetMinimum(0.5);
                hClone->Draw("HIST");
                first = false;
            } else {
                hClone->Draw("HIST SAME");
            }
        }
    }
    
    if (!hasSecondaries) {
        TLatex* tex = new TLatex(0.5, 0.5, "Aucune particule secondaire detectee");
        tex->SetNDC();
        tex->SetTextAlign(22);
        tex->SetTextSize(0.05);
        tex->Draw();
    } else {
        TLegend* leg4 = new TLegend(0.65, 0.50, 0.88, 0.88);
        leg4->SetBorderSize(0);
        leg4->SetFillStyle(0);
        leg4->SetHeader("SECONDAIRES", "C");
        for (int i = 0; i < nPlanes; i++) {
            leg4->AddEntry(hEsecondary[i], Form("Plan %d (z=%.0f mm) N=%.0f", 
                           i+1, zPlanes[i], hEsecondary[i]->GetEntries()), "l");
        }
        leg4->Draw();
    }
    
    c4->SaveAs("energy_spectra_secondaries_comparison.png");
    cout << "Sauvegarde: energy_spectra_secondaries_comparison.png" << endl;
    
    // ========================================================================
    // Canvas 5: Primaires vs Secondaires par plan (2x3)
    // ========================================================================
    TCanvas* c5 = new TCanvas("c5", "Primaires vs Secondaires", 1400, 900);
    c5->Divide(3, 2);
    
    for (int i = 0; i < nPlanes; i++) {
        c5->cd(i+1);
        gPad->SetLogy();
        gPad->SetGrid();
        gPad->SetLeftMargin(0.12);
        
        TH1F* hPrim = (TH1F*)hEprimary[i]->Clone(Form("hPrimVsSec_P%d", i));
        TH1F* hSec = (TH1F*)hEsecondary[i]->Clone(Form("hSecVsPrim_P%d", i));
        
        hPrim->SetFillStyle(0);
        hPrim->SetLineColor(kBlue);
        hSec->SetFillStyle(0);
        hSec->SetLineColor(kRed);
        
        double max = TMath::Max(hPrim->GetMaximum(), hSec->GetMaximum());
        
        hPrim->SetTitle(Form("Plan %d (z = %.0f mm);E (keV);Counts", i+1, zPlanes[i]));
        hPrim->SetMaximum(max * 2);
        hPrim->SetMinimum(0.5);
        hPrim->Draw("HIST");
        
        if (hSec->GetEntries() > 0) {
            hSec->Draw("HIST SAME");
        }
        
        TLegend* leg = new TLegend(0.55, 0.75, 0.88, 0.88);
        leg->SetBorderSize(0);
        leg->SetFillStyle(0);
        leg->SetTextSize(0.035);
        leg->AddEntry(hPrim, Form("Prim (N=%.0f)", hPrim->GetEntries()), "l");
        leg->AddEntry(hSec, Form("Sec (N=%.0f)", hSec->GetEntries()), "l");
        leg->Draw();
    }
    
    c5->SaveAs("energy_spectra_prim_vs_sec.png");
    cout << "Sauvegarde: energy_spectra_prim_vs_sec.png" << endl;
    
    // ========================================================================
    // Canvas 6: Résumé (4 plots)
    // ========================================================================
    TCanvas* c6 = new TCanvas("c6", "Resume", 1200, 900);
    c6->Divide(2, 2);
    
    // Plot 1: Tous primaires superposés
    c6->cd(1);
    gPad->SetLogy();
    gPad->SetGrid();
    first = true;
    for (int i = 0; i < nPlanes; i++) {
        if (hEprimary[i]->GetEntries() > 0) {
            TH1F* hClone = (TH1F*)hEprimary[i]->Clone();
            hClone->SetFillStyle(0);
            if (first) {
                hClone->SetTitle("PRIMAIRES - Tous plans;E (keV);Counts");
                hClone->Draw("HIST");
                first = false;
            } else {
                hClone->Draw("HIST SAME");
            }
        }
    }
    
    // Plot 2: Tous secondaires superposés
    c6->cd(2);
    gPad->SetLogy();
    gPad->SetGrid();
    first = true;
    for (int i = 0; i < nPlanes; i++) {
        if (hEsecondary[i]->GetEntries() > 0) {
            TH1F* hClone = (TH1F*)hEsecondary[i]->Clone();
            hClone->SetFillStyle(0);
            if (first) {
                hClone->SetTitle("SECONDAIRES - Tous plans;E (keV);Counts");
                hClone->Draw("HIST");
                first = false;
            } else {
                hClone->Draw("HIST SAME");
            }
        }
    }
    if (first) {
        TLatex* tex = new TLatex(0.5, 0.5, "Pas de secondaires");
        tex->SetNDC();
        tex->SetTextAlign(22);
        tex->Draw();
    }
    
    // Plot 3: Plan 1 - Prim vs Sec
    c6->cd(3);
    gPad->SetLogy();
    gPad->SetGrid();
    TH1F* hP1prim = (TH1F*)hEprimary[0]->Clone("hP1prim_sum");
    TH1F* hP1sec = (TH1F*)hEsecondary[0]->Clone("hP1sec_sum");
    hP1prim->SetFillStyle(0);
    hP1prim->SetLineColor(kBlue);
    hP1sec->SetFillStyle(0);
    hP1sec->SetLineColor(kRed);
    hP1prim->SetTitle("Plan 1 (z=18 mm) - Prim vs Sec;E (keV);Counts");
    hP1prim->Draw("HIST");
    if (hP1sec->GetEntries() > 0) hP1sec->Draw("HIST SAME");
    TLegend* legP1 = new TLegend(0.6, 0.75, 0.88, 0.88);
    legP1->SetBorderSize(0);
    legP1->AddEntry(hP1prim, "Primaires", "l");
    legP1->AddEntry(hP1sec, "Secondaires", "l");
    legP1->Draw();
    
    // Plot 4: Plan 6 - Prim vs Sec
    c6->cd(4);
    gPad->SetLogy();
    gPad->SetGrid();
    TH1F* hP6prim = (TH1F*)hEprimary[5]->Clone("hP6prim_sum");
    TH1F* hP6sec = (TH1F*)hEsecondary[5]->Clone("hP6sec_sum");
    hP6prim->SetFillStyle(0);
    hP6prim->SetLineColor(kBlue);
    hP6sec->SetFillStyle(0);
    hP6sec->SetLineColor(kRed);
    hP6prim->SetTitle("Plan 6 (z=168 mm) - Prim vs Sec;E (keV);Counts");
    hP6prim->Draw("HIST");
    if (hP6sec->GetEntries() > 0) hP6sec->Draw("HIST SAME");
    TLegend* legP6 = new TLegend(0.6, 0.75, 0.88, 0.88);
    legP6->SetBorderSize(0);
    legP6->AddEntry(hP6prim, "Primaires", "l");
    legP6->AddEntry(hP6sec, "Secondaires", "l");
    legP6->Draw();
    
    c6->SaveAs("energy_spectra_summary.png");
    cout << "Sauvegarde: energy_spectra_summary.png" << endl;
    
    // ========================================================================
    // Sauvegarde des histogrammes
    // ========================================================================
    TFile* outFile = new TFile("energy_spectra_histograms.root", "RECREATE");
    for (int i = 0; i < nPlanes; i++) {
        hEprimary[i]->Write();
        hEsecondary[i]->Write();
    }
    outFile->Close();
    cout << "Sauvegarde: energy_spectra_histograms.root" << endl;
    
    // ========================================================================
    // Résumé
    // ========================================================================
    cout << "\n========================================" << endl;
    cout << "RESUME - PRIMAIRES vs SECONDAIRES" << endl;
    cout << "========================================" << endl;
    cout << "\n         PRIMAIRES                    SECONDAIRES" << endl;
    cout << "Plan  z(mm)  N_prim  <E>(keV)        N_sec   <E>(keV)" << endl;
    cout << "----  -----  ------  --------        -----   --------" << endl;
    for (int i = 0; i < nPlanes; i++) {
        cout << Form("  %d    %3.0f    %5.0f    %6.2f", 
                     i+1, zPlanes[i], 
                     hEprimary[i]->GetEntries(),
                     hEprimary[i]->GetMean());
        if (hEsecondary[i]->GetEntries() > 0) {
            cout << Form("          %5.0f    %6.2f",
                         hEsecondary[i]->GetEntries(),
                         hEsecondary[i]->GetMean());
        } else {
            cout << "              0       -";
        }
        cout << endl;
    }
    cout << "========================================\n" << endl;
}
