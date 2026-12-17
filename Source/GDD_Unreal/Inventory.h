#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "CollectibleData.h"
#include "Inventory.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnInventoryChanged, int32, Count);

UCLASS(BlueprintType)
class UInventory : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintAssignable, Category = "Inventory")
	FOnInventoryChanged OnInventoryChanged;

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void AddItem(const FCollectibleData& Item);

	// Returns false if the index is out of range
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool GetItem(int32 Index, FCollectibleData& OutItem) const;

	UFUNCTION(BlueprintPure, Category = "Inventory")
	int32 GetNumItems() const { return Items.Num(); }

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void RemoveAll();

private:
	UPROPERTY(VisibleAnywhere, Category = "Inventory")
	TArray<FCollectibleData> Items;
};
