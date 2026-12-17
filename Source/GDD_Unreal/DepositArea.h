#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DepositArea.generated.h"

class UBoxComponent;

UCLASS()
class ADepositArea : public AActor
{
	GENERATED_BODY()

public:
	ADepositArea();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Deposit")
	TObjectPtr<UBoxComponent> Box;

private:
	// Counted from the level when play starts
	int32 RequiredCount = 0;

	UFUNCTION()
	void OnOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
		bool bFromSweep, const FHitResult& SweepResult);
};
