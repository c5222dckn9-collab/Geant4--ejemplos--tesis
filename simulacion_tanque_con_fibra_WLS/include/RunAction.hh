#ifndef RunAction_h
#define RunAction_h 1

#include "G4UserRunAction.hh"
#include "globals.hh"
#include <fstream>

class G4Run;

class RunAction : public G4UserRunAction
{
  public:
    RunAction() = default;
    ~RunAction() override = default;

    void BeginOfRunAction(const G4Run* run) override;
    void EndOfRunAction(const G4Run* run) override;

    void AddEventHits(G4double thetaDeg, G4int eventID, G4int leftHits, G4int rightHits);

  private:
    G4int fTotalLeft  = 0;
    G4int fTotalRight = 0;
    G4double fCurrentTheta = 0.0;
    std::ofstream fCsvFile;
};

#endif
