// plot_scoring_planes.C
// Script ROOT pour tracer les histogrammes 2D des coordonnées d'impact
// dans les plans de scoring en mode LEGO avec échelle logarithmique en Z
//
// Usage: root -l plot_scoring_planes.C
//    ou: root -l 'plot_scoring_planes.C("output.root")'

#include <TFile.h>
#include <TTree.h>
#include <TH2D.h>
#include <TCanvas.h>
#include <TStyle.h>
#include <TLegend.h>
#include <TLatex.h>
#include <TROOT.h>
#include <TColor.h>
#include <TEllipse.h>
#include <TLine.h>

void plot_scoring_planes(const char* filename = "output.root")
{
    // Configuration du style
    gStyle->SetOptStat(0);
    gStyle->SetPalette(kRainBow);
    gStyle->SetNumberContours(50);
    
    // Ouvrir le fichier ROOT
    TFile* file = TFile::Open(filename);
    if (!file || file->IsZombie()) {
        std::cerr << "Erreur: impossible d'ouvrir " << filename << std::endl;
        return;
    }
    
    std::cout << "Fichier ouvert: " << filename << std::endl;
    
    // Définition des plans de scoring
    const int nPlanes = 6;
    const char* planeNames[nPlanes] = {
        "plane_passages",
        "ScorePlane2_passages",
        "ScorePlane3_passages",
        "ScorePlane4_passages",
        "ScorePlane5_passages",
        "ScorePlane6_passages"
    };
    const char* planeTitles[nPlanes] = {
        "ScorePlane 1 (z=18 mm)",
        "ScorePlane 2 (z=28 mm)",
        "ScorePlane 3 (z=38 mm)",
        "ScorePlane 4 (z=68 mm)",
        "ScorePlane 5 (z=118 mm)",
        "ScorePlane 6 (z=168 mm)"
    };
    const double zPositions[nPlanes] = {18, 28, 38, 68, 118, 168};
    
    // Paramètres des histogrammes
    const int nBins = 50;
    const double xMin = -25.0, xMax = 25.0;  // mm
    const double yMin = -25.0, yMax = 25.0;  // mm
    
    // ========================================================================
    // CANVAS 1: Toutes les particules (LEGO)
    // ========================================================================
    TCanvas* c1 = new TCanvas("c1", "Toutes les particules - Plans de scoring", 1800, 1200);
    c1->Divide(3, 2);
    
    for (int i = 0; i < nPlanes; i++) {
        TTree* tree = (TTree*)file->Get(planeNames[i]);
        if (!tree) {
            std::cerr << "Arbre non trouvé: " << planeNames[i] << std::endl;
            continue;
        }
        
        c1->cd(i + 1);
        gPad->SetTheta(30);
        gPad->SetPhi(45);
        gPad->SetLogz(1);
        
        TString histName = TString::Format("h_all_%d", i);
        TString histTitle = TString::Format("%s - Toutes particules;X (mm);Y (mm);Counts", planeTitles[i]);
        TH2D* h = new TH2D(histName, histTitle, nBins, xMin, xMax, nBins, yMin, yMax);
        
        tree->Draw(TString::Format("y_mm:x_mm>>%s", histName.Data()), "", "goff");
        
        h->SetMinimum(0.1);
        h->Draw("LEGO2Z");
        
        // Ajouter statistiques
        TLatex* latex = new TLatex();
        latex->SetNDC();
        latex->SetTextSize(0.04);
        latex->DrawLatex(0.15, 0.92, TString::Format("N = %d", (int)tree->GetEntries()));
    }
    
    c1->SaveAs("scoring_planes_all.png");
    std::cout << "Sauvegardé: scoring_planes_all.png" << std::endl;
    
    // ========================================================================
    // CANVAS 2: Particules primaires seulement (LEGO)
    // ========================================================================
    TCanvas* c2 = new TCanvas("c2", "Particules primaires - Plans de scoring", 1800, 1200);
    c2->Divide(3, 2);
    
    for (int i = 0; i < nPlanes; i++) {
        TTree* tree = (TTree*)file->Get(planeNames[i]);
        if (!tree) continue;
        
        c2->cd(i + 1);
        gPad->SetTheta(30);
        gPad->SetPhi(45);
        gPad->SetLogz(1);
        
        TString histName = TString::Format("h_prim_%d", i);
        TString histTitle = TString::Format("%s - Primaires;X (mm);Y (mm);Counts", planeTitles[i]);
        TH2D* h = new TH2D(histName, histTitle, nBins, xMin, xMax, nBins, yMin, yMax);
        
        // Sélection: parentID == 0 pour les primaires
        Long64_t nPrim = tree->Draw(TString::Format("y_mm:x_mm>>%s", histName.Data()), "parentID==0", "goff");
        
        h->SetMinimum(0.1);
        h->Draw("LEGO2Z");
        
        TLatex* latex = new TLatex();
        latex->SetNDC();
        latex->SetTextSize(0.04);
        latex->DrawLatex(0.15, 0.92, TString::Format("N_{prim} = %lld", nPrim));
    }
    
    c2->SaveAs("scoring_planes_primary.png");
    std::cout << "Sauvegardé: scoring_planes_primary.png" << std::endl;
    
    // ========================================================================
    // CANVAS 3: Particules secondaires seulement (LEGO)
    // ========================================================================
    TCanvas* c3 = new TCanvas("c3", "Particules secondaires - Plans de scoring", 1800, 1200);
    c3->Divide(3, 2);
    
    for (int i = 0; i < nPlanes; i++) {
        TTree* tree = (TTree*)file->Get(planeNames[i]);
        if (!tree) continue;
        
        c3->cd(i + 1);
        gPad->SetTheta(30);
        gPad->SetPhi(45);
        gPad->SetLogz(1);
        
        TString histName = TString::Format("h_sec_%d", i);
        TString histTitle = TString::Format("%s - Secondaires;X (mm);Y (mm);Counts", planeTitles[i]);
        TH2D* h = new TH2D(histName, histTitle, nBins, xMin, xMax, nBins, yMin, yMax);
        
        // Sélection: parentID != 0 pour les secondaires
        Long64_t nSec = tree->Draw(TString::Format("y_mm:x_mm>>%s", histName.Data()), "parentID!=0", "goff");
        
        if (nSec > 0) {
            h->SetMinimum(0.1);
            h->Draw("LEGO2Z");
        } else {
            h->Draw("LEGO2Z");
            TLatex* latexNo = new TLatex();
            latexNo->SetNDC();
            latexNo->SetTextSize(0.06);
            latexNo->SetTextColor(kRed);
            latexNo->DrawLatex(0.3, 0.5, "Aucune secondaire");
        }
        
        TLatex* latex = new TLatex();
        latex->SetNDC();
        latex->SetTextSize(0.04);
        latex->DrawLatex(0.15, 0.92, TString::Format("N_{sec} = %lld", nSec));
    }
    
    c3->SaveAs("scoring_planes_secondary.png");
    std::cout << "Sauvegardé: scoring_planes_secondary.png" << std::endl;
    
    // ========================================================================
    // CANVAS 4: Vue de dessus (COLZ) - Toutes particules
    // ========================================================================
    TCanvas* c4 = new TCanvas("c4", "Vue de dessus - Toutes particules", 1800, 1200);
    c4->Divide(3, 2);
    
    for (int i = 0; i < nPlanes; i++) {
        TTree* tree = (TTree*)file->Get(planeNames[i]);
        if (!tree) continue;
        
        c4->cd(i + 1);
        gPad->SetLogz(1);
        gPad->SetRightMargin(0.15);
        
        TString histName = TString::Format("h_colz_%d", i);
        TString histTitle = TString::Format("%s - Toutes;X (mm);Y (mm)", planeTitles[i]);
        TH2D* h = new TH2D(histName, histTitle, nBins, xMin, xMax, nBins, yMin, yMax);
        
        tree->Draw(TString::Format("y_mm:x_mm>>%s", histName.Data()), "", "goff");
        
        h->SetMinimum(0.1);
        h->Draw("COLZ");
        
        // Dessiner un cercle représentant la sphère (rayon 3mm)
        TEllipse* circle = new TEllipse(0, 0, 3, 3);
        circle->SetLineColor(kRed);
        circle->SetLineWidth(2);
        circle->SetFillStyle(0);
        circle->Draw("same");
        
        TLatex* latex = new TLatex();
        latex->SetNDC();
        latex->SetTextSize(0.04);
        latex->DrawLatex(0.15, 0.92, TString::Format("N = %d", (int)tree->GetEntries()));
    }
    
    c4->SaveAs("scoring_planes_colz.png");
    std::cout << "Sauvegardé: scoring_planes_colz.png" << std::endl;
    
    // ========================================================================
    // CANVAS 5: Vue de dessus (COLZ) - Primaires uniquement
    // ========================================================================
    TCanvas* c5 = new TCanvas("c5", "Vue de dessus - Primaires", 1800, 1200);
    c5->Divide(3, 2);
    
    for (int i = 0; i < nPlanes; i++) {
        TTree* tree = (TTree*)file->Get(planeNames[i]);
        if (!tree) continue;
        
        c5->cd(i + 1);
        gPad->SetLogz(1);
        gPad->SetRightMargin(0.15);
        
        TString histName = TString::Format("h_colz_prim_%d", i);
        TString histTitle = TString::Format("%s - Primaires;X (mm);Y (mm)", planeTitles[i]);
        TH2D* h = new TH2D(histName, histTitle, nBins, xMin, xMax, nBins, yMin, yMax);
        
        Long64_t nPrim = tree->Draw(TString::Format("y_mm:x_mm>>%s", histName.Data()), "parentID==0", "goff");
        
        h->SetMinimum(0.1);
        h->Draw("COLZ");
        
        // Dessiner un cercle représentant la sphère (rayon 3mm)
        TEllipse* circle = new TEllipse(0, 0, 3, 3);
        circle->SetLineColor(kRed);
        circle->SetLineWidth(2);
        circle->SetFillStyle(0);
        circle->Draw("same");
        
        TLatex* latex = new TLatex();
        latex->SetNDC();
        latex->SetTextSize(0.04);
        latex->DrawLatex(0.15, 0.92, TString::Format("N_{prim} = %lld", nPrim));
    }
    
    c5->SaveAs("scoring_planes_colz_primaries.png");
    std::cout << "Sauvegardé: scoring_planes_colz_primaries.png" << std::endl;
    
    // ========================================================================
    // CANVAS 6: Vue de dessus (COLZ) - Secondaires uniquement
    // ========================================================================
    TCanvas* c6 = new TCanvas("c6", "Vue de dessus - Secondaires", 1800, 1200);
    c6->Divide(3, 2);
    
    for (int i = 0; i < nPlanes; i++) {
        TTree* tree = (TTree*)file->Get(planeNames[i]);
        if (!tree) continue;
        
        c6->cd(i + 1);
        gPad->SetLogz(1);
        gPad->SetRightMargin(0.15);
        
        TString histName = TString::Format("h_colz_sec_%d", i);
        TString histTitle = TString::Format("%s - Secondaires;X (mm);Y (mm)", planeTitles[i]);
        TH2D* h = new TH2D(histName, histTitle, nBins, xMin, xMax, nBins, yMin, yMax);
        
        Long64_t nSec = tree->Draw(TString::Format("y_mm:x_mm>>%s", histName.Data()), "parentID!=0", "goff");
        
        if (nSec > 0) {
            h->SetMinimum(0.1);
        }
        h->Draw("COLZ");
        
        // Dessiner un cercle représentant la sphère (rayon 3mm)
        TEllipse* circle = new TEllipse(0, 0, 3, 3);
        circle->SetLineColor(kRed);
        circle->SetLineWidth(2);
        circle->SetFillStyle(0);
        circle->Draw("same");
        
        TLatex* latex = new TLatex();
        latex->SetNDC();
        latex->SetTextSize(0.04);
        if (nSec > 0) {
            latex->DrawLatex(0.15, 0.92, TString::Format("N_{sec} = %lld", nSec));
        } else {
            latex->SetTextColor(kRed);
            latex->DrawLatex(0.15, 0.92, "N_{sec} = 0");
        }
    }
    
    c6->SaveAs("scoring_planes_colz_secondaries.png");
    std::cout << "Sauvegardé: scoring_planes_colz_secondaries.png" << std::endl;
    
    // ========================================================================
    // CANVAS 7: Distribution radiale pour chaque plan
    // ========================================================================
    TCanvas* c7 = new TCanvas("c7", "Distribution radiale", 1800, 1200);
    c7->Divide(3, 2);
    
    for (int i = 0; i < nPlanes; i++) {
        TTree* tree = (TTree*)file->Get(planeNames[i]);
        if (!tree) continue;
        
        c7->cd(i + 1);
        gPad->SetLogy(1);
        gPad->SetGridx(1);
        gPad->SetGridy(1);
        
        TString histName = TString::Format("h_r_%d", i);
        TString histTitle = TString::Format("%s;r = #sqrt{x^{2}+y^{2}} (mm);Counts", planeTitles[i]);
        TH1D* h = new TH1D(histName, histTitle, 50, 0, 30);
        
        tree->Draw(TString::Format("sqrt(x_mm*x_mm+y_mm*y_mm)>>%s", histName.Data()), "", "goff");
        
        h->SetLineColor(kBlue);
        h->SetLineWidth(2);
        h->SetFillColor(kBlue-9);
        h->Draw("HIST");
        
        // Ligne verticale à r=3mm (rayon sphère)
        TLine* line = new TLine(3, h->GetMinimum(), 3, h->GetMaximum());
        line->SetLineColor(kRed);
        line->SetLineWidth(2);
        line->SetLineStyle(2);
        line->Draw("same");
        
        // Compter particules avec r < 3mm
        int nInSphere = 0;
        for (int bin = 1; bin <= h->FindBin(3.0); bin++) {
            nInSphere += h->GetBinContent(bin);
        }
        
        TLatex* latex = new TLatex();
        latex->SetNDC();
        latex->SetTextSize(0.035);
        latex->DrawLatex(0.55, 0.85, TString::Format("Total: %d", (int)h->GetEntries()));
        latex->SetTextColor(kRed);
        latex->DrawLatex(0.55, 0.80, TString::Format("r < 3mm: %d", nInSphere));
    }
    
    c7->SaveAs("scoring_planes_radial.png");
    std::cout << "Sauvegardé: scoring_planes_radial.png" << std::endl;
    
    // ========================================================================
    // RÉSUMÉ
    // ========================================================================
    std::cout << "\n========================================" << std::endl;
    std::cout << "RÉSUMÉ DES FICHIERS GÉNÉRÉS:" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "1. scoring_planes_all.png             - Toutes particules (LEGO)" << std::endl;
    std::cout << "2. scoring_planes_primary.png         - Primaires seulement (LEGO)" << std::endl;
    std::cout << "3. scoring_planes_secondary.png       - Secondaires seulement (LEGO)" << std::endl;
    std::cout << "4. scoring_planes_colz.png            - Vue de dessus toutes (COLZ)" << std::endl;
    std::cout << "5. scoring_planes_colz_primaries.png  - Vue de dessus primaires (COLZ)" << std::endl;
    std::cout << "6. scoring_planes_colz_secondaries.png- Vue de dessus secondaires (COLZ)" << std::endl;
    std::cout << "7. scoring_planes_radial.png          - Distribution radiale" << std::endl;
    std::cout << "========================================" << std::endl;
    
    // Statistiques finales
    std::cout << "\nSTATISTIQUES PAR PLAN:" << std::endl;
    std::cout << "----------------------------------------" << std::endl;
    for (int i = 0; i < nPlanes; i++) {
        TTree* tree = (TTree*)file->Get(planeNames[i]);
        if (!tree) continue;
        
        Long64_t nTotal = tree->GetEntries();
        Long64_t nPrim = tree->GetEntries("parentID==0");
        Long64_t nSec = tree->GetEntries("parentID!=0");
        
        std::cout << planeTitles[i] << ":" << std::endl;
        std::cout << "  Total: " << nTotal 
                  << " | Primaires: " << nPrim 
                  << " | Secondaires: " << nSec << std::endl;
    }
    
    file->Close();
}
