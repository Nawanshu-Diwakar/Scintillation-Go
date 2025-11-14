#include "stepping.hh"
#include "event.hh"
#include "G4Step.hh"
#include "G4Track.hh"
#include "G4OpticalPhoton.hh"
#include "photoncounter.hh"


MySteppingAction::MySteppingAction(MyEventAction* eventAction)
: G4UserSteppingAction(),
  fEventAction(eventAction)
{}


MySteppingAction::~MySteppingAction()
{}

void MySteppingAction::UserSteppingAction(const G4Step* step)
{
    const G4Track* track = step->GetTrack();

    // Check for newly created optical photons
    if (track->GetDefinition() == G4OpticalPhoton::OpticalPhotonDefinition()
        && track->GetCurrentStepNumber() == 1)
    {
        // increment global run counter
        PhotonCounter::Inc();

        // update per-event counter (optional, kept for event-level bookkeeping)
        fEventAction->AddPhoton();
        

    }

    G4String processName = step->GetPostStepPoint()->GetProcessDefinedStep()->GetProcessName();

    G4String particleName = track->GetDefinition()->GetParticleName();
    
    if (particleName == "e-" && processName == "Cerenkov")
    {
        // increment Cerenkov photon counter
        //PhotonCounter::IncCerenkov();
        
    } 
}