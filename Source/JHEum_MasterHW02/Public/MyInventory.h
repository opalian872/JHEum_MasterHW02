// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MyInventory.generated.h"

UCLASS()
class JHEUM_MASTERHW02_API AMyInventory : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AMyInventory();
	TArray<FString> Inventory;
	TMap<FString, FString> ItemDatabase;
	TMap<FString, FString> RequiredTitle;
	TSet<FString> Title;
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	const FString* FindDescription(const FString& Item);

	void AcquireTitle(const FString& NewTitle);

	void UseItem(const FString& Item);

	void UseAllItems();

};
