/*******************************************************************************
 * plot_analyse_sphere.C
 * 
 * Script ROOT pour analyser les dépôts d'énergie dans la sphère de comptage
 * (WaterSphere)
 *
 * Usage : root -l 'plot_analyse_sphere.C("output.root")'
 *
 * Structure des TTrees:
 * - SphereHits : Event, x, y, z, Edep, particle_pdg, particle_name, process_name
 * - SphereStats : Event, NbHits, TotalEdep, MeanEdep, MaxEdep, MostCommonParticle
 *
 * Histogrammes générés:
 * - Distribution des Edep par hit
 * - Distribution de TotalEdep par événement
 * - Distribution du nombre de hits par événement
 * - Position des hits (x, y, z)
 * - Distribution par type de particule
 ******************************************************************************/

void plot_analyse_sphere(const char* filename = "output.root") {
    
    // Configuration du style
    gStyle->SetOptStat(0);
    gStyle->SetOptTitle(1);
    gStyle->SetHistLineWidth(2);
    gStyle->SetPalette(kRainBow);
    
    // Ouverture du fichier
    TFile* file = TFile::Open(filename, "READ");
    if (!file || file->IsZombie()) {
        cout << "Erreur: Impossible d'ouvrir " << filename << endl;
        return;
    }
    cout << "Fichier ouvert: " << filename << endl;
    
    // ========================================================================
    // Lecture du TTree SphereHits (dépôts individuels)
    // ========================================================================
    
    TTree* treeHits = (TTree*)file->Get("SphereHits");
    
    // Création des histogrammes pour SphereHits
    TH1F* hEdep = new TH1F("hEdep", "Energie deposee par hit;E_{dep} (keV);Counts", 100, 0, 50);
    hEdep->SetLineColor(kBlue);
    hEdep->SetFillColor(kBlue);
    hEdep->SetFillStyle(3004);
    hEdep->SetLineWidth(2);
    
    TH1F* hPosX = new TH1F("hPosX", "Position X des hits;X (mm);Counts", 100, -5, 5);
    TH1F* hPosY = new TH1F("hPosY", "Position Y des hits;Y (mm);Counts", 100, -5, 5);
    TH1F* hPosZ = new TH1F("hPosZ", "Position Z des hits;Z (mm);Counts", 100, 182, 198);
    TH2F* hPosXY = new TH2F("hPosXY", "Position XY des hits;X (mm);Y (mm)", 50, -5, 5, 50, -5, 5);
    
    TH1F* hPDG = new TH1F("hPDG", "Type de particule (PDG);PDG code;Counts", 100, -50, 50);
    
    hPosX->SetLineColor(kRed);
    hPosY->SetLineColor(kGreen+2);
    hPosZ->SetLineColor(kBlue);
    
    int nHitsTotal = 0;
    
    if (treeHits) {
        cout << "\n=== Lecture SphereHits ===" << endl;
        cout << "  Entrees: " << treeHits->GetEntries() << endl;
        
        // Variables - IMPORTANT: Double_t pour x, y, z, Edep
        Int_t event;
        Double_t x, y, z, Edep;
        Int_t particle_pdg;
        
        treeHits->SetBranchAddress("Event", &event);
        treeHits->SetBranchAddress("x", &x);
        treeHits->SetBranchAddress("y", &y);
        treeHits->SetBranchAddress("z", &z);
        treeHits->SetBranchAddress("Edep", &Edep);
        treeHits->SetBranchAddress("particle_pdg", &particle_pdg);
        
        Long64_t nEntries = treeHits->GetEntries();
        for (Long64_t i = 0; i < nEntries; i++) {
            treeHits->GetEntry(i);
            
            hEdep->Fill(Edep);
            hPosX->Fill(x);
            hPosY->Fill(y);
            hPosZ->Fill(z);
            hPosXY->Fill(x, y);
            hPDG->Fill(particle_pdg);
            nHitsTotal++;
        }
        
        cout << "  Hits lus: " << nHitsTotal << endl;
        if (nHitsTotal > 0) {
            cout << "  <Edep> = " << hEdep->GetMean() << " keV" << endl;
        }
    } else {
        cout << "  TTree SphereHits non trouve!" << endl;
    }
    
    // ========================================================================
    // Lecture du TTree SphereStats (statistiques par événement)
    // ========================================================================
    
    TTree* treeStats = (TTree*)file->Get("SphereStats");
    
    // Histogrammes pour SphereStats
    TH1F* hNbHits = new TH1F("hNbHits", "Nombre de hits par evenement;N_{hits};Counts", 20, 0, 20);
    hNbHits->SetLineColor(kRed);
    hNbHits->SetFillColor(kRed);
    hNbHits->SetFillStyle(3005);
    hNbHits->SetLineWidth(2);
    
    TH1F* hTotalEdep = new TH1F("hTotalEdep", "Energie totale deposee par evenement;E_{dep}^{tot} (keV);Counts", 100, 0, 100);
    hTotalEdep->SetLineColor(kGreen+2);
    hTotalEdep->SetFillColor(kGreen+2);
    hTotalEdep->SetFillStyle(3004);
    hTotalEdep->SetLineWidth(2);
    
    TH1F* hMaxEdep = new TH1F("hMaxEdep", "Energie max deposee par evenement;E_{dep}^{max} (keV);Counts", 100, 0, 50);
    hMaxEdep->SetLineColor(kMagenta);
    hMaxEdep->SetLineWidth(2);
    
    int nEventsWithHits = 0;
    int nEventsTotal = 0;
    
    if (treeStats) {
        cout << "\n=== Lecture SphereStats ===" << endl;
        cout << "  Entrees: " << treeStats->GetEntries() << endl;
        
        // Variables
        Int_t event, NbHits;
        Double_t TotalEdep, MeanEdep, MaxEdep;
        
        treeStats->SetBranchAddress("Event", &event);
        treeStats->SetBranchAddress("NbHits", &NbHits);
        treeStats->SetBranchAddress("TotalEdep", &TotalEdep);
        treeStats->SetBranchAddress("MeanEdep", &MeanEdep);
        treeStats->SetBranchAddress("MaxEdep", &MaxEdep);
        
        Long64_t nEntries = treeStats->GetEntries();
        for (Long64_t i = 0; i < nEntries; i++) {
            treeStats->GetEntry(i);
            
            hNbHits->Fill(NbHits);
            if (NbHits > 0) {
                hTotalEdep->Fill(TotalEdep);
                hMaxEdep->Fill(MaxEdep);
                nEventsWithHits++;
            }
            nEventsTotal++;
        }
        
        cout << "  Evenements totaux: " << nEventsTotal << endl;
        cout << "  Evenements avec hits: " << nEventsWithHits << endl;
        if (nEventsTotal > 0) {
            cout << "  Efficacite: " << 100.0 * nEventsWithHits / nEventsTotal << " %" << endl;
        }
    } else {
        cout << "  TTree SphereStats non trouve!" << endl;
    }
    
    // ========================================================================
    // Canvas 1: Energie déposée par hit
    // ========================================================================
    
    TCanvas* c1 = new TCanvas("c1", "Energie deposee par hit", 800, 600);
    c1->SetLogy();
    c1->SetGrid();
    
    if (hEdep->GetEntries() > 0) {
        hEdep->SetMinimum(0.5);
        hEdep->Draw("HIST");
        
        TLatex* tex = new TLatex();
        tex->SetNDC();
        tex->SetTextSize(0.04);
        tex->DrawLatex(0.55, 0.85, Form("N_{hits} = %.0f", hEdep->GetEntries()));
        tex->DrawLatex(0.55, 0.78, Form("<E_{dep}> = %.2f keV", hEdep->GetMean()));
        tex->DrawLatex(0.55, 0.71, Form("RMS = %.2f keV", hEdep->GetRMS()));
    } else {
        TLatex* tex = new TLatex(0.5, 0.5, "Aucun hit dans la sphere");
        tex->SetNDC();
        tex->SetTextAlign(22);
        tex->SetTextSize(0.05);
        tex->Draw();
    }
    
    c1->SaveAs("sphere_edep_per_hit.png");
    cout << "\nSauvegarde: sphere_edep_per_hit.png" << endl;
    
    // ========================================================================
    // Canvas 2: Statistiques par événement
    // ========================================================================
    
    TCanvas* c2 = new TCanvas("c2", "Statistiques par evenement", 1200, 500);
    c2->Divide(3, 1);
    
    // Nombre de hits
    c2->cd(1);
    gPad->SetLogy();
    gPad->SetGrid();
    if (hNbHits->GetEntries() > 0) {
        hNbHits->SetMinimum(0.5);
        hNbHits->Draw("HIST");
    }
    
    // Energie totale
    c2->cd(2);
    gPad->SetLogy();
    gPad->SetGrid();
    if (hTotalEdep->GetEntries() > 0) {
        hTotalEdep->SetMinimum(0.5);
        hTotalEdep->Draw("HIST");
    } else {
        TLatex* tex = new TLatex(0.5, 0.5, "Pas de donnees");
        tex->SetNDC();
        tex->SetTextAlign(22);
        tex->Draw();
    }
    
    // Energie max
    c2->cd(3);
    gPad->SetLogy();
    gPad->SetGrid();
    if (hMaxEdep->GetEntries() > 0) {
        hMaxEdep->SetMinimum(0.5);
        hMaxEdep->Draw("HIST");
    } else {
        TLatex* tex = new TLatex(0.5, 0.5, "Pas de donnees");
        tex->SetNDC();
        tex->SetTextAlign(22);
        tex->Draw();
    }
    
    c2->SaveAs("sphere_stats_per_event.png");
    cout << "Sauvegarde: sphere_stats_per_event.png" << endl;
    
    // ========================================================================
    // Canvas 3: Position des hits
    // ========================================================================
    
    TCanvas* c3 = new TCanvas("c3", "Position des hits", 1400, 500);
    c3->Divide(3, 1);
    
    c3->cd(1);
    gPad->SetGrid();
    if (hPosX->GetEntries() > 0) {
        hPosX->Draw("HIST");
    } else {
        TLatex* tex = new TLatex(0.5, 0.5, "Pas de hits");
        tex->SetNDC();
        tex->SetTextAlign(22);
        tex->Draw();
    }
    
    c3->cd(2);
    gPad->SetGrid();
    if (hPosY->GetEntries() > 0) {
        hPosY->Draw("HIST");
    } else {
        TLatex* tex = new TLatex(0.5, 0.5, "Pas de hits");
        tex->SetNDC();
        tex->SetTextAlign(22);
        tex->Draw();
    }
    
    c3->cd(3);
    gPad->SetGrid();
    if (hPosZ->GetEntries() > 0) {
        hPosZ->Draw("HIST");
    } else {
        TLatex* tex = new TLatex(0.5, 0.5, "Pas de hits");
        tex->SetNDC();
        tex->SetTextAlign(22);
        tex->Draw();
    }
    
    c3->SaveAs("sphere_hit_positions.png");
    cout << "Sauvegarde: sphere_hit_positions.png" << endl;
    
    // ========================================================================
    // Canvas 4: Position XY et type de particule
    // ========================================================================
    
    TCanvas* c4 = new TCanvas("c4", "Position XY et particules", 1000, 500);
    c4->Divide(2, 1);
    
    c4->cd(1);
    gPad->SetGrid();
    if (hPosXY->GetEntries() > 0) {
        hPosXY->Draw("COLZ");
        
        // Dessiner le contour de la sphère (r=3mm)
        TEllipse* circle = new TEllipse(0, 0, 3, 3);
        circle->SetFillStyle(0);
        circle->SetLineColor(kRed);
        circle->SetLineWidth(2);
        circle->Draw("same");
    } else {
        TLatex* tex = new TLatex(0.5, 0.5, "Pas de hits");
        tex->SetNDC();
        tex->SetTextAlign(22);
        tex->Draw();
    }
    
    c4->cd(2);
    gPad->SetGrid();
    if (hPDG->GetEntries() > 0) {
        hPDG->Draw("HIST");
        
        // Ajouter des labels pour les particules communes
        TLatex* tex = new TLatex();
        tex->SetTextSize(0.03);
        if (hPDG->GetBinContent(hPDG->FindBin(22)) > 0)
            tex->DrawLatex(22, hPDG->GetBinContent(hPDG->FindBin(22))*1.1, "gamma");
        if (hPDG->GetBinContent(hPDG->FindBin(11)) > 0)
            tex->DrawLatex(11, hPDG->GetBinContent(hPDG->FindBin(11))*1.1, "e-");
        if (hPDG->GetBinContent(hPDG->FindBin(-11)) > 0)
            tex->DrawLatex(-11, hPDG->GetBinContent(hPDG->FindBin(-11))*1.1, "e+");
    } else {
        TLatex* tex = new TLatex(0.5, 0.5, "Pas de hits");
        tex->SetNDC();
        tex->SetTextAlign(22);
        tex->Draw();
    }
    
    c4->SaveAs("sphere_xy_and_particles.png");
    cout << "Sauvegarde: sphere_xy_and_particles.png" << endl;
    
    // ========================================================================
    // Canvas 5: Résumé
    // ========================================================================
    
    TCanvas* c5 = new TCanvas("c5", "Resume WaterSphere", 1200, 900);
    c5->Divide(2, 2);
    
    // Edep par hit
    c5->cd(1);
    gPad->SetLogy();
    gPad->SetGrid();
    if (hEdep->GetEntries() > 0) {
        hEdep->Draw("HIST");
        TLatex* tex = new TLatex();
        tex->SetNDC();
        tex->SetTextSize(0.035);
        tex->DrawLatex(0.55, 0.85, Form("N = %.0f", hEdep->GetEntries()));
        tex->DrawLatex(0.55, 0.78, Form("<E> = %.2f keV", hEdep->GetMean()));
    } else {
        TLatex* tex = new TLatex(0.5, 0.5, "Aucun hit");
        tex->SetNDC();
        tex->SetTextAlign(22);
        tex->Draw();
    }
    
    // Nb hits par event
    c5->cd(2);
    gPad->SetLogy();
    gPad->SetGrid();
    if (hNbHits->GetEntries() > 0) {
        hNbHits->Draw("HIST");
        TLatex* tex = new TLatex();
        tex->SetNDC();
        tex->SetTextSize(0.035);
        tex->DrawLatex(0.55, 0.85, Form("Events = %.0f", hNbHits->GetEntries()));
        tex->DrawLatex(0.55, 0.78, Form("Avec hits = %d", nEventsWithHits));
    }
    
    // Position XY
    c5->cd(3);
    gPad->SetGrid();
    if (hPosXY->GetEntries() > 0) {
        hPosXY->Draw("COLZ");
        TEllipse* circle = new TEllipse(0, 0, 3, 3);
        circle->SetFillStyle(0);
        circle->SetLineColor(kRed);
        circle->SetLineWidth(2);
        circle->Draw("same");
    } else {
        TLatex* tex = new TLatex(0.5, 0.5, "Pas de hits");
        tex->SetNDC();
        tex->SetTextAlign(22);
        tex->Draw();
    }
    
    // Position Z
    c5->cd(4);
    gPad->SetGrid();
    if (hPosZ->GetEntries() > 0) {
        hPosZ->Draw("HIST");
        // Lignes pour les limites de la sphère (centre z=185, r=3mm)
        TLine* line1 = new TLine(182, 0, 182, hPosZ->GetMaximum());
        TLine* line2 = new TLine(188, 0, 188, hPosZ->GetMaximum());
        line1->SetLineColor(kRed);
        line1->SetLineStyle(2);
        line2->SetLineColor(kRed);
        line2->SetLineStyle(2);
        line1->Draw();
        line2->Draw();
    } else {
        TLatex* tex = new TLatex(0.5, 0.5, "Pas de hits");
        tex->SetNDC();
        tex->SetTextAlign(22);
        tex->Draw();
    }
    
    c5->SaveAs("sphere_summary.png");
    cout << "Sauvegarde: sphere_summary.png" << endl;
    
    // ========================================================================
    // Sauvegarde des histogrammes
    // ========================================================================
    
    TFile* outFile = new TFile("sphere_analysis_histograms.root", "RECREATE");
    hEdep->Write();
    hNbHits->Write();
    hTotalEdep->Write();
    hMaxEdep->Write();
    hPosX->Write();
    hPosY->Write();
    hPosZ->Write();
    hPosXY->Write();
    hPDG->Write();
    outFile->Close();
    cout << "Sauvegarde: sphere_analysis_histograms.root" << endl;
    
    // ========================================================================
    // Résumé
    // ========================================================================
    
    cout << "\n========================================" << endl;
    cout << "RESUME - ANALYSE WATERSPHERE" << endl;
    cout << "========================================" << endl;
    cout << "\nStatistiques globales:" << endl;
    cout << "  Evenements totaux      : " << nEventsTotal << endl;
    cout << "  Evenements avec hits   : " << nEventsWithHits << endl;
    if (nEventsTotal > 0) {
        cout << "  Efficacite             : " << Form("%.4f %%", 100.0 * nEventsWithHits / nEventsTotal) << endl;
    }
    cout << "  Hits totaux            : " << nHitsTotal << endl;
    
    if (hEdep->GetEntries() > 0) {
        cout << "\nEnergie deposee par hit:" << endl;
        cout << "  <E_dep>                : " << Form("%.2f keV", hEdep->GetMean()) << endl;
        cout << "  RMS                    : " << Form("%.2f keV", hEdep->GetRMS()) << endl;
        cout << "  E_dep min              : " << Form("%.2f keV", hEdep->GetXaxis()->GetBinLowEdge(hEdep->FindFirstBinAbove(0))) << endl;
        cout << "  E_dep max              : " << Form("%.2f keV", hEdep->GetXaxis()->GetBinUpEdge(hEdep->FindLastBinAbove(0))) << endl;
    }
    
    cout << "\n========================================" << endl;
    cout << "Fichiers generes:" << endl;
    cout << "  - sphere_edep_per_hit.png" << endl;
    cout << "  - sphere_stats_per_event.png" << endl;
    cout << "  - sphere_hit_positions.png" << endl;
    cout << "  - sphere_xy_and_particles.png" << endl;
    cout << "  - sphere_summary.png" << endl;
    cout << "  - sphere_analysis_histograms.root" << endl;
    cout << "========================================\n" << endl;
}
