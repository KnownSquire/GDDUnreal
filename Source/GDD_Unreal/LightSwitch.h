#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LightSwitch.generated.h"

class UStaticMeshComponent;
class UPointLightComponent;
class USphereComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnLightChanged, bool, bIsOn);

UCLASS()
class ALightSwitch : public AActor
{
	GENERATED_BODY()

public:
	ALightSwitch();

	UPROPERTY(BlueprintAssignable, Category = "Light")
	FOnLightChanged OnLightChanged;

	UFUNCTION(BlueprintCallable, Category = "Light")
	void SetLight(bool bNewOn);

	UFUNCTION(BlueprintPure, Category = "Light")
	bool IsOn() const { return bIsOn; }

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Light")
	TObjectPtr<UStaticMeshComponent> Mesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Light")
	TObjectPtr<UPointLightComponent> Light;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Light")
	TObjectPtr<USphereComponent> Collider;

private:
	bool bIsOn = false;

	UFUNCTION()
	void OnOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
		bool bFromSweep, const FHitResult& SweepResult);
};
