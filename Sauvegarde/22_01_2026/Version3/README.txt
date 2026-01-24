================================================================================
     SUIVI STEP PAR STEP DES 10 PREMIÈRES PARTICULES (IMPRESSION CONSOLE)
================================================================================

FICHIERS FOURNIS :
------------------
  include/SteppingAction.hh  - Header modifié (REMPLACER l'existant)
  src/SteppingAction.cc      - Source modifié (REMPLACER l'existant)
  RUNACTION_MODIFICATIONS.txt - Instructions pour modifier RunAction.cc

INSTALLATION :
--------------
1. Copier include/SteppingAction.hh dans votre dossier include/
2. Copier src/SteppingAction.cc dans votre dossier src/
3. Modifier src/RunAction.cc selon RUNACTION_MODIFICATIONS.txt
4. Recompiler : make clean && make

FORMAT DE SORTIE :
------------------
================================================================================
                    SUIVI STEP PAR STEP DES 10 PREMIERES PARTICULES
================================================================================
  Evt TrkID Step Particule Sec  Ekin(keV)              PreVolume                      PrePos(mm)              PostVolume                     PostPos(mm)
--------------------------------------------------------------------------------------------------------------------------------------------------------

>>> Nouvelle particule primaire #1 (trackID=1) <<<

    0     1    1     gamma    0      35.000            physAnode       (0.00,0.00,-0.05)            physVide        (0.05,0.02,0.50)
    0     1    2     gamma    0      35.000            physVide        (0.05,0.02,0.50)              physBe        (0.08,0.03,5.50)
    ...

COLONNES :
----------
| Evt       | ID de l'événement                        |
| TrkID     | ID du track                              |
| Step      | Numéro du step                           |
| Particule | Nom (gamma, e-, e+...)                   |
| Sec       | 0=primaire, 1=secondaire                 |
| Ekin(keV) | Énergie cinétique au début du step       |
| PreVolume | Volume physique au début du step         |
| PrePos    | Position (x,y,z) en mm au début du step  |
| PostVolume| Volume physique à la fin du step         |
| PostPos   | Position (x,y,z) en mm à la fin du step  |

POUR CHANGER LE NOMBRE DE PARTICULES SUIVIES :
----------------------------------------------
Dans RunAction::BeginOfRunAction(), avant ResetTrackedParticlesCount() :

    SteppingAction::SetMaxTrackedParticles(20);  // Pour 20 particules
    SteppingAction::ResetTrackedParticlesCount();

================================================================================
