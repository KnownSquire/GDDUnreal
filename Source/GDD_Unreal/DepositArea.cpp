#include "DepositArea.h"
#include "CollectibleActor.h"
#include "CollectorCharacter.h"
#include "Inventory.h"
#include "Components/BoxComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/Engine.h"

ADepositArea::ADepositArea()
{
	Box = CreateDefaultSubobject<UBoxComponent>(TEXT("Box"));
	Box->SetBoxExtent(FVector(200.f, 200.f, 150.f));
	Box->SetCollisionProfileName(TEXT("OverlapOnlyPawn"));
	RootComponent = Box;
}

void ADepositArea::BeginPlay()
{
	Super::BeginPlay();

	TArray<AActor*> Found;
	UGameplayStatics::GetAllActorsOfClass(this, ACollectibleActor::StaticClass(), Found);
	RequiredCount = Found.Num();

	Box->OnComponentBeginOverlap.AddUniqueDynamic(this, &ADepositArea::OnOverlap);
}

void ADepositArea::OnOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{
	const ACollectorCharacter* Character = Cast<ACollectorCharacter>(OtherActor);
	UInventory* Inventory = Character ? Character->GetInventory() : nullptr;

	if (Inventory && RequiredCount > 0 && Inventory->GetNumItems() >= RequiredCount)
	{
		Inventory->RemoveAll();

		const FString Message = TEXT("You deposited all the collectibles!");
		UE_LOG(LogTemp, Log, TEXT("%s"), *Message);
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, Message);
		}
	}
}
