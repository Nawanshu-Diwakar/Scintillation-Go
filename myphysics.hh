#ifndef MYPHYSICS_HH
#define MYPHYSICS_HH 


#include "G4VModularPhysicsList.hh"
#include "G4EmStandardPhysics.hh"
#include "G4OpticalPhysics.hh"
#include "G4DecayPhysics.hh"

class Myphysics : public G4VModularPhysicsList
{
  public:
    Myphysics();
    ~Myphysics();

};

#endif