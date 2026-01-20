// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "NetSpawner.generated.h"

UCLASS()
class NETTEST_API ANetSpawner : public AActor
{
	GENERATED_BODY()
	
public:
	ANetSpawner();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, Category = "Spawning")
	TSubclassOf<class AActor> PickupClass; // 블루프린트에서 Pickup 액터 지정

	void SpawnPickup();
	FTimerHandle SpawnTimerHandle;

};
