// Fill out your copyright notice in the Description page of Project Settings.


#include "GuardAIController.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "TimerManager.h"

AGuardAIController::AGuardAIController()
{
	AIPerceptionComp = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("AIPerceptionComp"));
	SetPerceptionComponent(*AIPerceptionComp);

	SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SightConfig"));
	SightConfig->SightRadius = 1000.0f;
	SightConfig->LoseSightRadius = 1000.0f;
	SightConfig->PeripheralVisionAngleDegrees = 90.0f;
	// Allows guard to sense/detect all characters.
	SightConfig->DetectionByAffiliation.bDetectEnemies = true;
	SightConfig->DetectionByAffiliation.bDetectFriendlies = true;
	SightConfig->DetectionByAffiliation.bDetectNeutrals = true;

	AIPerceptionComp->ConfigureSense(*SightConfig);
	AIPerceptionComp->SetDominantSense(SightConfig->GetSenseImplementation());

}

// void AGuardAIController::BeginPlay()
//{
	//Sphere->OnComponentBeginOverlap.AddDynamic(this, &AGuardAIController::OverlapBegin);
	//Sphere->OnComponentEndOverlap.AddDynamic(this, &AGuardAIController::OverlapEnd);
//}

void AGuardAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	if (AIPerceptionComp)
	{
		AIPerceptionComp->OnTargetPerceptionUpdated.AddDynamic(this, &AGuardAIController::OnTargetPerceptionUpdated);

	}

	if (BehaviorTreeAsset)
	{
		RunBehaviorTree(BehaviorTreeAsset);
	}
}

void AGuardAIController::OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{
	// Does nothing if what is perceived on update is not an actor, OR is an actor without the Player tag.
	if (!Actor || !Actor->ActorHasTag(FName("Player")))
	{
		return;
	}

	UBlackboardComponent* BB = GetBlackboardComponent();
	if (!BB)
	{
		return;
	}

	if (Stimulus.WasSuccessfullySensed())
	{
		if (SuspicionCurrent < 100)
		{
			SuspicionCurrent = SuspicionCurrent + 10.0f;
			if (GEngine)
			{
				GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Purple, FString::Printf(TEXT("hello %f"), SuspicionCurrent));
			}
		}
		if (SuspicionCurrent >= 50.0f)
		{
			GetWorldTimerManager().ClearTimer(GuardTimerHandle); // Stops guard timer.
			BB->SetValueAsObject(FName("EnemyActor"), Actor);
			BB->SetValueAsBool(FName("HasLineOfSight"), true); //Sets HasLineOfSight True when player stimulus spotted.
		}
	}
	else
	{
		GetWorldTimerManager().SetTimer(
		GuardTimerHandle,
		this,
		&AGuardAIController::StartGuardTimer,
		LineOfSightTimerDuration,
		false
		);
	}
}

void AGuardAIController::StartGuardTimer()
{
	if (UBlackboardComponent* BB = GetBlackboardComponent())
	{
		BB->SetValueAsBool(FName("HasLineOfSight"), false);
		BB->SetValueAsObject(FName("EnemyActor"), nullptr);
	}
}