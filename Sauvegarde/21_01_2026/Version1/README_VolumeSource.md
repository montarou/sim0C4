# Modifications pour Source Volumique - Anode Tungstène GDML

## Résumé des modifications

Les fichiers suivants ont été modifiés pour permettre d'utiliser le volume GDML `MiniX-TubeXAnodeTungsten-Tungsten` comme source volumique de particules.

## Fichiers modifiés

### 1. DetectorConstruction.hh

**Ajouts :**
- `fLogicAnode` : Pointeur vers le volume logique de l'anode
- `fPhysAnode` : Pointeur vers le volume physique de l'anode
- `GetAnodeLogicalVolume()` : Accesseur pour le volume logique
- `GetAnodePhysicalVolume()` : Accesseur pour le volume physique  
- `GetAnodeSolid()` : Retourne le solide de l'anode pour le test `Inside()`
- `GetAnodeBoundingBox()` : Retourne les dimensions de la boîte englobante

### 2. DetectorConstruction.cc

**Ajouts :**
- Include de `G4VSolid.hh` et `G4VisExtent.hh`
- Stockage des pointeurs `fLogicAnode` et `fPhysAnode` lors du chargement GDML
- Implémentation de `GetAnodeSolid()` 
- Implémentation de `GetAnodeBoundingBox()` utilisant `G4VisExtent`
- Affichage des informations sur le volume source au démarrage
- Visualisation en orange de l'anode pour la distinguer

### 3. PrimaryGeneratorAction2.hh

**Ajouts :**
- `fUseVolumeSource` : Flag pour activer/désactiver le mode source volumique
- `fAnodeXmin/Xmax, fAnodeYmin/Ymax, fAnodeZmin/Zmax` : Bounding box
- `fAnodeSolid` : Pointeur vers le solide pour le test `Inside()`
- `fAnodeInitialized` : Flag d'initialisation
- `GeneratePositionInAnode()` : Génère une position aléatoire dans le volume
- `SetVolumeSourceMode()` / `GetVolumeSourceMode()` : Contrôle du mode
- `InitializeAnodeVolume()` : Initialisation du volume source

### 4. PrimaryGeneratorAction2.cc

**Ajouts :**
- Includes pour `G4VSolid.hh`, `G4LogicalVolume.hh`, etc.
- `InitializeAnodeVolume()` : Récupère le DetectorConstruction et initialise la bounding box
- `GeneratePositionInAnode()` : Implémente le **rejection sampling** :
  1. Génère un point aléatoire dans la bounding box
  2. Teste si le point est à l'intérieur du solide avec `Inside()`
  3. Accepte ou rejette le point
- Modification de `GeneratePrimaries()` pour utiliser `GeneratePositionInAnode()`

## Principe du Rejection Sampling

Le volume GDML est un solide tessellé (maillage triangulaire). Pour générer des positions uniformément distribuées dans ce volume :

1. On calcule la **bounding box** (boîte englobante) du solide
2. On génère un point aléatoire uniformément dans cette boîte
3. On teste si le point est à l'intérieur du solide avec `G4VSolid::Inside()`
4. Si oui, on accepte le point ; sinon, on recommence

Pour l'anode tungstène (disque de ~7mm de diamètre, 1µm d'épaisseur), l'efficacité du rejection sampling est d'environ π/4 ≈ 78%.

## Utilisation

### Mode source volumique (par défaut)

```cpp
// Dans PrimaryGeneratorAction2, le mode est activé par défaut
fUseVolumeSource = true;
```

### Pour désactiver et revenir à la source ponctuelle

```cpp
// Dans votre code d'initialisation ou via une macro
PrimaryGeneratorAction2* gen = ...;
gen->SetVolumeSourceMode(false);  // Retour à la source ponctuelle (0, 0, -0.5µm)
```

## Logs de debug

Le générateur affiche maintenant le mode de source dans les logs :

```
[GEN] event=0 pos(mm)=(1.234, -0.567, -0.0005) dir=(0.1, 0.2, 0.97) E=25.3 keV [VOLUME SOURCE]
```

## Notes importantes

1. **Performance** : Le rejection sampling est très efficace pour ce volume (disque plat). Le nombre maximum de tentatives est limité à 100000.

2. **Bounding box** : Les dimensions sont automatiquement récupérées du solide GDML :
   - X : [-3.5, 3.5] mm
   - Y : [-3.5, 3.5] mm  
   - Z : [-0.001, 0.0] mm

3. **Compatibilité** : Le code reste compatible avec l'ancienne source ponctuelle si `fUseVolumeSource = false`.

4. **Initialisation** : Le volume source est initialisé au premier appel de `GeneratePrimaries()` pour s'assurer que la géométrie est construite.
