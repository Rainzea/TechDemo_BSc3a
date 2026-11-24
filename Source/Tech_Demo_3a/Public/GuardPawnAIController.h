// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "GuardPawnAIController.generated.h"

/**
 * 
 */
UCLASS()
class TECH_DEMO_3A_API AGuardPawnAIController : public AAIController
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;

private:
/*	FTimerHandle RoamTimerHandle;

	UPROPERTY(EditDefaultsOnly, Category = "AI")
	float RoamRadius = 1000.0f;

	UFUNCTION()
	void MoveToRandomPoint();
	*/
	
};


