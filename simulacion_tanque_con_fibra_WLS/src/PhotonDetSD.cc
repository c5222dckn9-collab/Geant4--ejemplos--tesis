#include "PhotonDetSD.hh"

#include "G4OpticalPhoton.hh"
#include "G4Step.hh"
#include "G4SystemOfUnits.hh"
#include "G4Track.hh"
#include "G4VTouchable.hh"
#include "Randomize.hh"

PhotonDetSD::PhotonDetSD(const G4String& name) : G4VSensitiveDetector(name)
{}

void PhotonDetSD::Initialize(G4HCofThisEvent*)
{
  fHitsLeft  = 0;
  fHitsRight = 0;
}

G4bool PhotonDetSD::ProcessHits(G4Step* step, G4TouchableHistory*)
{
  G4Track* track = step->GetTrack();

  if (track->GetDefinition() != G4OpticalPhoton::OpticalPhotonDefinition()) {
    return false;
  }

  // Eficiencia cuántica (PDE) del SiPM (~42% en el verde-azul)
  G4double pde = 0.42;
  if (G4UniformRand() <= pde) {
    G4int copyNo = step->GetPreStepPoint()->GetTouchableHandle()->GetCopyNumber();
    if (copyNo == 0) {
      fHitsLeft++;
    } else if (copyNo == 1) {
      fHitsRight++;
    }
  }

  track->SetTrackStatus(fStopAndKill);
  return true;
}
