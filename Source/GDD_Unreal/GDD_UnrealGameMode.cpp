// Copyright Epic Games, Inc. All Rights Reserved.

#include "GDD_UnrealGameMode.h"
#include "CollectorPlayerState.h"

AGDD_UnrealGameMode::AGDD_UnrealGameMode()
{
	// stub
	PlayerStateClass = ACollectorPlayerState::StaticClass();
}
