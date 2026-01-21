// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "NetPickup.generated.h"

class USphereComponent;
class UStaticMeshComponent;

UCLASS()
class NETTEST_API ANetPickup : public AActor
{
	GENERATED_BODY()
	
public:
	ANetPickup();

protected:
	// 게임 시작 시 호출
	virtual void BeginPlay() override;

public:
	// 매 프레임 호출 (아이템을 회전시키기 위해 사용)
	virtual void Tick(float DeltaTime) override;

	// 충돌 감지용 컴포넌트 (루트 컴포넌트)
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Pickup")
	USphereComponent* SphereComponent;

	// 시각적 요소 (아이템 모양)
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Pickup")
	UStaticMeshComponent* MeshComponent;

protected:
	// 충돌 이벤트 처리 함수
	// 언리얼의 델리게이트 시그니처에 맞춰 UFUNCTION() 매크로 필수
	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

};
