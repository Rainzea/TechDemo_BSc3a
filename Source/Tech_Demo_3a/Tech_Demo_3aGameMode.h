// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "Tech_Demo_3aGameMode.generated.h"

/**
 *  Simple Game Mode for a top-down perspective game
 *  Sets the default gameplay framework classes
 *  Check the Blueprint derived class for the set values
 */
UCLASS(abstract)
class ATech_Demo_3aGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:

	/** Constructor */
	ATech_Demo_3aGameMode();
};



