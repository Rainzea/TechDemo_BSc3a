// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_PursuePlayer.generated.h"

/**
 * 
 */
UCLASS()
class TECH_DEMO_3A_API UBTTask_PursuePlayer : public UBTTaskNode
{
	GENERATED_BODY()

public:
	UBTTask_PursuePlayer();

	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

protected:
	UPROPERTY(EditAnywhere, Category = "AI")
	float PursuitSpeed = 300.0f;
};
