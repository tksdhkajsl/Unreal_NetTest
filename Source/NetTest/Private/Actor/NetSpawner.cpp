// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor/NetSpawner.h"
#include "NavigationSystem.h"

// Sets default values
ANetSpawner::ANetSpawner()
{
	bReplicates = true; // 서버에서 생성하면 클라이언트에도 보여야 함
}

// Called when the game starts or when spawned
void ANetSpawner::BeginPlay()
{
	Super::BeginPlay();
	
	// 서버에서만 스폰 타이머 실행
	if (HasAuthority())
	{
		GetWorld()->GetTimerManager().SetTimer(SpawnTimerHandle, this, &ANetSpawner::SpawnPickup, 3.0f, true);
	}
}

void ANetSpawner::SpawnPickup()
{
	if (!PickupClass) return;

	// 네비게이션 시스템을 이용해 랜덤 위치 찾기
	if (UNavigationSystemV1* NavSystem = FNavigationSystem::GetCurrent<UNavigationSystemV1>(this))
	{
		FNavLocation RandomLocation;
		// 0,0,0 기준 반경 2000 내의 랜덤 위치 (맵 크기에 따라 조절 필요)
		if (NavSystem->GetRandomPointInNavigableRadius(FVector::ZeroVector, 2000.0f, RandomLocation))
		{
			GetWorld()->SpawnActor<AActor>(PickupClass, RandomLocation.Location + FVector(0, 0, 50), FRotator::ZeroRotator);
		}
	}

}


