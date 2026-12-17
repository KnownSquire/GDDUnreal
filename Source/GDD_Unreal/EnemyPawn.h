#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "EnemyPawn.generated.h"

class UCapsuleComponent;
class UStaticMeshComponent;

UCLASS()
class AEnemyPawn : public APawn
{
	GENERATED_BODY()

public:
	AEnemyPawn();
	virtual void Tick(float DeltaTime) override;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Enemy")
	TObjectPtr<UCapsuleComponent> Capsule;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Enemy")
	TObjectPtr<UStaticMeshComponent> Mesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
	float MoveSpeed = 250.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
	float TurnSpeed = 180.f; // degrees per second

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
	float SightDistance = 2000.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
	float StopDistance = 150.f;

	// The player is "facing away" if the enemy is outside this angle from their view
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
	float LookHalfAngle = 60.f;

private:
	bool CanSee(const APawn* Player) const;
	bool IsFacingAway(const APawn* Player) const;
	void MoveToward(const FVector& Direction, float Distance);
};
