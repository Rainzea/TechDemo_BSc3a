#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PlayerClickMarker.generated.h"

class UAIPerceptionStimuliSourceComponent;
class UNiagaraSystem;

UCLASS()
class TECH_DEMO_3A_API APlayerClickMarker : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	APlayerClickMarker();

	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI")
	TObjectPtr<UAIPerceptionStimuliSourceComponent> StimuliSource;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "FX")
	TObjectPtr<UNiagaraSystem> FXCursor; // Point & click particles/niagara system thingy.


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	// Spawns niagara at cached vector location.
	UFUNCTION()
	void SpawnDestinationVFX(FVector CachedLocation);

};
