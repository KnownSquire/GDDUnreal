#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "GameStateSubsystem.generated.h"

class ALightSwitch;
class AEnemyPawn;

// Singleton: Unreal creates exactly one of these per game world
UCLASS()
class UGameStateSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Game State")
	void AddLight(ALightSwitch* Light);

	UFUNCTION(BlueprintCallable, Category = "Game State")
	void AddEnemy(AEnemyPawn* Enemy);

	// Return nullptr if the index is out of range
	UFUNCTION(BlueprintPure, Category = "Game State")
	ALightSwitch* GetLight(int32 Index) const;

	UFUNCTION(BlueprintPure, Category = "Game State")
	AEnemyPawn* GetEnemy(int32 Index) const;

	UFUNCTION(BlueprintCallable, Category = "Game State")
	APawn* GetPlayer();

	UFUNCTION(BlueprintCallable, Category = "Game State")
	void SetAllLights(bool bOn);

	UFUNCTION(BlueprintPure, Category = "Game State")
	bool AreAllLights(bool bOn) const;

	UFUNCTION(BlueprintCallable, Category = "Game State")
	void RemoveAllEnemies();

private:
	UFUNCTION()
	void HandleLightChanged(bool bIsOn);

	UPROPERTY()
	TArray<TObjectPtr<ALightSwitch>> Lights;

	UPROPERTY()
	TArray<TObjectPtr<AEnemyPawn>> Enemies;

	UPROPERTY()
	TObjectPtr<APawn> Player;
};
