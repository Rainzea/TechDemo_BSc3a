// Fill out your copyright notice in the Description page of Project Settings.


#include "GuardCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"

// Sets default values
AGuardCharacter::AGuardCharacter()
{
	// Use controller rotation yaw.
	bUseControllerRotationYaw = true;


	// Max walk speed & default patrol speed set.
	if (GetCharacterMovement())
	{
		GetCharacterMovement()->MaxWalkSpeed = 125.0f;
	}
}

// Called when the game starts or when spawned
void AGuardCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AGuardCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AGuardCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

// Update walk speed value functionality.
void AGuardCharacter::UpdateWalkSpeed(float NewWalkSpeed)
{
	if (GetCharacterMovement())
	{
		GetCharacterMovement()->MaxWalkSpeed = NewWalkSpeed;
	}
}
