#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "CollectorPlayerState.generated.h"

class UInventory;

UCLASS()
class ACollectorPlayerState : public APlayerState
{
	GENERATED_BODY()

public:
	ACollectorPlayerState();

	UFUNCTION(BlueprintPure, Category = "Inventory")
	UInventory* GetInventory() const { return Inventory; }

private:
	UPROPERTY(VisibleAnywhere, Category = "Inventory")
	TObjectPtr<UInventory> Inventory;
};
