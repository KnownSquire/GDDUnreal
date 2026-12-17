#pragma once

#include "CoreMinimal.h"
#include "GDD_UnrealCharacter.h"
#include "GameFramework/Character.h"
#include "CollectorCharacter.generated.h"

class UInventory;

UCLASS()
class ACollectorCharacter : public AGDD_UnrealCharacter
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintPure, Category = "Inventory")
	UInventory* GetInventory() const;

	virtual void PossessedBy(AController* NewController) override;

private:
	UFUNCTION()
	void HandleInventoryChanged(int32 Count);
};
