#include "Myconstruct.hh"

#include "G4VisAttributes.hh"
#include "G4Colour.hh"

Myconstruct::Myconstruct() : G4VUserDetectorConstruction()
{}

Myconstruct::~Myconstruct()
{}

G4VPhysicalVolume* Myconstruct::Construct()
{
    // Define materials

G4double z, a, density;

    G4NistManager* nist = G4NistManager::Instance();

    G4Material* fLXe = new G4Material("LXe",z=54.,a=131.29*g/mole,density=3.020*g/cm3);

std::vector<G4double> lxe_Energy = {7.0*eV, 7.07*eV, 7.14*eV};

std::vector<G4double> lxe_SCINT = {0.1, 1.0, 0.1};
std::vector<G4double> lxe_RIND  = {1.5,1.5,1.5};
std::vector<G4double> lxe_ABSL  = {35.*cm, 35.*cm, 35.*cm};
    G4MaterialPropertiesTable* fLXe_mt = new G4MaterialPropertiesTable();
    fLXe_mt->AddProperty("SCINTILLATIONCOMPONENT1", lxe_Energy, lxe_SCINT);
    fLXe_mt->AddProperty("SCINTILLATIONCOMPONENT2", lxe_Energy, lxe_SCINT);
    fLXe_mt->AddProperty("RINDEX",        lxe_Energy, lxe_RIND);
    fLXe_mt->AddProperty("ABSLENGTH",     lxe_Energy, lxe_ABSL);
    fLXe_mt->AddConstProperty("SCINTILLATIONYIELD", 200./MeV);
    fLXe_mt->AddConstProperty("RESOLUTIONSCALE", 1.0);
    fLXe_mt->AddConstProperty("SCINTILLATIONTIMECONSTANT1", 20.*ns);
    fLXe_mt->AddConstProperty("SCINTILLATIONTIMECONSTANT2", 45.*ns);
    fLXe_mt->AddConstProperty("SCINTILLATIONYIELD1", 1.0);
    fLXe_mt->AddConstProperty("SCINTILLATIONYIELD2", 0.0);
    fLXe->SetMaterialPropertiesTable(fLXe_mt);




    G4Material* worldMat = nist->FindOrBuildMaterial("G4_AIR");


G4double energy_world[3] = {7.0*eV, 7.07*eV, 7.14*eV};
G4double rindex_world[3] = {1.0,1.0,1.0};
G4MaterialPropertiesTable* mptWorld = new G4MaterialPropertiesTable();
mptWorld->AddProperty("RINDEX", energy_world, rindex_world, 3);

worldMat->SetMaterialPropertiesTable(mptWorld);

    G4Box* solidWorld= new G4Box("solidWorld", 0.5*m, 0.5*m, 0.5*m);

    G4Material* detectorMat = new G4Material("LXe",z=54.,a=131.29*g/mole,density=3.020*g/cm3);
G4double energyDetector[3] = {7.0*eV, 7.07*eV, 7.14*eV};
G4double rindexDetector[3] = {1.5,1.5,1.5};
G4MaterialPropertiesTable* mptDetector = new G4MaterialPropertiesTable();
mptDetector->AddProperty("RINDEX", energyDetector, rindexDetector, 3);

detectorMat->SetMaterialPropertiesTable(mptDetector);

    G4LogicalVolume* logicWorld = new G4LogicalVolume(solidWorld, worldMat, "logicWorld");

    G4VPhysicalVolume* physWorld = new G4PVPlacement(0, G4ThreeVector(0., 0., 0.), logicWorld, "physWorld", 0, false, 0, true);

//    G4Box* solidRadiator = new G4Box("solidRadiator", 0.4*m, 0.4*m, 0.01*m);

 //   G4LogicalVolume* logicRadiator = new G4LogicalVolume(solidRadiator, Aerogel, "logicRadiator");

//    G4VPhysicalVolume* physRadiator = new G4PVPlacement(0, G4ThreeVector(0., 0., 0.25*m), logicRadiator, "physRadiator", logicWorld, false, 0, true);

    G4Box* solidDetector = new G4Box("solidDetector", 0.005*m, 0.005*m, 0.01*m);

    logicDetector = new G4LogicalVolume(solidDetector, detectorMat, "logicDetector");

    G4VisAttributes* visDet = new G4VisAttributes(G4Colour(1.0, 0.0, 0.0,0.5)); // red
    visDet->SetForceSolid(true);
    logicDetector->SetVisAttributes(visDet);

    for (G4int i = 0; i < 20; i++) {
        for (G4int j = 0; j < 20; j++) {
            new G4PVPlacement(0, G4ThreeVector(-0.1*m + (i+0.5)*m/100, -0.1*m + (j+0.5)*m/100, 0.49*m), logicDetector, "physDetector", logicWorld, false, i*100 + j, true);
        }
    }






// --- Define LXe volume ---


    G4Box* solidLXe = new G4Box("LXeBox", 10*cm, 10*cm, 1.0*cm);
G4LogicalVolume* logicLXe = new G4LogicalVolume(solidLXe, fLXe, "logicLXe");

   // translucent cyan for LXe
    G4VisAttributes* visLXe = new G4VisAttributes(G4Colour(0.0, 0.6, 1.0, 0.3)); // RGBA, alpha=0.3
    visLXe->SetForceSolid(true);
    logicLXe->SetVisAttributes(visLXe);

  G4VPhysicalVolume* physLXe =  new G4PVPlacement(0, G4ThreeVector(0., 0., 0.470*m), logicLXe, "physLXe", logicWorld, false, 0, true);

  

// --- Define reflector surface (metal-like mirror) ---
G4OpticalSurface* reflectorSurface = new G4OpticalSurface("ReflectorSurface");
reflectorSurface->SetType(dielectric_metal);
reflectorSurface->SetModel(unified);
reflectorSurface->SetFinish(polished);

std::vector<G4double> photonEnergy = {7.0*eV, 7.07*eV, 7.14*eV};
std::vector<G4double> reflectivity = {0.98, 0.98, 0.98};
//std::vector<G4double> efficiency   = {0.0, 0.0, 0.0};


G4MaterialPropertiesTable* reflectorMPT = new G4MaterialPropertiesTable();
reflectorMPT->AddProperty("REFLECTIVITY", photonEnergy, reflectivity);
//reflectorMPT->AddProperty("EFFICIENCY", photonEnergy, efficiency);
reflectorSurface->SetMaterialPropertiesTable(reflectorMPT);


G4Box* solidMirror1 = new G4Box("solidMirror1", 10*cm, 0.1*mm, 1.0*cm);
G4LogicalVolume* logicMirror1 = new G4LogicalVolume(solidMirror1, worldMat, "logicMirror1");


// Place one above LXe
G4VPhysicalVolume* physMirrorTop = new G4PVPlacement(
    0, G4ThreeVector(0., 10 *cm + 0.1*mm, 0.470*m),
    logicMirror1, "physMirrorTop", logicWorld, false, 0, true);

// Place one below LXe
G4VPhysicalVolume* physMirrorBottom = new G4PVPlacement(
    0, G4ThreeVector(0., -10 *cm - 0.1*mm, 0.470*m),
    logicMirror1, "physMirrorBottom", logicWorld, false, 1, true);


G4Box* solidMirror2 = new G4Box("solidMirror2", 0.1*mm, 10*cm, 1.0*cm);
G4LogicalVolume* logicMirror2 = new G4LogicalVolume(solidMirror2, worldMat, "logicMirror2");



// Place one on the left of LXe
G4VPhysicalVolume* physMirrorLeft = new G4PVPlacement(
    0, G4ThreeVector(-10 *cm - 0.1*mm, 0., 0.470*m),
    logicMirror2, "physMirrorLeft", logicWorld, false, 2, true);

// Place one on the right of LXe
G4VPhysicalVolume* physMirrorRight = new G4PVPlacement(
    0, G4ThreeVector(10 *cm + 0.1*mm, 0., 0.470*m),
    logicMirror2, "physMirrorRight", logicWorld, false, 3, true);

G4VisAttributes* solidMirror1Vis = new G4VisAttributes(G4Colour(1.0, 1.0, 1.0, 0.0)); 
solidMirror1Vis->SetForceSolid(true);
logicMirror1->SetVisAttributes(solidMirror1Vis);

G4VisAttributes* solidMirror2Vis = new G4VisAttributes(G4Colour(1.0, 1.0, 1.0, 0.0)); 
solidMirror2Vis->SetForceSolid(true);
logicMirror2->SetVisAttributes(solidMirror2Vis);


G4Box* solidMirror3 = new G4Box("solidMirror3", 10*cm, 10*cm, 0.1*mm);
G4LogicalVolume* logicMirror3 = new G4LogicalVolume(solidMirror3, worldMat, "logicMirror3");    
// Place one in front of LXe
G4VPhysicalVolume* physMirrorFront = new G4PVPlacement(
    0, G4ThreeVector(0., 0., 0.470*m - 1.0*cm - 0.1*mm),
    logicMirror3, "physMirrorFront", logicWorld, false, 4, true);

G4VisAttributes* solidMirror3Vis = new G4VisAttributes(G4Colour(1.0, 1.0, 1.0, 1.0));
solidMirror3Vis->SetForceSolid(true);   
logicMirror3->SetVisAttributes(solidMirror3Vis);


// --- Attach reflective surfaces only between LXe and mirrors ---
new G4LogicalBorderSurface("LXeTopReflector",    physLXe, physMirrorTop, reflectorSurface);
new G4LogicalBorderSurface("LXeBottomReflector", physLXe, physMirrorBottom, reflectorSurface);
new G4LogicalBorderSurface("LXeLeftReflector",   physLXe, physMirrorLeft, reflectorSurface);
new G4LogicalBorderSurface("LXeRightReflector",  physLXe, physMirrorRight, reflectorSurface);
new G4LogicalBorderSurface("LXeFrontReflector",  physLXe, physMirrorFront, reflectorSurface);







    return physWorld;

}

