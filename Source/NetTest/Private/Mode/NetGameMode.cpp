// Fill out your copyright notice in the Description page of Project Settings.


#include "Mode/NetGameMode.h"
#include "State/NetGameState.h"
#include "State/NetPlayerState.h"
#include "GameFramework/PlayerController.h"

ANetGameMode::ANetGameMode()
{
	PrimaryActorTick.bCanEverTick = true;
	// 여기서 만든 State 클래스들을 기본값으로 설정
	GameStateClass = ANetGameState::StaticClass();
	PlayerStateClass = ANetPlayerState::StaticClass();
}

void ANetGameMode::BeginPlay()
{
	Super::BeginPlay();
	// 1초마다 시간 감소 함수 호출
	GetWorld()->GetTimerManager().SetTimer(GameTimerHandle, this, &ANetGameMode::UpdateGameTime, 1.0f, true);
}

void ANetGameMode::UpdateGameTime()
{
	ANetGameState* MyGameState = GetGameState<ANetGameState>();
	if (MyGameState && bIsGameActive)
	{
		if (MyGameState->RemainingTime > 0)
		{
			MyGameState->RemainingTime--;
		}
		else
		{
			EndGame();
		}
	}
}

void ANetGameMode::EndGame()
{
	bIsGameActive = false;
	GetWorld()->GetTimerManager().ClearTimer(GameTimerHandle);

	// 승패 판정 로직
	// 모든 플레이어 컨트롤러를 순회하며 결과 UI 표시 (RPC 호출 필요)
	// 간단한 예시: 콘솔 로그 출력 (실제 UI 처리는 PlayerController에서 ClientRPC로 구현)
	for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
	{
		APlayerController* PC = It->Get();
		if (PC)
		{
			// 여기서 PC->ClientShowResultUI(bIsWinner) 같은 함수를 호출
			PC->GameHasEnded(nullptr, false);
		}
	}
}





