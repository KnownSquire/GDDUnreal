#pragma once

#include "CoreMinimal.h"
#include "CollectibleData.generated.h"

// Model: the data for one collectible
USTRUCT(BlueprintType)
struct FCollectibleData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Collectible")
	FName Type = TEXT("Relic");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Collectible")
	int32 Value = 1;

	// Give each placed collectible a unique id
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Collectible")
	int32 Id = 0;
};
