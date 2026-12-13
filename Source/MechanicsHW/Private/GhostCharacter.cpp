#include "GhostCharacter.h"
#include "GhostAIController.h"
// Sets default values
AGhostCharacter::AGhostCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	AIControllerClass = AGhostAIController::StaticClass();

    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

}

void AGhostCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}

void AGhostCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AGhostCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

