#ifndef PhotonDetSD_h
#define PhotonDetSD_h 1

#include "G4VSensitiveDetector.hh"
#include "globals.hh"

class G4Step;
class G4HCofThisEvent;

class PhotonDetSD : public G4VSensitiveDetector
{
  public:
    PhotonDetSD(const G4String& name);
    ~PhotonDetSD() override = default;

    void Initialize(G4HCofThisEvent* hitCollection) override;
    G4bool ProcessHits(G4Step* step, G4TouchableHistory* history) override;

    G4int GetHitsLeft() const { return fHitsLeft; }
    G4int GetHitsRight() const { return fHitsRight; }

  private:
    G4int fHitsLeft  = 0;
    G4int fHitsRight = 0;
};

#endif
