#include "myaction.hh"

MyActionInitialization::MyActionInitialization()
{}
MyActionInitialization::~MyActionInitialization()
{}
void MyActionInitialization::Build() const
{
    myprimarygen *generator = new myprimarygen();
    SetUserAction(generator);
    MyRunAction *runAction = new MyRunAction();
    SetUserAction(runAction);
    MyEventAction *eventAction = new MyEventAction(runAction);
    SetUserAction(eventAction);
    MySteppingAction *steppingAction = new MySteppingAction(eventAction);
    SetUserAction(steppingAction);
}