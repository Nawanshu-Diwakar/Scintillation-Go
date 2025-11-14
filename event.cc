#include "event.hh"

MyEventAction::MyEventAction(MyRunAction*)
    : G4UserEventAction(),
      fPhotonCount(0)
{}

MyEventAction::~MyEventAction()
{}

void MyEventAction::BeginOfEventAction(const G4Event* )
{
    fPhotonCount = 0;
    store_event = false;
}

void MyEventAction::EndOfEventAction(const G4Event* event)
{
    auto analysisManager = G4AnalysisManager::Instance();
    G4int eventID = event->GetEventID();

    // Fill into PHOTON ntuple (#1)
    analysisManager->FillNtupleIColumn(1, 0, eventID);     // column 0 in ntuple 1
    analysisManager->FillNtupleIColumn(1, 1, fPhotonCount); // column 1 in ntuple 1
    analysisManager->AddNtupleRow(1);

   G4cout << "Event " << eventID 
          << ": " << fPhotonCount 
          << " optical photons produced." << G4endl;
}
