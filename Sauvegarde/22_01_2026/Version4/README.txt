================================================================================
     SUIVI STEP PAR STEP DES 10 PREMIERS EVENEMENTS - VERSION CORRIGEE
================================================================================

INSTALLATION :
--------------
1. REMPLACER include/SteppingAction.hh par celui fourni
2. REMPLACER src/SteppingAction.cc par celui fourni  
3. REMPLACER src/RunAction.cc par celui fourni

4. RECOMPILER :
   cd build
   make clean
   make

FORMAT DE SORTIE ATTENDU :
--------------------------
========================================================================================================
                         SUIVI STEP PAR STEP DES 10 PREMIERS EVENEMENTS
========================================================================================================
 Evt  Trk Stp    Part Sec Ekin(keV)  PreVolume                        PrePos(mm)  PostVolume                      PostPos(mm)
------------------------------------------------------------------------------------------------------------------------------------------

>>> Evenement #0 (total suivi: 1/10) <<<

   0    1   1   gamma   0    23.089  MiniX-TubeXAnodeTu..       (2.07,-0.54,-0.00)  MiniX-TubeXContenu..       (2.07,-0.54,0.00)
   0    1   2   gamma   0    23.089  MiniX-TubeXContenu..       (2.07,-0.54,0.00)  MiniX-TubeXFenetrB..       (2.10,-0.64,0.05)
   0    2   1      e-   1    21.525  MiniX-TubeXAlumine..       (2.41,-1.84,0.62)  MiniX-TubeXAlumine..       (2.41,-1.84,0.61)

>>> Evenement #1 (total suivi: 2/10) <<<

   1    1   1   gamma   0     4.890  MiniX-TubeXAnodeTu..      (-3.34,0.64,-0.00)  MiniX-TubeXContenu..      (-3.34,0.64,0.00)
   ...

================================================================================
FIN DU SUIVI STEP PAR STEP - 10 evenements suivis (max=10)
================================================================================

CORRECTIONS APPORTEES :
-----------------------
1. Le compteur compte maintenant les EVENEMENTS (pas les trackID)
2. Les noms de volumes sont tronqués à 20 caractères (+ "..")
3. Les noms de particules sont tronqués à 6 caractères
4. Les colonnes sont mieux alignées

COLONNES :
----------
| Evt       | ID de l'événement (0, 1, 2...)              |
| Trk       | ID du track dans cet événement              |
| Stp       | Numéro du step                              |
| Part      | Nom de particule (tronqué à 6 car.)         |
| Sec       | 0=primaire, 1=secondaire                    |
| Ekin(keV) | Énergie cinétique au début du step          |
| PreVolume | Volume au début (tronqué à 20 car.)         |
| PrePos    | Position (x,y,z) en mm                      |
| PostVolume| Volume à la fin (tronqué à 20 car.)         |
| PostPos   | Position (x,y,z) en mm                      |

================================================================================
