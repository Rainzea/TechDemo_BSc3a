// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "Perception/AISenseConfig_Sight.h"
#include "Perception/AIPerceptionTypes.h"
#include "GuardAIController.generated.h"

/**
 * 
 */
UCLASS()
class TECH_DEMO_3A_API AGuardAIController : public AAIController
{
	GENERATED_BODY()

public:
	AGuardAIController();

	//UFUNCTION()
	//void OverlapBegin(class UPrimitiveComponent* OverlappedComp, class AActor* OtherActor, class UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	//UFUNCTION()
	//void OverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);


protected:
	virtual void OnPossess(APawn* InPawn) override;

	UPROPERTY(EditDefaultsOnly, Category = "AI")
	TObjectPtr<UBehaviorTree> BehaviorTreeAsset;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI")
	TObjectPtr<UAIPerceptionComponent> AIPerceptionComp;

	UPROPERTY()
	TObjectPtr<UAISenseConfig_Sight> SightConfig;

	UPROPERTY(EditDefaultsOnly, Category = "AI")
	float LineOfSightTimerDuration = 4.0f;

	// Max value on suspicion gauge.
	UPROPERTY(VisibleAnywhere, Category = "Guard Stats")
	float SuspicionMax = 100.0f;

	// Current value on suspicion gauge, zero by default.
	UPROPERTY(VisibleAnywhere, Category = "Guard Stats")
	float SuspicionCurrent = 0.0f;

private:
	FTimerHandle GuardTimerHandle;

	UFUNCTION()
	void OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus);

	void StartGuardTimer();
	
};
