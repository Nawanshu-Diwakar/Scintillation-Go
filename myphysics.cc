#include "myphysics.hh"

Myphysics::Myphysics() : G4VModularPhysicsList()
{
    RegisterPhysics(new G4EmStandardPhysics());
    RegisterPhysics(new G4OpticalPhysics());
    RegisterPhysics(new G4DecayPhysics());
    
}

Myphysics::~Myphysics()
{
}
