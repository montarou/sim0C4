// plot_xy_scoreplanes.C
// Script ROOT pour créer des histogrammes 2D des coordonnées X,Y
// dans les deux premiers plans de score (ScorePlane et ScorePlane2)
//
// Usage: root -l 'plot_xy_scoreplanes.C("output.root")'
// ou dans ROOT: .x plot_xy_scoreplanes.C("output.root")

#include <TFile.h>
#include <TTree.h>
#include <TH2D.h>
#include <TCanvas.h>
#include <TStyle.h>
#include <TLatex.h>
#include <TLegend.h>
#include <TROOT.h>
#include <iostream>

void plot_xy_scoreplanes(const char* filename = "output.root")
{
    // Configuration du style
    gStyle->SetOptStat(1111);
    gStyle->SetPalette(kRainBow);
    gStyle->SetNumberContours(50);
    
    // Ouvrir le fichier ROOT
    TFile* file = TFile::Open(filename);
    if (!file || file->IsZombie()) {
        std::cerr << "Erreur: Impossible d'ouvrir le fichier " << filename << std::endl;
        return;
    }
    
    std::cout << "Fichier ouvert: " << filename << std::endl;
    
    // Lister le contenu du fichier
    std::cout << "\n=== Contenu du fichier ===" << std::endl;
    file->ls();
    
    // =====================================================
    // ScorePlane 1 (plane_passages) - z = 18 mm
    // Colonnes: x_mm(0), y_mm(1), z_mm(2), ekin_keV(3), pdg(4), name(5), trackID(6), parentID(7), creator_process(8)
    // =====================================================
    TTree* tree1 = (TTree*)file->Get("plane_passages");
    
    TH2D* h2_plane1 = nullptr;
    int entries1 = 0;
    
    if (tree1) {
        entries1 = tree1->GetEntries();
        std::cout << "\n[ScorePlane 1] plane_passages: " << entries1 << " entrées" << std::endl;
        
        // Créer l'histogramme 2D pour ScorePlane 1
        h2_plane1 = new TH2D("h2_ScorePlane1", 
                              "ScorePlane 1 (z = 18 mm) - Distribution X vs Y;X (mm);Y (mm)",
                              100, -15., 15.,   // X bins et range
                              100, -15., 15.);  // Y bins et range
        
        // Remplir l'histogramme
        Double_t x_mm, y_mm;
        tree1->SetBranchAddress("x_mm", &x_mm);
        tree1->SetBranchAddress("y_mm", &y_mm);
        
        for (Long64_t i = 0; i < tree1->GetEntries(); i++) {
            tree1->GetEntry(i);
            h2_plane1->Fill(x_mm, y_mm);
        }
        
        std::cout << "  -> Histogramme rempli avec " << h2_plane1->GetEntries() << " entrées" << std::endl;
    } else {
        std::cerr << "Attention: TTree 'plane_passages' non trouvé!" << std::endl;
    }
    
    // =====================================================
    // ScorePlane 2 (ScorePlane2_passages) - z = 27.5 mm
    // Colonnes: pdg(0), name(1), is_secondary(2), x_mm(3), y_mm(4), ekin_keV(5), trackID(6), parentID(7), creator_process(8)
    // =====================================================
    TTree* tree2 = (TTree*)file->Get("ScorePlane2_passages");
    
    TH2D* h2_plane2 = nullptr;
    int entries2 = 0;
    
    if (tree2) {
        entries2 = tree2->GetEntries();
        std::cout << "\n[ScorePlane 2] ScorePlane2_passages: " << entries2 << " entrées" << std::endl;
        
        // Créer l'histogramme 2D pour ScorePlane 2
        h2_plane2 = new TH2D("h2_ScorePlane2", 
                              "ScorePlane 2 (z = 27.5 mm) - Distribution X vs Y;X (mm);Y (mm)",
                              100, -15., 15.,   // X bins et range
                              100, -15., 15.);  // Y bins et range
        
        // Remplir l'histogramme
        Double_t x_mm, y_mm;
        tree2->SetBranchAddress("x_mm", &x_mm);
        tree2->SetBranchAddress("y_mm", &y_mm);
        
        for (Long64_t i = 0; i < tree2->GetEntries(); i++) {
            tree2->GetEntry(i);
            h2_plane2->Fill(x_mm, y_mm);
        }
        
        std::cout << "  -> Histogramme rempli avec " << h2_plane2->GetEntries() << " entrées" << std::endl;
    } else {
        std::cerr << "Attention: TTree 'ScorePlane2_passages' non trouvé!" << std::endl;
    }
    
    // =====================================================
    // Création du canvas et affichage
    // =====================================================
    TCanvas* c1 = new TCanvas("c1", "Distributions X-Y des Score Planes", 1400, 600);
    c1->Divide(2, 1);
    
    // ScorePlane 1
    c1->cd(1);
    gPad->SetRightMargin(0.15);
    if (h2_plane1) {
        h2_plane1->Draw("COLZ");
        
        // Ajouter des informations
        TLatex latex;
        latex.SetNDC();
        latex.SetTextSize(0.03);
        latex.DrawLatex(0.15, 0.85, Form("Entries: %d", entries1));
    }
    
    // ScorePlane 2
    c1->cd(2);
    gPad->SetRightMargin(0.15);
    if (h2_plane2) {
        h2_plane2->Draw("COLZ");
        
        // Ajouter des informations
        TLatex latex;
        latex.SetNDC();
        latex.SetTextSize(0.03);
        latex.DrawLatex(0.15, 0.85, Form("Entries: %d", entries2));
    }
    
    c1->Update();
    
    // Sauvegarder en PNG et PDF
    c1->SaveAs("xy_scoreplanes.png");
    c1->SaveAs("xy_scoreplanes.pdf");
    std::cout << "\n=== Fichiers sauvegardés ===" << std::endl;
    std::cout << "  - xy_scoreplanes.png" << std::endl;
    std::cout << "  - xy_scoreplanes.pdf" << std::endl;
    
    // =====================================================
    // Canvas supplémentaire avec projections 1D
    // =====================================================
    TCanvas* c2 = new TCanvas("c2", "Projections X et Y", 1400, 600);
    c2->Divide(2, 2);
    
    if (h2_plane1) {
        // Projection X - ScorePlane 1
        c2->cd(1);
        TH1D* h1_plane1_x = h2_plane1->ProjectionX("h1_plane1_x");
        h1_plane1_x->SetTitle("ScorePlane 1 - Projection X;X (mm);Counts");
        h1_plane1_x->SetLineColor(kBlue);
        h1_plane1_x->SetLineWidth(2);
        h1_plane1_x->Draw();
        
        // Projection Y - ScorePlane 1
        c2->cd(2);
        TH1D* h1_plane1_y = h2_plane1->ProjectionY("h1_plane1_y");
        h1_plane1_y->SetTitle("ScorePlane 1 - Projection Y;Y (mm);Counts");
        h1_plane1_y->SetLineColor(kBlue);
        h1_plane1_y->SetLineWidth(2);
        h1_plane1_y->Draw();
    }
    
    if (h2_plane2) {
        // Projection X - ScorePlane 2
        c2->cd(3);
        TH1D* h1_plane2_x = h2_plane2->ProjectionX("h1_plane2_x");
        h1_plane2_x->SetTitle("ScorePlane 2 - Projection X;X (mm);Counts");
        h1_plane2_x->SetLineColor(kRed);
        h1_plane2_x->SetLineWidth(2);
        h1_plane2_x->Draw();
        
        // Projection Y - ScorePlane 2
        c2->cd(4);
        TH1D* h1_plane2_y = h2_plane2->ProjectionY("h1_plane2_y");
        h1_plane2_y->SetTitle("ScorePlane 2 - Projection Y;Y (mm);Counts");
        h1_plane2_y->SetLineColor(kRed);
        h1_plane2_y->SetLineWidth(2);
        h1_plane2_y->Draw();
    }
    
    c2->Update();
    c2->SaveAs("xy_projections.png");
    c2->SaveAs("xy_projections.pdf");
    std::cout << "  - xy_projections.png" << std::endl;
    std::cout << "  - xy_projections.pdf" << std::endl;
    
    // =====================================================
    // Statistiques
    // =====================================================
    std::cout << "\n=== Statistiques ===" << std::endl;
    if (h2_plane1) {
        std::cout << "ScorePlane 1:" << std::endl;
        std::cout << "  Mean X = " << h2_plane1->GetMean(1) << " mm" << std::endl;
        std::cout << "  Mean Y = " << h2_plane1->GetMean(2) << " mm" << std::endl;
        std::cout << "  RMS X  = " << h2_plane1->GetRMS(1) << " mm" << std::endl;
        std::cout << "  RMS Y  = " << h2_plane1->GetRMS(2) << " mm" << std::endl;
    }
    if (h2_plane2) {
        std::cout << "ScorePlane 2:" << std::endl;
        std::cout << "  Mean X = " << h2_plane2->GetMean(1) << " mm" << std::endl;
        std::cout << "  Mean Y = " << h2_plane2->GetMean(2) << " mm" << std::endl;
        std::cout << "  RMS X  = " << h2_plane2->GetRMS(1) << " mm" << std::endl;
        std::cout << "  RMS Y  = " << h2_plane2->GetRMS(2) << " mm" << std::endl;
    }
    
    std::cout << "\n=== Terminé ===" << std::endl;
}