void Myconstruct::ConstructSDandField()
{
    MySensitiveDetector* sensDet = new MySensitiveDetector("SensitiveDetector");
    logicDetector->SetSensitiveDetector(sensDet);
}

// sudo chmod a+rw /dev/ttyUSB0
// // --- Define reflector surface (metal-like mirror) ---
// G4OpticalSurface* reflectorSurface = new G4OpticalSurface("ReflectorSurface");
// reflectorSurface->SetType(dielectric_metal);
// reflectorSurface->SetModel(unified);
// reflectorSurface->SetFinish(polished);

// std::vector<G4double> photonEnergy = {7.0*eV, 7.07*eV, 7.14*eV};
// std::vector<G4double> reflectivity = {0.98, 0.98, 0.98};
// std::vector<G4double> efficiency   = {0.0, 0.0, 0.0};

// G4MaterialPropertiesTable* reflectorMPT = new G4MaterialPropertiesTable();
// reflectorMPT->AddProperty("REFLECTIVITY", photonEnergy, reflectivity);
// reflectorMPT->AddProperty("EFFICIENCY", photonEnergy, efficiency);
// reflectorSurface->SetMaterialPropertiesTable(reflectorMPT);

// // --- Create thin air slabs as "mirror plates" above and below LXe ---
// G4Material* worldMat = G4NistManager::Instance()->FindOrBuildMaterial("G4_AIR");

// G4Box* solidMirror = new G4Box("solidMirror", 10*cm, 10*cm, 0.1*mm);
// G4LogicalVolume* logicMirror = new G4LogicalVolume(solidMirror, worldMat, "logicMirror");

// // Optional: make them invisible
// logicMirror->SetVisAttributes(G4VisAttributes::GetInvisible());

// // Place one above LXe
// G4VPhysicalVolume* physMirrorTop = new G4PVPlacement(
//     0, G4ThreeVector(0., 0., 0.471*m + 0.8*cm + 0.1*mm),
//     logicMirror, "physMirrorTop", logicWorld, false, 0, true);

// // Place one below LXe
// G4VPhysicalVolume* physMirrorBottom = new G4PVPlacement(
//     0, G4ThreeVector(0., 0., 0.471*m - 0.8*cm - 0.1*mm),
//     logicMirror, "physMirrorBottom", logicWorld, false, 1, true);

// // --- Attach reflective surfaces only between LXe and mirrors ---
// new G4LogicalBorderSurface("LXeTopReflector",    physLXe, physMirrorTop, reflectorSurface);
// new G4LogicalBorderSurface("LXeBottomReflector", physLXe, physMirrorBottom, reflectorSurface);

