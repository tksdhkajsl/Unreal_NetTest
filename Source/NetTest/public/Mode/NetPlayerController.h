// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "NetPlayerController.generated.h"

/**
 * 
 */
UCLASS()
class NETTEST_API ANetPlayerController : public APlayerController
{
	GENERATED_BODY()
public:
	// 서버가 클라이언트에게 호출하는 함수 (Reliable: 반드시 도착해야 함)
	UFUNCTION(Client, Reliable)
	void ClientShowResult(bool bIsWinner);

protected:
	// 블루프린트에서 UI를 띄우기 위한 이벤트 (C++에서 호출하고 BP에서 구현)
	UFUNCTION(BlueprintImplementableEvent)
	void BP_OnShowResult(bool bIsWinner);
};
