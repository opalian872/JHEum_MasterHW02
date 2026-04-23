// Fill out your copyright notice in the Description page of Project Settings.


#include "MyInventory.h"

// Sets default values
AMyInventory::AMyInventory()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AMyInventory::BeginPlay()
{
	Super::BeginPlay();
	Inventory.Emplace(TEXT("Dragon Sword"));
	Inventory.Emplace(TEXT("Excalibur"));
	Inventory.Emplace(TEXT("Kite Shield"));
	Inventory.Emplace(TEXT("Health Potion"));
	ItemDatabase.Emplace(
		TEXT("Dragon Sword"),
		TEXT("A sword said to be forged from a dragon's fang. Its blade burns with a faint crimson glow.")
	);

	ItemDatabase.Emplace(
		TEXT("Excalibur"),
		TEXT("The legendary holy sword of kings. A radiant blade that shines brighter in the hands of the worthy.")
	);

	ItemDatabase.Emplace(
		TEXT("Kite Shield"),
		TEXT("A sturdy shield favored by frontline knights. Wide enough to cover the body and reliable in any battle.")
	);

	ItemDatabase.Emplace(
		TEXT("Health Potion"),
		TEXT("A small vial filled with red restorative liquid. Drinking it recovers lost vitality almost instantly.")
	);
	RequiredTitle.Emplace(TEXT("Dragon Sword"), TEXT("Dragoon"));
	RequiredTitle.Emplace(TEXT("Excalibur"), TEXT("King"));
	RequiredTitle.Emplace(TEXT("Kite Shield"), TEXT("Knight"));
	Title.Emplace(TEXT("King"));
	Title.Emplace(TEXT("Knight"));
	UseAllItems();
	UseAllItems();
}

// Called every frame
void AMyInventory::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

const FString* AMyInventory::FindDescription(const FString& Item)
{
	return ItemDatabase.Find(Item);	
}

void AMyInventory::AcquireTitle(const FString& NewTitle)
{
	Title.Add(NewTitle);
}

void AMyInventory::UseItem(const FString& Item)
{
	if (!RequiredTitle.Contains(Item)) {
		UE_LOG(LogTemp, Warning, TEXT("Used %s !"), *Item);
		Inventory.RemoveSingle(Item);
		return;
	}
	const FString* FindTitle = RequiredTitle.Find(Item);
	if (!Title.Contains(*FindTitle)) {
		UE_LOG(LogTemp, Warning, TEXT("Could Not Use %s ! You are not worthy."), *Item);
		return;
	}
	UE_LOG(LogTemp, Warning, TEXT("Used %s !"), *Item);
	Inventory.RemoveSingle(Item);
	return;
}

void AMyInventory::UseAllItems()
{
	if (Inventory.IsEmpty()) {
		UE_LOG(LogTemp, Warning, TEXT("Inventory is Empty!"));
	}
	TArray<FString> InventoryForUse = Inventory;
	for (const auto& Item : InventoryForUse)
	{		
		UE_LOG(LogTemp, Warning, TEXT("%s"), *Item);
		const FString* Description = FindDescription(Item);
		if(Description)	UE_LOG(LogTemp, Warning, TEXT("%s"), **Description);
		UseItem(Item);
	}
}


