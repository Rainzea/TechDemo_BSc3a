// Fill out your copyright notice in the Description page of Project Settings.


#include "GuardPawnAIController.h"
#include "NavigationSystem.h"

void AGuardPawnAIController::BeginPlay()
{
	Super::BeginPlay();

	//GetWorldTimerManager().SetTimer(RoamTimerHandle, this, &AGuardPawnAIController::MoveToRandomPoint, 5.0f, true);
}

/*void AGuardPawnAIController::MoveToRandomPoint()
{
	APawn* ControlledPawn = GetPawn();
	if (!ControlledPawn) return;

	UNavigationSystemV1* NavSys = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld());
	if (!NavSys) return;

	FNavLocation RandomLocation;
	bool bFound = NavSys->GetRandomReachablePointInRadius(
		ControlledPawn->GetActorLocation(),
		RoamRadius,
		RandomLocation
	);

	if (bFound)
	{
		MoveToLocation(RandomLocation.Location);
	}
}*/

