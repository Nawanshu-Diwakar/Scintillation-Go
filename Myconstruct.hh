#ifndef MYCONSTRUCT_HH
#define MYCONSTRUCT_HH 

#include "G4VUserDetectorConstruction.hh"
#include "G4LogicalVolume.hh"
#include "G4VPhysicalVolume.hh"
#include "G4Box.hh"
#include "G4NistManager.hh"
#include "G4Material.hh"
#include "G4SystemOfUnits.hh"
#include "G4PVPlacement.hh"
#include "mydetect.hh"
#include "G4OpticalPhoton.hh"  
#include "G4OpticalSurface.hh"
#include "G4LogicalBorderSurface.hh"
#include "G4MaterialPropertiesTable.hh"
#include "G4VisAttributes.hh"
#include "G4Colour.hh"
#include "G4PhysicalConstants.hh"

class Myconstruct : public G4VUserDetectorConstruction
{
  public:
    Myconstruct();
    virtual ~Myconstruct();

    virtual G4VPhysicalVolume* Construct();

private:
    G4LogicalVolume* logicDetector;
    virtual void ConstructSDandField();
    
};

#endif