#ifndef MYGEN_HH
#define MYGEN_HH 
#include "G4VUserPrimaryGeneratorAction.hh"
#include "G4ParticleGun.hh"
#include "G4SystemOfUnits.hh"
#include "G4ParticleTable.hh"

class myprimarygen : public G4VUserPrimaryGeneratorAction
{
  public:
    myprimarygen();
    ~myprimarygen();

    virtual void GeneratePrimaries(G4Event*);

private:
    G4ParticleGun* fParticleGun;
};
#endif