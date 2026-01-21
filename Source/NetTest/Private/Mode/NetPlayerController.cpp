// Fill out your copyright notice in the Description page of Project Settings.


#include "Mode/NetPlayerController.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/Character.h"



void ANetPlayerController::ClientShowResult_Implementation(bool bIsWinner)
{
	// 1. 캐릭터 조작 정지 (입력 비활성화)
	APawn* MyPawn = GetPawn();
	if (MyPawn)
	{
		MyPawn->DisableInput(this);
	}

	// 2. 마우스 커서 보이게 설정 (UI 클릭을 위해)
	bShowMouseCursor = true;
	SetInputMode(FInputModeUIOnly());

	// 3. 블루프린트로 신호 넘김 (UI 띄우기는 BP가 편함)
	BP_OnShowResult(bIsWinner);
}


