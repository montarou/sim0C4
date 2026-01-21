#include "AnalysisManagerSetup.hh"

#include "G4AnalysisManager.hh"
#include "G4RunManager.hh"
#include "G4SystemOfUnits.hh"

#include "G4SDManager.hh"
#include "SurfaceSpectrumSD.hh"
#include "G4Run.hh"

namespace {
    // ID du ntuple "plane_passages" : accessible via GetPlanePassageNtupleId()
    int g_planePassageNtupleId = -1;
}

// >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>
// Définition manquante (ajoutée) : évite l'undefined reference au linkage
int GetPlanePassageNtupleId() { return g_planePassageNtupleId; }
// <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<

void SetupAnalysis()
{

    auto man = G4AnalysisManager::Instance();
    auto analysisManager = man;
    man->SetVerboseLevel(1);
    man->SetFirstNtupleId(0);
    man->SetFirstHistoId(0);

    // Déclaration des histogrammes
    analysisManager->CreateH1("E_in",  "Énergie des particules entrantes dans la sphere", 75, 0., 75*keV); //  0
    analysisManager->CreateH1("E_out", "Énergie des particules sortantes de la sphere", 75, 0., 75*keV);   //  1
    analysisManager->CreateH1("E_in_Be",  "Énergie des particules entrant dans Beryllium", 75, 0., 75*keV);//  2
    analysisManager->CreateH1("E_out_Be", "Énergie des particules sortant du Beryllium", 75, 0., 75*keV);  //  3
    analysisManager->CreateH1("E_dep_Be", "Énergie deposee dans le Beryllium", 100, 0., 50*keV);           //  4
    analysisManager->CreateH1("E_dep_WaterSphere", "Énergie deposee dans la WaterSphere", 100, 0., 50*keV);//  5
    analysisManager->CreateH1("NbHitsPerEvent", "Nombre de hits par événement", 10, 0., 10.);              //  6
    analysisManager->CreateH1("theta primaire", "Distribution theta primaire", 90, 0., 180.);              //  7
    analysisManager->CreateH1("phi primaire", "Distribution phi primaire", 90, -180., 180.);               //  8
    analysisManager->CreateH1("theta secondaire", "Distribution theta secondaire", 90, 0., 180.);          //  9
    analysisManager->CreateH1("phi secondaire", "Distribution phi secondaire", 90, -180., 180.);           // 10
    analysisManager->CreateH1("theta emission", "Distribution theta primaire initial", 90, 0., 180.);      // 11
    analysisManager->CreateH1("energie a l'emission", "Distribution energie initiale", 100, 0., 50*keV);   // 12

    // ==================== Ntuples existants ====================
    // Ntuple pour les hits dans la sphère
    analysisManager->CreateNtuple("SphereHits", "Dépôts d'énergie dans la sphère");
    analysisManager->CreateNtupleIColumn("Event"); // Event Number
    analysisManager->CreateNtupleDColumn("x");     // position X
    analysisManager->CreateNtupleDColumn("y");     // position Y
    analysisManager->CreateNtupleDColumn("z");     // position Z
    analysisManager->CreateNtupleDColumn("Edep");  // énergie déposée
    analysisManager->CreateNtupleIColumn("particle_pdg");
    analysisManager->CreateNtupleSColumn("particle_name");
    analysisManager->CreateNtupleSColumn("process_name");
    analysisManager->CreateNtupleIColumn("process_type");
    analysisManager->CreateNtupleIColumn("process_subtype");
    analysisManager->FinishNtuple();

    // Ntuple pour les infos de trace
    analysisManager->CreateNtuple("trackInfo", "Track user info");
    analysisManager->CreateNtupleIColumn("eventID");
    analysisManager->CreateNtupleIColumn("enteredCube");
    analysisManager->CreateNtupleIColumn("enteredSphere");
    analysisManager->CreateNtupleSColumn("creatorProcess");
    analysisManager->CreateNtupleIColumn("nbInteractedInBe");
    analysisManager->FinishNtuple();

    // Statistiques par événement
    analysisManager->CreateNtuple("SphereStats", "Statistiques par événement");
    analysisManager->CreateNtupleIColumn("Event");
    analysisManager->CreateNtupleIColumn("NbHits");
    analysisManager->CreateNtupleDColumn("TotalEdep");
    analysisManager->CreateNtupleDColumn("MeanEdep");            // énergie moyenne
    analysisManager->CreateNtupleDColumn("MaxEdep");             // max edep
    analysisManager->CreateNtupleSColumn("MostCommonParticle");  // nom le plus fréquent
    analysisManager->FinishNtuple();

    // Ntuple des passages plan +Z
    // Colonnes : x_mm, y_mm, z_mm, ekin_keV, pdg, name
    g_planePassageNtupleId = analysisManager->CreateNtuple("plane_passages", "Traversées +Z du plan mince");
    analysisManager->CreateNtupleDColumn(g_planePassageNtupleId, "x_mm");
    analysisManager->CreateNtupleDColumn(g_planePassageNtupleId, "y_mm");
    analysisManager->CreateNtupleDColumn(g_planePassageNtupleId, "z_mm");
    analysisManager->CreateNtupleDColumn(g_planePassageNtupleId, "ekin_keV");
    analysisManager->CreateNtupleIColumn(g_planePassageNtupleId, "pdg");
    analysisManager->CreateNtupleSColumn(g_planePassageNtupleId, "name");
    analysisManager->FinishNtuple(g_planePassageNtupleId);


    //  Raccorder l'ID au SD spectral (maintenant défini)
    if (auto* sd = dynamic_cast<SurfaceSpectrumSD*>(
        G4SDManager::GetSDMpointer()->FindSensitiveDetector("SpecSD", /*warning=*/false))) {
        sd->Reset();
    sd->SetPassageNtupleId(g_planePassageNtupleId);
    // (L'aire [cm^2] est réglée côté DetectorConstruction via specSD->SetArea_cm2(...))
        }
}

void FinalizeAnalysis()
{
    auto man = G4AnalysisManager::Instance();
    #if 0
    // Déplacé dans RunAction::EndOfRunAction()
    man->Write();
    man->CloseFile(false); // false = pratique en mode interactif
    #endif
}

