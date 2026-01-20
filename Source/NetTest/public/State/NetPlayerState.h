// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "NetPlayerState.generated.h"

/**
 * 
 */
UCLASS()
class NETTEST_API ANetPlayerState : public APlayerState
{
	GENERATED_BODY()
	

public:
	// 점수 변수 (Replicated)
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Score")
	int32 PlayerScore = 0;

	// 점수 추가 함수 (서버만 실행)
	void AddScore(int32 Amount);

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};
