#include "EnemyPawn.h"
#include "GameStateSubsystem.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"

AEnemyPawn::AEnemyPawn()
{
	PrimaryActorTick.bCanEverTick = true;

	Capsule = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Capsule"));
	Capsule->InitCapsuleSize(40.f, 90.f);
	Capsule->SetCollisionProfileName(TEXT("Pawn"));
	RootComponent = Capsule;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(RootComponent);
	Mesh->SetCollisionProfileName(TEXT("NoCollision"));
}

void AEnemyPawn::BeginPlay()
{
	Super::BeginPlay();

	if (UGameStateSubsystem* State = GetWorld()->GetSubsystem<UGameStateSubsystem>())
	{
		State->AddEnemy(this);
	}
}

void AEnemyPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	UGameStateSubsystem* State = GetWorld()->GetSubsystem<UGameStateSubsystem>();
	const APawn* Player = State ? State->GetPlayer() : nullptr;
	if (!Player || !CanSee(Player))
	{
		return;
	}

	FVector ToPlayer = Player->GetActorLocation() - GetActorLocation();
	ToPlayer.Z = 0.f;

	// Turn toward the player
	const FRotator Target(0.f, ToPlayer.Rotation().Yaw, 0.f);
	SetActorRotation(FMath::RInterpConstantTo(GetActorRotation(), Target, DeltaTime, TurnSpeed));

	const float Remaining = ToPlayer.Size() - StopDistance;
	if (Remaining > 0.f && IsFacingAway(Player))
	{
		MoveToward(ToPlayer.GetSafeNormal(), FMath::Min(MoveSpeed * DeltaTime, Remaining));
	}
}

bool AEnemyPawn::CanSee(const APawn* Player) const
{
	if (FVector::Dist(GetActorLocation(), Player->GetActorLocation()) > SightDistance)
	{
		return false;
	}

	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	FHitResult Hit;
	const FVector Eyes = GetActorLocation() + FVector(0.f, 0.f, 50.f);
	const bool bHit = GetWorld()->LineTraceSingleByChannel(
		Hit, Eyes, Player->GetActorLocation(), ECC_Visibility, Params);

	return !bHit || Hit.GetActor() == Player;
}

bool AEnemyPawn::IsFacingAway(const APawn* Player) const
{
	const FVector View = Player->GetViewRotation().Vector().GetSafeNormal2D();
	const FVector ToEnemy = (GetActorLocation() - Player->GetActorLocation()).GetSafeNormal2D();

	return FVector::DotProduct(View, ToEnemy) < FMath::Cos(FMath::DegreesToRadians(LookHalfAngle));
}

void AEnemyPawn::MoveToward(const FVector& Direction, float Distance)
{
	FVector NewLocation = GetActorLocation() + Direction * Distance;

	// Follow the ground so hills don't stop the enemy
	FHitResult Ground;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	if (GetWorld()->LineTraceSingleByObjectType(Ground,
		NewLocation + FVector(0.f, 0.f, 100.f), NewLocation - FVector(0.f, 0.f, 500.f),
		FCollisionObjectQueryParams(ECC_WorldStatic), Params))
	{
		NewLocation.Z = Ground.ImpactPoint.Z + Capsule->GetScaledCapsuleHalfHeight() + 2.f;
	}

	SetActorLocation(NewLocation, true);
}
