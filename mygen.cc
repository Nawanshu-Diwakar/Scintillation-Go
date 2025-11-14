#include "mygen.hh"

myprimarygen::myprimarygen()
{
   fParticleGun = new G4ParticleGun(1);
}

myprimarygen::~myprimarygen()
{
   delete fParticleGun;
}

void myprimarygen::GeneratePrimaries(G4Event* anEvent)
{ 
    G4ParticleTable* particleTable = G4ParticleTable::GetParticleTable();
    G4String particleName = "gamma"; // Changed from "proton" to "gamma"
    G4ParticleDefinition* particle = particleTable->FindParticle(particleName);

    G4ThreeVector position = G4ThreeVector(0., 0., 0.2*m); // Start before LXe
    G4ThreeVector momentum = G4ThreeVector(0., 0., 1.);
    fParticleGun->SetParticleDefinition(particle);
    fParticleGun->SetParticlePosition(position);
    fParticleGun->SetParticleMomentumDirection(momentum);
   fParticleGun->SetParticleEnergy(1.0*MeV);  // 1.0 MeV gamma ray
    fParticleGun->GeneratePrimaryVertex(anEvent);
}
