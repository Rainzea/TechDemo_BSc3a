// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTask_FindRandomPatrol.h"
#include "AIController.h"
#include "GuardCharacter.h"
#include "GuardAIController.h"
#include "NavigationSystem.h"
#include "BehaviorTree/BlackboardComponent.h"

UBTTask_FindRandomPatrol::UBTTask_FindRandomPatrol()
{
	NodeName = TEXT("FindRandomPatrol");
	// Restricts picker to Vector keys only
	BlackboardKey.AddVectorFilter(this, GET_MEMBER_NAME_CHECKED(UBTTask_FindRandomPatrol, BlackboardKey));

}

EBTNodeResult::Type UBTTask_FindRandomPatrol::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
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

	GuardChar->UpdateWalkSpeed(PatrolSpeed);

	UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();
	if (!BB)
	{
		return EBTNodeResult::Failed;
	}

	FVector Origin = GuardChar->GetActorLocation();
	FNavLocation RandomPoint;
	UNavigationSystemV1* NavSys = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld());
	
	if (NavSys && NavSys->GetRandomReachablePointInRadius(Origin, PatrolRadius, RandomPoint))
	{
		BB->SetValueAsVector(GetSelectedBlackboardKey(), RandomPoint.Location);

	}
	else
	{
		BB->SetValueAsVector(GetSelectedBlackboardKey(), Origin);
	}

	return EBTNodeResult::Succeeded;
}