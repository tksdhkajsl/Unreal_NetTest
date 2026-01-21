// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "NetGameMode.generated.h"

/**
 * 
 */
UCLASS()
class NETTEST_API ANetGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ANetGameMode();

	
	virtual void Tick(float DeltaTime) override;

	// 플레이어가 접속(Login)에 성공했을 때 호출되는 함수
	virtual void PostLogin(APlayerController* NewPlayer) override;

protected:
	virtual void BeginPlay() override;

	// 1초마다 실행될 타이머 함수
	void UpdateGameTime();

	// 게임 종료 처리
	void EndGame();

	FTimerHandle GameTimerHandle;
	bool bIsGameActive = false;
};
