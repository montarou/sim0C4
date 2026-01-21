#ifndef STEPPINGACTION_HH
#define STEPPINGACTION_HH

#include "G4UserSteppingAction.hh"
#include "G4Step.hh"

#include "DetectorConstruction.hh"
#include "EventAction.hh"

#include "SteppingMessenger.hh"
#include "globals.hh"

class SteppingAction : public G4UserSteppingAction
{
public:
    SteppingAction(EventAction* eventAction);
    ~SteppingAction();

    virtual void UserSteppingAction(const G4Step*);
    void SetVerbose(G4int level){fSteppingVerboseLevel = level;};

private:
    EventAction *fEventAction;

    G4int fSteppingVerboseLevel = 0;
    SteppingMessenger* fSteppingMessenger;

};
#endif
