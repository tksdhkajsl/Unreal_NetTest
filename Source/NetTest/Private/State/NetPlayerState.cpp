// Fill out your copyright notice in the Description page of Project Settings.


#include "State/NetPlayerState.h"
#include "Net/UnrealNetwork.h"

void ANetPlayerState::AddScore(int32 Amount)
{
	if (HasAuthority()) // 서버만 점수 변경 가능
	{
		PlayerScore += Amount;
	}
}

void ANetPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ANetPlayerState, PlayerScore);
	
}
