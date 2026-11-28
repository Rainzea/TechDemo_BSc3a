// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTask_PursuePlayer.h"
#include "AIController.h"
#include "GuardAIController.h"
#include "GuardCharacter.h"

UBTTask_PursuePlayer::UBTTask_PursuePlayer()
{
	NodeName = TEXT("Pursuit Speed");
}

// Pursue player behaviour tree node execution outome.
EBTNodeResult::Type UBTTask_PursuePlayer::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* AIController = OwnerComp.GetAIOwner();
	if (!AIController)
	{
		return EBTNodeResult::Failed;
	}

	AGuardCharacter* GuardChar = Cast<AGuardCharacter>(AIController->GetPawn());
	if (!GuardChar)
	{
		return EBTNodeResult::Failed;
	}

	GuardChar->UpdateWalkSpeed(PursuitSpeed);
	return EBTNodeResult::Succeeded;
}