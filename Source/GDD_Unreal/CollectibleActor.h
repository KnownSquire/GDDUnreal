#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CollectibleData.h"
#include "CollectibleActor.generated.h"

class USphereComponent;
class UStaticMeshComponent;

// View: what the player sees and touches
UCLASS()
class ACollectibleActor : public AActor
{
	GENERATED_BODY()

public:
	ACollectibleActor();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Collectible")
	TObjectPtr<USphereComponent> Collider;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Collectible")
	TObjectPtr<UStaticMeshComponent> Mesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Collectible")
	FCollectibleData Data;

private:
	UFUNCTION()
	void OnOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
		bool bFromSweep, const FHitResult& SweepResult);
};
