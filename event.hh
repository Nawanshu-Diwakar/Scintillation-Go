#ifndef EVENT_HH
#define EVENT_HH

#include "G4UserEventAction.hh"
#include "G4Event.hh"
#include "G4AnalysisManager.hh"
#include "myrun.hh"


class MyEventAction : public G4UserEventAction
{
public:
    MyEventAction(MyRunAction*);
    ~MyEventAction();

    virtual void BeginOfEventAction(const G4Event*);
    virtual void EndOfEventAction(const G4Event*);

    void AddPhoton() { fPhotonCount++; }
    G4bool store_event = false;
    

private:
        MyRunAction* fRunAction;  
    G4int fPhotonCount;
};

#endif