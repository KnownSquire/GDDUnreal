#include "GameStateSubsystem.h"
#include "LightSwitch.h"
#include "EnemyPawn.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/Engine.h"

void UGameStateSubsystem::AddLight(ALightSwitch* Light)
{
	if (Light)
	{
		Lights.AddUnique(Light);
		Light->OnLightChanged.AddUniqueDynamic(this, &UGameStateSubsystem::HandleLightChanged);
	}
}

void UGameStateSubsystem::AddEnemy(AEnemyPawn* Enemy)
{
	if (Enemy)
	{
		Enemies.AddUnique(Enemy);
	}
}

ALightSwitch* UGameStateSubsystem::GetLight(int32 Index) const
{
	return Lights.IsValidIndex(Index) ? Lights[Index].Get() : nullptr;
}

AEnemyPawn* UGameStateSubsystem::GetEnemy(int32 Index) const
{
	return Enemies.IsValidIndex(Index) ? Enemies[Index].Get() : nullptr;
}

APawn* UGameStateSubsystem::GetPlayer()
{
	if (!IsValid(Player))
	{
		Player = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
	}
	return Player;
}

void UGameStateSubsystem::SetAllLights(bool bOn)
{
	for (ALightSwitch* Light : Lights)
	{
		if (IsValid(Light))
		{
			Light->SetLight(bOn);
		}
	}
}

bool UGameStateSubsystem::AreAllLights(bool bOn) const
{
	for (const ALightSwitch* Light : Lights)
	{
		if (IsValid(Light) && Light->IsOn() != bOn)
		{
			return false;
		}
	}
	return Lights.Num() > 0;
}

void UGameStateSubsystem::RemoveAllEnemies()
{
	for (AEnemyPawn* Enemy : Enemies)
	{
		if (IsValid(Enemy))
		{
			Enemy->Destroy();
		}
	}
	Enemies.Empty();
}

void UGameStateSubsystem::HandleLightChanged(bool bIsOn)
{
	if (bIsOn && AreAllLights(true) && Enemies.Num() > 0)
	{
		RemoveAllEnemies();

		const FString Message = TEXT("All lights are on. The enemies have been removed!");
		UE_LOG(LogTemp, Log, TEXT("%s"), *Message);
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, Message);
		}
	}
}
