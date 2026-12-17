#include "CollectorPlayerState.h"
#include "Inventory.h"

ACollectorPlayerState::ACollectorPlayerState()
{
	Inventory = CreateDefaultSubobject<UInventory>(TEXT("Inventory"));
}
