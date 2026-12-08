#include "RunAction.hh"

#include "G4Run.hh"
#include "G4ios.hh"
#include <fstream>

void RunAction::BeginOfRunAction(const G4Run* run)
{
  fTotalLeft  = 0;
  fTotalRight = 0;

  if (IsMaster()) {
    bool isFirstRun = (run->GetRunID() == 0);
    if (isFirstRun) {
      fCsvFile.open("resultados_wls.csv", std::ios::out);
      fCsvFile << "Theta_deg,EventID,Fotones_Izquierda,Fotones_Derecha,Fotones_Total\n";
    } else {
      fCsvFile.open("resultados_wls.csv", std::ios::app);
    }
  }
}

void RunAction::AddEventHits(G4double thetaDeg, G4int eventID, G4int leftHits, G4int rightHits)
{
  fCurrentTheta = thetaDeg;
  fTotalLeft  += leftHits;
  fTotalRight += rightHits;
  if (fCsvFile.is_open()) {
    fCsvFile << thetaDeg << "," << eventID << "," << leftHits << "," << rightHits << "," << (leftHits + rightHits) << "\n";
  }
}

void RunAction::EndOfRunAction(const G4Run* run)
{
  G4int nEvents = run->GetNumberOfEvent();
  if (fCsvFile.is_open()) {
    fCsvFile.close();
  }

  G4double promedio = (nEvents > 0) ? static_cast<G4double>(fTotalLeft + fTotalRight) / nEvents : 0.0;

  G4cout << "-------------------------------------------------------" << G4endl;
  G4cout << " ANGULO THETA = " << fCurrentTheta << " deg (" << nEvents << " eventos)" << G4endl;
  G4cout << "  Izquierda (ID 0): " << fTotalLeft
         << " | Derecha (ID 1): " << fTotalRight
         << " | Total: " << (fTotalLeft + fTotalRight)
         << " | Promedio/muon: " << promedio << G4endl;
  G4cout << "-------------------------------------------------------" << G4endl;
}
