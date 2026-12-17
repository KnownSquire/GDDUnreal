#include "LightSwitch.h"
#include "GameStateSubsystem.h"
#include "Components/StaticMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/SphereComponent.h"
#include "GameFramework/Pawn.h"

ALightSwitch::ALightSwitch()
{
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	RootComponent = Mesh;

	Light = CreateDefaultSubobject<UPointLightComponent>(TEXT("Light"));
	Light->SetupAttachment(RootComponent);
	Light->SetRelativeLocation(FVector(0.f, 0.f, 150.f));
	Light->SetIntensity(8000.f);

	Collider = CreateDefaultSubobject<USphereComponent>(TEXT("Collider"));
	Collider->SetupAttachment(RootComponent);
	Collider->InitSphereRadius(200.f);
	Collider->SetCollisionProfileName(TEXT("OverlapOnlyPawn"));
}

void ALightSwitch::BeginPlay()
{
	Super::BeginPlay();

	Light->SetVisibility(bIsOn);
	Collider->OnComponentBeginOverlap.AddUniqueDynamic(this, &ALightSwitch::OnOverlap);

	if (UGameStateSubsystem* State = GetWorld()->GetSubsystem<UGameStateSubsystem>())
	{
		State->AddLight(this);
	}
}

void ALightSwitch::SetLight(bool bNewOn)
{
	if (bIsOn == bNewOn)
	{
		return;
	}
	bIsOn = bNewOn;
	Light->SetVisibility(bIsOn);
	OnLightChanged.Broadcast(bIsOn);
}

void ALightSwitch::OnOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{
	const APawn* Pawn = Cast<APawn>(OtherActor);

	// Only the player's capsule toggles the light, so enemies can't
	if (Pawn && Pawn->IsPlayerControlled() && OtherComp == Pawn->GetRootComponent())
	{
		SetLight(!bIsOn);
	}
}
