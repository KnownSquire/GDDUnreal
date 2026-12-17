#include "CollectorCharacter.h"
#include "CollectorPlayerState.h"
#include "Inventory.h"
#include "Engine/Engine.h"

UInventory* ACollectorCharacter::GetInventory() const
{
	const ACollectorPlayerState* State = GetPlayerState<ACollectorPlayerState>();
	return State ? State->GetInventory() : nullptr;
}

void ACollectorCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	// The PlayerState is available once the character is possessed
	if (UInventory* Inventory = GetInventory())
	{
		Inventory->OnInventoryChanged.AddUniqueDynamic(this, &ACollectorCharacter::HandleInventoryChanged);
	}
}

void ACollectorCharacter::HandleInventoryChanged(int32 Count)
{
	const FString Message = FString::Printf(TEXT("Collectibles held: %d"), Count);
	UE_LOG(LogTemp, Log, TEXT("%s"), *Message);
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Yellow, Message);
	}
}
