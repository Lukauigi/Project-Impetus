// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerNodeGenDashState.h"

void UPlayerNodeGenDashState::EnterState()
{
	Super::EnterState();
	UE_LOG(LogTemp, Log, TEXT("Entering Node Gen Dash State"));

	// no inputs in this state
}

void UPlayerNodeGenDashState::ExitState()
{
	Super::ExitState();
	UE_LOG(LogTemp, Log, TEXT("Exiting Node Gen Dash State"));
}

void UPlayerNodeGenDashState::UpdateState(float DeltaTime)
{
	Super::UpdateState(DeltaTime);
	UE_LOG(LogTemp, Log, TEXT("Updating Node Gen Dash State"));
}
