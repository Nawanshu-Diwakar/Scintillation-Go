#include "myrun.hh"
#include "photoncounter.hh"

MyRunAction::MyRunAction()
{
    G4AnalysisManager *analysisManager = G4AnalysisManager::Instance();

    analysisManager->CreateNtuple("Hits", "Photon Hits");
    analysisManager->CreateNtupleIColumn("fEvent");
    analysisManager->CreateNtupleIColumn("fX");
    analysisManager->CreateNtupleIColumn("fY");
    analysisManager->CreateNtupleIColumn("fZ");
    analysisManager->FinishNtuple(0);

    analysisManager->CreateNtuple("Photons", "Photon production per event");
    analysisManager->CreateNtupleIColumn("EventID");
    analysisManager->CreateNtupleIColumn("NPhotons");
    analysisManager->FinishNtuple(1);
}

MyRunAction::~MyRunAction()
{}

void MyRunAction::BeginOfRunAction(const G4Run *)
{
        G4AnalysisManager *analysisManager = G4AnalysisManager::Instance();


    analysisManager->OpenFile("output.root");
    PhotonCounter::Reset();
    evts.clear();
}

void MyRunAction::EndOfRunAction(const G4Run *)
{
    G4AnalysisManager *analysisManager = G4AnalysisManager::Instance();

    analysisManager->Write();
    analysisManager->CloseFile();
     G4cout << "Total optical photons created this run: " << PhotonCounter::GetTotal() << G4endl;
}
