#include "PrimaryGeneratorAction.hh"

#include "G4Event.hh"
#include "G4GenericMessenger.hh"
#include "G4ParticleGun.hh"
#include "G4ParticleTable.hh"
#include "G4SystemOfUnits.hh"
#include <cmath>

PrimaryGeneratorAction::PrimaryGeneratorAction()
{
  fParticleGun = new G4ParticleGun(1);
  auto particle = G4ParticleTable::GetParticleTable()->FindParticle("mu-");
  fParticleGun->SetParticleDefinition(particle);
  fParticleGun->SetParticleEnergy(4.0 * GeV);

  DefineCommands();
}

PrimaryGeneratorAction::~PrimaryGeneratorAction()
{
  delete fParticleGun;
  delete fMessenger;
}

void PrimaryGeneratorAction::DefineCommands()
{
  fMessenger = new G4GenericMessenger(this, "/tesis/gun/", "Control del haz de muones");
  auto& thetaCmd = fMessenger->DeclarePropertyWithUnit("theta", "deg", fTheta,
                                                       "Angulo cenital del muon (0 = vertical, 90 = horizontal)");
  thetaCmd.SetParameterName("angle", false);
  thetaCmd.SetRange("angle>=0. && angle<=90.");
  thetaCmd.SetDefaultValue("0.");
}

G4double PrimaryGeneratorAction::GetThetaDeg() const
{
  return fTheta / deg;
}

void PrimaryGeneratorAction::GeneratePrimaries(G4Event* anEvent)
{
  // Centro del volumen de agua en coordenadas globales (waterZOffset = -50.5 + 40.6 = -9.9 cm)
  G4ThreeVector targetCenter(0., 0., -9.9 * cm);

  // Distancia radial exterior al tanque (radio tanque = 42.4 cm, semialtura = 50.9 cm -> 72 cm está fuera)
  G4double launchDist = 72.0 * cm;

  // Dirección de movimiento en el plano XZ hacia el centro del agua:
  // theta = 0°  -> dir = (0, 0, -1) (vertical hacia abajo)
  // theta = 90° -> dir = (1, 0,  0) (horizontal cruzando el tanque)
  G4ThreeVector direction(std::sin(fTheta), 0.0, -std::cos(fTheta));
  G4ThreeVector startPos = targetCenter - launchDist * direction;

  fParticleGun->SetParticlePosition(startPos);
  fParticleGun->SetParticleMomentumDirection(direction);
  fParticleGun->GeneratePrimaryVertex(anEvent);
}
