#include "EventAction.hh"
#include "PhotonDetSD.hh"
#include "PrimaryGeneratorAction.hh"
#include "RunAction.hh"

#include "G4Event.hh"
#include "G4RunManager.hh"
#include "G4SDManager.hh"

EventAction::EventAction(RunAction* runAction) : fRunAction(runAction)
{}

void EventAction::EndOfEventAction(const G4Event* event)
{
  auto sdManager = G4SDManager::GetSDMpointer();
  auto sd = dynamic_cast<PhotonDetSD*>(sdManager->FindSensitiveDetector("WLS/PhotonDet", false));

  auto genAction = dynamic_cast<const PrimaryGeneratorAction*>(
    G4RunManager::GetRunManager()->GetUserPrimaryGeneratorAction());
  G4double thetaDeg = genAction ? genAction->GetThetaDeg() : 0.0;

  if (sd) {
    G4int left  = sd->GetHitsLeft();
    G4int right = sd->GetHitsRight();
    fRunAction->AddEventHits(thetaDeg, event->GetEventID(), left, right);
  }
}
