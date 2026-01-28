/*******************************************************************************
 * plot_primary_gamma.C
 * 
 * Script ROOT pour analyser les caractéristiques des gammas primaires
 * à l'ÉMISSION (AVANT le collimateur)
 *
 * Variables:
 * - Énergie (keV) - depuis histogramme "energie a l'emission" (converti MeV->keV)
 * - theta (deg) - depuis histogramme "theta emission"
 * - cos(theta) - calculé depuis theta
 * - phi (deg) - distribution uniforme attendue (isotropie azimutale)
 *
 * Usage : root -l 'plot_primary_gamma.C("output.root")'
 ******************************************************************************/

void plot_primary_gamma(const char* filename = "output.root") {
    
    // Configuration du style
    gStyle->SetOptStat(0);
    gStyle->SetOptTitle(1);
    gStyle->SetHistLineWidth(2);
    
    // Ouverture du fichier
    TFile* file = TFile::Open(filename, "READ");
    if (!file || file->IsZombie()) {
        cout << "Erreur: Impossible d'ouvrir " << filename << endl;
        return;
    }
    cout << "Fichier ouvert: " << filename << endl;
    
    // ========================================================================
    // Lecture des histogrammes à l'émission
    // ========================================================================
    
    cout << "\n=== Caracteristiques a l'EMISSION (avant collimateur) ===" << endl;
    
    // Energie à l'émission (stockée en MeV, on convertit en keV)
    TH1* hEnergieMeV = (TH1*)file->Get("energie a l'emission");
    TH1F* hEnergie = nullptr;
    
    if (hEnergieMeV) {
        // Créer un nouvel histogramme en keV
        int nBins = hEnergieMeV->GetNbinsX();
        double xmin = hEnergieMeV->GetXaxis()->GetXmin() * 1000;  // MeV -> keV
        double xmax = hEnergieMeV->GetXaxis()->GetXmax() * 1000;  // MeV -> keV
        
        hEnergie = new TH1F("hEnergie", "Energie a l'emission;E (keV);Counts", nBins, xmin, xmax);
        hEnergie->SetLineColor(kBlue);
        hEnergie->SetFillColor(kBlue);
        hEnergie->SetFillStyle(3004);
        hEnergie->SetLineWidth(2);
        
        // Copier le contenu
        for (int i = 1; i <= nBins; i++) {
            hEnergie->SetBinContent(i, hEnergieMeV->GetBinContent(i));
        }
        
        cout << "  Energie: N = " << hEnergie->GetEntries() 
             << ", <E> = " << hEnergie->GetMean() << " keV" << endl;
    }
    
    // Theta à l'émission
    TH1* hTheta = (TH1*)file->Get("theta emission");
    if (hTheta) {
        hTheta->SetLineColor(kRed);
        hTheta->SetFillColor(kRed);
        hTheta->SetFillStyle(3005);
        hTheta->SetLineWidth(2);
        cout << "  Theta: N = " << hTheta->GetEntries() 
             << ", <theta> = " << hTheta->GetMean() << " deg" << endl;
    }
    
    // Créer histogramme cos(theta) depuis theta emission
    TH1F* hCosTheta = new TH1F("hCosTheta", "cos(#theta) a l'emission;cos(#theta);Counts",
                               20, 0, 1);  // cos(theta) > 0 car theta < 90°
    hCosTheta->SetLineColor(kGreen+2);
    hCosTheta->SetFillColor(kGreen+2);
    hCosTheta->SetFillStyle(3004);
    hCosTheta->SetLineWidth(2);
    
    if (hTheta) {
        int nBins = hTheta->GetNbinsX();
        for (int i = 1; i <= nBins; i++) {
            double theta_deg = hTheta->GetBinCenter(i);
            double theta_rad = theta_deg * TMath::DegToRad();
            double cosTheta = TMath::Cos(theta_rad);
            double content = hTheta->GetBinContent(i);
            
            // Remplir avec le bon poids
            if (content > 0) {
                for (int j = 0; j < (int)content; j++) {
                    hCosTheta->Fill(cosTheta);
                }
            }
        }
        cout << "  cos(theta): N = " << hCosTheta->GetEntries() 
             << ", <cos(theta)> = " << hCosTheta->GetMean() << endl;
    }
    
    // Phi primaire
    TH1* hPhiPrimaire = (TH1*)file->Get("phi primaire");
    if (hPhiPrimaire) {
        cout << "  phi primaire: " << hPhiPrimaire->GetEntries() << " entrees, <phi> = "
        << hPhiPrimaire->GetMean() << " deg" << endl;
    }

    // ========================================================================
    // Canvas 1: Énergie à l'émission
    // ========================================================================
    
    TCanvas* c1 = new TCanvas("c1", "Energie a l'emission", 800, 600);
    c1->SetLogy();
    c1->SetGrid();
    
    if (hEnergie && hEnergie->GetEntries() > 0) {
        hEnergie->SetMinimum(0.5);
        hEnergie->Draw("HIST");
    }
    
    c1->SaveAs("primary_gamma_energy.png");
    cout << "\nSauvegarde: primary_gamma_energy.png" << endl;
    
    // ========================================================================
    // Canvas 2: Theta à l'émission
    // ========================================================================
    
    TCanvas* c2 = new TCanvas("c2", "Theta a l'emission", 800, 600);
    c2->SetLogy();
    c2->SetGrid();
    
    if (hTheta && hTheta->GetEntries() > 0) {
        TH1* hThetaClone = (TH1*)hTheta->Clone("hThetaClone");
        hThetaClone->SetTitle("#theta a l'emission;#theta (deg);Counts");
        hThetaClone->SetMinimum(0.5);
        hThetaClone->Draw("HIST");
        

    }
    
    c2->SaveAs("primary_gamma_theta.png");
    cout << "Sauvegarde: primary_gamma_theta.png" << endl;
    
    // ========================================================================
    // Canvas 3: cos(theta) à l'émission
    // ========================================================================
    
    TCanvas* c3 = new TCanvas("c3", "cos(theta) a l'emission", 800, 600);
    c3->SetLogy();
    c3->SetGrid();
    
    if (hCosTheta->GetEntries() > 0) {
        hCosTheta->SetMinimum(0.5);
        hCosTheta->Draw("HIST");
    }
    
    c3->SaveAs("primary_gamma_costheta.png");
    cout << "Sauvegarde: primary_gamma_costheta.png" << endl;
    

    
    // ========================================================================
    // Canvas 4: Phi
    // ========================================================================

    TCanvas* c4 = new TCanvas("c3", "Phi des gammas primaires", 800, 600);
    c4->SetGrid();

    if (hPhiPrimaire && hPhiPrimaire->GetEntries() > 0) {
        hPhiPrimaire->SetLineColor(kGreen+2);
        hPhiPrimaire->SetLineWidth(2);
        hPhiPrimaire->Draw("HIST");


    } else {
        TLatex* tex = new TLatex(0.5, 0.5, "Pas de donnees");
        tex->SetNDC();
        tex->SetTextAlign(22);
        tex->Draw();
    }

    c4->SaveAs("primary_gamma_phi.png");
    cout << "Sauvegarde: primary_gamma_phi.png" << endl;
}
