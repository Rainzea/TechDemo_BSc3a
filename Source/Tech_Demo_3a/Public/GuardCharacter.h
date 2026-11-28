// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GuardCharacter.generated.h"

UCLASS()
class TECH_DEMO_3A_API AGuardCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AGuardCharacter();

	// Updates walk speed when flitting through behaviour tree nodes.
	UFUNCTION(BluePrintCallable, Category = "AI")
	void UpdateWalkSpeed(float NewWalkSpeed);

	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	// Max value on suspicion gauge.
	UPROPERTY(VisibleAnywhere, Category = "Guard Stats")
	float SuspicionMax = 100.0f;

	// Current value on suspicion gauge, zero by default.
	UPROPERTY(VisibleAnywhere, Category = "Guard Stats")
	float SuspicionCurrent = 0.0f;

};
