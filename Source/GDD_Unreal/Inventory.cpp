#include "Inventory.h"

void UInventory::AddItem(const FCollectibleData& Item)
{
	Items.Add(Item);
	OnInventoryChanged.Broadcast(Items.Num());
}

bool UInventory::GetItem(int32 Index, FCollectibleData& OutItem) const
{
	if (!Items.IsValidIndex(Index))
	{
		return false;
	}
	OutItem = Items[Index];
	return true;
}

void UInventory::RemoveAll()
{
	Items.Empty();
	OnInventoryChanged.Broadcast(0);
}
