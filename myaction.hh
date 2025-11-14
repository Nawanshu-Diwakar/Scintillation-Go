#ifndef MYACTION_HH
#define MYACTION_HH

#include "G4VUserActionInitialization.hh"
#include "myrun.hh"
#include "mygen.hh"
#include "event.hh"
#include "stepping.hh"

class MyActionInitialization : public G4VUserActionInitialization
{
public:
    MyActionInitialization();
    ~MyActionInitialization();

    virtual void Build() const;
};

#endif
