// Fill out your copyright notice in the Description page of Project Settings.


#include "Mode/NetGameMode.h"
#include "Mode/NetPlayerController.h"
#include "State/NetGameState.h"
#include "State/NetPlayerState.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"

ANetGameMode::ANetGameMode()
{
	PrimaryActorTick.bCanEverTick = true; 

	// 기본 클래스 설정
	GameStateClass = ANetGameState::StaticClass();
	PlayerStateClass = ANetPlayerState::StaticClass();
}

void ANetGameMode::BeginPlay()
{
	Super::BeginPlay();

	bIsGameActive = false;
}

void ANetGameMode::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ANetGameMode::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);

	// 현재 접속한 플레이어 수를 확인
	int32 PlayerCount = GetNumPlayers();

	UE_LOG(LogTemp, Warning, TEXT("Current Player Count: %d"), PlayerCount);

	// 플레이어가 2명 이상이고, 아직 게임이 시작되지 않았다면 게임 시작
	if (PlayerCount >= 2 && !bIsGameActive)
	{
		bIsGameActive = true;

		// 1초마다 UpdateGameTime 함수를 호출하는 타이머 시작
		GetWorld()->GetTimerManager().SetTimer(GameTimerHandle, this, &ANetGameMode::UpdateGameTime, 1.0f, true);

		UE_LOG(LogTemp, Warning, TEXT("Two players connected! Game Start!"));
	}
}


void ANetGameMode::UpdateGameTime()
{
	// 게임이 진행 중일 때만 시간 감소
	if (!bIsGameActive) return;

	ANetGameState* MyGameState = GetGameState<ANetGameState>();
	if (MyGameState)
	{
		if (MyGameState->RemainingTime > 0)
		{
			MyGameState->RemainingTime--;

			//시간이 줄어들 때마다 로그로 확인
			// UE_LOG(LogTemp, Log, TEXT("Time Left: %d"), MyGameState->RemainingTime);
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

	// 1. 점수 비교 로직
	// 접속한 플레이어들의 State를 가져옵니다.
	TArray<ANetPlayerState*> Players;

	// GameState에서 플레이어 목록 가져오기
	if (GameState)
	{
		for (APlayerState* PS : GameState->PlayerArray)
		{
			if (ANetPlayerState* NetPS = Cast<ANetPlayerState>(PS))
			{
				Players.Add(NetPS);
			}
		}
	}

	// 플레이어가 2명 미만이면 중단 (예외 처리)
	if (Players.Num() < 2) return;

	// 점수 비교 (0번 플레이어와 1번 플레이어)
	int32 ScoreA = Players[0]->PlayerScore;
	int32 ScoreB = Players[1]->PlayerScore;

	// 2. 각 플레이어에게 결과 전송
	for (ANetPlayerState* PS : Players)
	{
		// PlayerState를 통해 Controller를 찾음
		ANetPlayerController* PC = Cast<ANetPlayerController>(PS->GetOwningController());
		if (PC)
		{
			bool bIsWinner = false;

			// 내가 A이고, A가 점수가 더 높으면 승리
			if (PS == Players[0])
			{
				bIsWinner = (ScoreA > ScoreB);
			}
			// 내가 B이고, B가 점수가 더 높으면 승리
			else if (PS == Players[1])
			{
				bIsWinner = (ScoreB > ScoreA);
			}
			// (동점일 경우는 둘 다 패배 처리하거나, 별도 로직 필요. 여기선 False로 처리됨)

			// 클라이언트 함수 호출!
			PC->ClientShowResult(bIsWinner);
		}
	}
}





