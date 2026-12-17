#include "CollectibleActor.h"
#include "CollectorCharacter.h"
#include "Inventory.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"

ACollectibleActor::ACollectibleActor()
{
	Collider = CreateDefaultSubobject<USphereComponent>(TEXT("Collider"));
	Collider->InitSphereRadius(80.f);
	Collider->SetCollisionProfileName(TEXT("OverlapOnlyPawn"));
	RootComponent = Collider;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(RootComponent);
	Mesh->SetCollisionProfileName(TEXT("NoCollision"));
}

void ACollectibleActor::BeginPlay()
{
	Super::BeginPlay();
	Collider->OnComponentBeginOverlap.AddUniqueDynamic(this, &ACollectibleActor::OnOverlap);
}

void ACollectibleActor::OnOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{
	const ACollectorCharacter* Character = Cast<ACollectorCharacter>(OtherActor);
	UInventory* Inventory = Character ? Character->GetInventory() : nullptr;

	// IsActorBeingDestroyed prevents collecting the same item twice
	if (Inventory && !IsActorBeingDestroyed())
	{
		Inventory->AddItem(Data);
		Destroy(); // also destroys the mesh and collider
	}
}
