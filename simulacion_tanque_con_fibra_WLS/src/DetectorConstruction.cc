#include "DetectorConstruction.hh"
#include "PhotonDetSD.hh"

#include "G4Box.hh"
#include "G4Colour.hh"
#include "G4LogicalBorderSurface.hh"
#include "G4LogicalVolume.hh"
#include "G4Material.hh"
#include "G4NistManager.hh"
#include "G4OpticalSurface.hh"
#include "G4PVPlacement.hh"
#include "G4RotationMatrix.hh"
#include "G4SDManager.hh"
#include "G4SystemOfUnits.hh"
#include "G4Torus.hh"
#include "G4Tubs.hh"
#include "G4UnionSolid.hh"
#include "G4VisAttributes.hh"

DetectorConstruction::DetectorConstruction() = default;

DetectorConstruction::~DetectorConstruction()
{
  for (auto vis : fVisAttributes) {
    delete vis;
  }
}

G4VPhysicalVolume* DetectorConstruction::Construct()
{
  G4NistManager* nist = G4NistManager::Instance();

  // =========================================================================
  // 1. TABLAS ESPECTRALES (650 nm -> 300 nm)
  // =========================================================================
  std::vector<G4double> photonEnergy = {
    1.91 * eV, 2.07 * eV, 2.25 * eV, 2.41 * eV, 2.52 * eV,
    2.67 * eV, 2.85 * eV, 3.02 * eV, 3.26 * eV, 3.54 * eV, 4.13 * eV
  };

  G4Material* air = nist->FindOrBuildMaterial("G4_AIR");
  auto airMPT = new G4MaterialPropertiesTable();
  std::vector<G4double> rindexAir(photonEnergy.size(), 1.0003);
  airMPT->AddProperty("RINDEX", photonEnergy, rindexAir);
  air->SetMaterialPropertiesTable(airMPT);

  G4Material* ultraPureWater = nist->FindOrBuildMaterial("G4_WATER");
  auto waterMPT = new G4MaterialPropertiesTable();
  std::vector<G4double> rindexWater = {
    1.331, 1.332, 1.334, 1.336, 1.337, 1.338, 1.340, 1.342, 1.345, 1.349, 1.359
  };
  std::vector<G4double> absWater = {
    3.0 * m, 4.5 * m, 15.0 * m, 35.0 * m, 45.0 * m, 55.0 * m, 65.0 * m, 65.0 * m, 50.0 * m, 35.0 * m, 15.0 * m
  };
  waterMPT->AddProperty("RINDEX", photonEnergy, rindexWater);
  waterMPT->AddProperty("ABSLENGTH", photonEnergy, absWater);
  ultraPureWater->SetMaterialPropertiesTable(waterMPT);

  G4Material* lldpe = nist->FindOrBuildMaterial("G4_POLYETHYLENE");

  // Silicio del SiPM acoplado ópticamente (RINDEX = 1.59, ABSLENGTH = 1 nm para absorber tras cruzar frontera)
  G4Material* silicon = nist->FindOrBuildMaterial("G4_Si");
  auto siMPT = new G4MaterialPropertiesTable();
  std::vector<G4double> rindexSi(photonEnergy.size(), 1.59);
  std::vector<G4double> absSi(photonEnergy.size(), 1.0 * nm);
  siMPT->AddProperty("RINDEX", photonEnergy, rindexSi);
  siMPT->AddProperty("ABSLENGTH", photonEnergy, absSi);
  silicon->SetMaterialPropertiesTable(siMPT);

  // Núcleo Fibra Saint-Gobain BCF-92
  G4Material* wlsCoreMat = nist->FindOrBuildMaterial("G4_POLYSTYRENE");
  auto coreMPT = new G4MaterialPropertiesTable();
  std::vector<G4double> rindexCore(photonEnergy.size(), 1.59);
  std::vector<G4double> absCore(photonEnergy.size(), 3.5 * m);
  std::vector<G4double> wlsAbs = {
    10.0 * m, 10.0 * m, 10.0 * m, 10.0 * m, 10.0 * m, 5.0 * mm, 0.8 * mm, 0.25 * mm, 0.60 * mm, 1.20 * mm, 2.00 * mm
  };
  std::vector<G4double> wlsEmission = {
    0.00, 0.02, 0.18, 0.65, 1.00, 0.45, 0.05, 0.00, 0.00, 0.00, 0.00
  };
  coreMPT->AddProperty("RINDEX", photonEnergy, rindexCore);
  coreMPT->AddProperty("ABSLENGTH", photonEnergy, absCore);
  coreMPT->AddProperty("WLSABSLENGTH", photonEnergy, wlsAbs);
  coreMPT->AddProperty("WLSCOMPONENT", photonEnergy, wlsEmission);
  coreMPT->AddConstProperty("WLSTIMECONSTANT", 2.7 * ns);
  wlsCoreMat->SetMaterialPropertiesTable(coreMPT);

  // Revestimiento Interno (Clad 1): PMMA
  G4Material* clad1Mat = nist->FindOrBuildMaterial("G4_PLEXIGLASS");
  auto clad1MPT = new G4MaterialPropertiesTable();
  std::vector<G4double> rindexClad1(photonEnergy.size(), 1.49);
  std::vector<G4double> absClad1(photonEnergy.size(), 10.0 * m);
  clad1MPT->AddProperty("RINDEX", photonEnergy, rindexClad1);
  clad1MPT->AddProperty("ABSLENGTH", photonEnergy, absClad1);
  clad1Mat->SetMaterialPropertiesTable(clad1MPT);

  // Revestimiento Externo (Clad 2): Polímero fluorado
  auto H = nist->FindOrBuildElement("H");
  auto C = nist->FindOrBuildElement("C");
  auto F = nist->FindOrBuildElement("F");
  auto clad2Mat = new G4Material("FluorinatedPolymer", 1.43 * g / cm3, 3);
  clad2Mat->AddElement(C, 2);
  clad2Mat->AddElement(H, 2);
  clad2Mat->AddElement(F, 2);
  auto clad2MPT = new G4MaterialPropertiesTable();
  std::vector<G4double> rindexClad2(photonEnergy.size(), 1.42);
  std::vector<G4double> absClad2(photonEnergy.size(), 10.0 * m);
  clad2MPT->AddProperty("RINDEX", photonEnergy, rindexClad2);
  clad2MPT->AddProperty("ABSLENGTH", photonEnergy, absClad2);
  clad2Mat->SetMaterialPropertiesTable(clad2MPT);

  // =========================================================================
  // 2. TANQUE ROTOPLAS 450 L + AGUA + TYVEK 1085D
  // =========================================================================
  G4double tankInnerR    = 42.0 * cm;
  G4double tankWallThick = 0.4 * cm;
  G4double tankOuterR    = tankInnerR + tankWallThick;
  G4double tankHalfH     = 50.5 * cm;
  G4double waterHalfH    = 40.6 * cm;

  auto solidWorld = new G4Box("World", 65.0 * cm, 65.0 * cm, 75.0 * cm);
  auto logicWorld = new G4LogicalVolume(solidWorld, air, "World");
  auto physiWorld = new G4PVPlacement(nullptr, G4ThreeVector(), logicWorld, "World", nullptr, false, 0, true);

  auto solidTankWall = new G4Tubs("TankWall", tankInnerR, tankOuterR, tankHalfH, 0. * deg, 360. * deg);
  auto logicTankWall = new G4LogicalVolume(solidTankWall, lldpe, "TankWall");
  auto physiTankWall = new G4PVPlacement(nullptr, G4ThreeVector(), logicTankWall, "TankWall", logicWorld, false, 0, true);

  auto solidTankCap = new G4Tubs("TankCap", 0. * cm, tankOuterR, tankWallThick / 2., 0. * deg, 360. * deg);
  auto logicTankCap = new G4LogicalVolume(solidTankCap, lldpe, "TankCap");
  auto physiBottomCap = new G4PVPlacement(nullptr, G4ThreeVector(0., 0., -tankHalfH - tankWallThick / 2.),
                                          logicTankCap, "TankBottomCap", logicWorld, false, 0, true);
  new G4PVPlacement(nullptr, G4ThreeVector(0., 0., tankHalfH + tankWallThick / 2.),
                    logicTankCap, "TankTopCap", logicWorld, false, 1, true);

  G4double waterZOffset = -tankHalfH + waterHalfH;
  auto solidWater = new G4Tubs("WaterVolume", 0. * cm, tankInnerR, waterHalfH, 0. * deg, 360. * deg);
  auto logicWater = new G4LogicalVolume(solidWater, ultraPureWater, "WaterVolume");
  auto physiWater = new G4PVPlacement(nullptr, G4ThreeVector(0., 0., waterZOffset),
                                      logicWater, "WaterVolume", logicWorld, false, 0, true);

  auto tyvekSurface = new G4OpticalSurface("Tyvek1085D_InWater", unified, groundfrontpainted, dielectric_dielectric, 0.2);
  auto tyvekMPT = new G4MaterialPropertiesTable();
  std::vector<G4double> refl_tyvek = {
    0.95, 0.95, 0.95, 0.95, 0.95, 0.95, 0.94, 0.94, 0.93, 0.91, 0.87
  };
  tyvekMPT->AddProperty("REFLECTIVITY", photonEnergy, refl_tyvek);
  tyvekSurface->SetMaterialPropertiesTable(tyvekMPT);

  new G4LogicalBorderSurface("TyvekWallBorder", physiWater, physiTankWall, tyvekSurface);
  new G4LogicalBorderSurface("TyvekBottomBorder", physiWater, physiBottomCap, tyvekSurface);

  // =========================================================================
  // 3. FIBRA EN "U" ANIDADA JERÁRQUICAMENTE (Core -> Clad1 -> Clad2 -> Water)
  // =========================================================================
  G4double rCore         = 0.44 * mm;
  G4double rClad1        = 0.47 * mm;
  G4double rClad2        = 0.50 * mm;
  G4double bendRadius    = 100.0 * mm;
  G4double straightLen   = 300.0 * mm;
  G4double straightHalfL = straightLen / 2.0;

  // Sólidos macizos anidados para fronteras ópticas limpias sin huecos booleanos
  auto buildSolidU = [&](const G4String& name, G4double rMax) -> G4VSolid* {
    auto leftArm   = new G4Tubs(name + "_Left",  0.0 * mm, rMax, straightHalfL, 0.0 * deg, 360.0 * deg);
    auto rightArm  = new G4Tubs(name + "_Right", 0.0 * mm, rMax, straightHalfL, 0.0 * deg, 360.0 * deg);
    auto bendTorus = new G4Torus(name + "_Bend", 0.0 * mm, rMax, bendRadius, 180.0 * deg, 180.0 * deg);

    auto rotToBottomXZ = new G4RotationMatrix();
    rotToBottomXZ->rotateX(-90.0 * deg);

    auto union1 = new G4UnionSolid(name + "_U1", leftArm, bendTorus, rotToBottomXZ,
                                   G4ThreeVector(bendRadius, 0.0, -straightHalfL));
    return new G4UnionSolid(name, union1, rightArm, nullptr,
                              G4ThreeVector(2.0 * bendRadius, 0.0, 0.0));
  };

  G4VSolid* solidFiberClad2 = buildSolidU("WLSFiberClad2", rClad2);
  G4VSolid* solidFiberClad1 = buildSolidU("WLSFiberClad1", rClad1);
  G4VSolid* solidFiberCore  = buildSolidU("WLSFiberCore",  rCore);

  auto logicFiberClad2 = new G4LogicalVolume(solidFiberClad2, clad2Mat,   "WLSFiberClad2");
  auto logicFiberClad1 = new G4LogicalVolume(solidFiberClad1, clad1Mat,   "WLSFiberClad1");
  auto logicFiberCore  = new G4LogicalVolume(solidFiberCore,  wlsCoreMat, "WLSFiberCore");

  G4double fiberCenterZ = 50.0 * mm;
  G4ThreeVector fiberPos(-bendRadius, 0.0 * mm, fiberCenterZ);

  // Colocación madre -> hija concéntrica
  new G4PVPlacement(nullptr, fiberPos, logicFiberClad2, "WLSFiberClad2", logicWater, false, 0, true);
  new G4PVPlacement(nullptr, G4ThreeVector(), logicFiberClad1, "WLSFiberClad1", logicFiberClad2, false, 0, true);
  new G4PVPlacement(nullptr, G4ThreeVector(), logicFiberCore,  "WLSFiberCore",  logicFiberClad1, false, 0, true);

  // =========================================================================
  // 4. SENSORES ÓPTICOS SiPM (12 mm x 12 mm) EN AMBOS EXTREMOS
  // =========================================================================
  G4double detHalfSize = 6.00 * mm;
  G4double detHalfZ    = 0.50 * mm;
  G4double detPosZ     = fiberCenterZ + straightHalfL + detHalfZ;

  auto solidPhotonDet = new G4Box("PhotonDet", detHalfSize, detHalfSize, detHalfZ);
  auto logicPhotonDet = new G4LogicalVolume(solidPhotonDet, silicon, "PhotonDet_LV");

  new G4PVPlacement(nullptr, G4ThreeVector(-bendRadius, 0.0, detPosZ),
                    logicPhotonDet, "PhotonDet_Left", logicWater, false, 0, true);
  new G4PVPlacement(nullptr, G4ThreeVector(+bendRadius, 0.0, detPosZ),
                    logicPhotonDet, "PhotonDet_Right", logicWater, false, 1, true);

  // =========================================================================
  // 5. VISUALIZACIÓN
  // =========================================================================
  auto visWorld = new G4VisAttributes(false);
  logicWorld->SetVisAttributes(visWorld);
  fVisAttributes.push_back(visWorld);

  auto visTank = new G4VisAttributes(G4Colour(0.25, 0.25, 0.25, 0.20));
  visTank->SetForceSolid(true);
  logicTankWall->SetVisAttributes(visTank);
  logicTankCap->SetVisAttributes(visTank);
  fVisAttributes.push_back(visTank);

  auto visWater = new G4VisAttributes(G4Colour(0.0, 0.6, 1.0, 0.20));
  visWater->SetForceSolid(true);
  logicWater->SetVisAttributes(visWater);
  fVisAttributes.push_back(visWater);

  auto visCore = new G4VisAttributes(G4Colour(0.1, 1.0, 0.2, 1.0));
  visCore->SetForceSolid(true);
  logicFiberCore->SetVisAttributes(visCore);
  fVisAttributes.push_back(visCore);

  auto visClad1 = new G4VisAttributes(G4Colour(0.8, 1.0, 0.8, 0.4));
  logicFiberClad1->SetVisAttributes(visClad1);
  fVisAttributes.push_back(visClad1);

  auto visClad2 = new G4VisAttributes(G4Colour(1.0, 1.0, 1.0, 0.3));
  logicFiberClad2->SetVisAttributes(visClad2);
  fVisAttributes.push_back(visClad2);

  auto visDet = new G4VisAttributes(G4Colour(1.0, 0.1, 0.1, 1.0));
  visDet->SetForceSolid(true);
  logicPhotonDet->SetVisAttributes(visDet);
  fVisAttributes.push_back(visDet);

  return physiWorld;
}

void DetectorConstruction::ConstructSDandField()
{
  auto sdManager = G4SDManager::GetSDMpointer();
  auto photonDetSD = new PhotonDetSD("WLS/PhotonDet");
  sdManager->AddNewDetector(photonDetSD);
  SetSensitiveDetector("PhotonDet_LV", photonDetSD, true);
}
