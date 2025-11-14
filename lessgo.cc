#include <iostream>

#include "G4RunManager.hh"
#include "G4MTRunManager.hh"
#include "G4UImanager.hh"
#include "G4VisManager.hh"
#include "G4VisExecutive.hh"
#include "G4UIExecutive.hh"
#include "Myconstruct.hh"
#include "myphysics.hh"
#include "myaction.hh"



int main(int argc, char** argv)
{
    G4RunManager *runManager = new G4RunManager;

    runManager->SetUserInitialization(new Myconstruct());
    runManager->SetUserInitialization(new Myphysics());
    runManager->SetUserInitialization(new MyActionInitialization());
    runManager->Initialize();


    G4UIExecutive *ui = new G4UIExecutive(argc, argv);

    G4VisManager* visManager = new G4VisExecutive;
    visManager->Initialize();

    G4UImanager* UImanager = G4UImanager::GetUIpointer();
   

 UImanager->ApplyCommand("/vis/open OGL");
    UImanager->ApplyCommand("/vis/drawVolume");

    UImanager->ApplyCommand("/vis/scene/add/hits");

// ...existing code...
    UImanager->ApplyCommand("/vis/viewer/set/autoRefresh true");
    UImanager->ApplyCommand("/vis/scene/add/trajectories");
    UImanager->ApplyCommand("/vis/scene/add/axes 0 0 0 10 cm");
    UImanager->ApplyCommand("/vis/scene/endOfEventAction accumulate");
    UImanager->ApplyCommand("/vis/enable");
    UImanager->ApplyCommand("/vis/viewer/flush");
//   UImanager->ApplyCommand("/control/execute vis.mac");
    UImanager->ApplyCommand("/tracking/verbose 1")


 ui->SessionStart();
    return 0;

}


