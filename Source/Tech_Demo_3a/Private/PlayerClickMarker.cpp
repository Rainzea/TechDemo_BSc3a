#include "PlayerClickMarker.h"
#include "UObject/ConstructorHelpers.h"
#include "NiagaraSystem.h"
#include "NiagaraFunctionLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "Perception/AIPerceptionStimuliSourceComponent.h"
#include "Perception/AISense_Sight.h"
#include "Perception/AISense_Hearing.h" // Not needed yet?
#include "Tech_Demo_3aPlayerController.h"


// Sets default values
APlayerClickMarker::APlayerClickMarker()
{
	static ConstructorHelpers::FObjectFinder<UNiagaraSystem> FXCursorAsset(TEXT("/Game/TopDown/Cursor/FX_Cursor_Success.FX_Cursor_Success"));
	if (FXCursorAsset.Succeeded())
	{
		FXCursor = FXCursorAsset.Object;
	}
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Attaches perception stimuli source component to allow detection (for footprints).
	StimuliSource = CreateDefaultSubobject<UAIPerceptionStimuliSourceComponent>(TEXT("StimuliSource"));

	// Reigsters click marker to be sensed by AI Sight.
	StimuliSource->RegisterForSense(TSubclassOf<UAISense_Sight>());
	
	// Registers click marker with global AI Perception.
	StimuliSource->RegisterWithPerceptionSystem();
}

// Called when the game starts or when spawned
void APlayerClickMarker::BeginPlay()
{
	Super::BeginPlay();

	// Cast to access player controller/#.
	if (ATech_Demo_3aPlayerController* MyPC = Cast<ATech_Demo_3aPlayerController>(UGameplayStatics::GetPlayerController(GetWorld(), 0)))
	{

		MyPC->OnDestinationClicked.AddDynamic(this, &APlayerClickMarker::SpawnDestinationVFX);
		// FVector TargetLocation = MyPC->GetCachedDestination();
		// UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, FXCursor, TargetLocation, FRotator::ZeroRotator, FVector(1.f, 1.f, 1.f), true, true, ENCPoolMethod::None, true);
	}
	else
	{
		GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Red, TEXT("2. ERROR: PlayerController Cast FAILED"));
	}
}

// Spawns Niagara system at cached/clicked location.
void APlayerClickMarker::SpawnDestinationVFX(FVector CachedLocation)
{

	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow, TEXT("Click registered by PlayerClickMarker."));
	if (FXCursor)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, FXCursor, CachedLocation, FRotator::ZeroRotator, FVector(1.f, 1.f, 1.f), true, true, ENCPoolMethod::None, true);
	}
}

// Called every frame
void APlayerClickMarker::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

