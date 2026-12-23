// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerNodeGenState.h"
#include "Components/PrimitiveComponent.h"

void UPlayerNodeGenState::EnterState()
{
	Super::EnterState();
	UE_LOG(LogTemp, Log, TEXT("Entering Roaming State"));

	UPrimitiveComponent* PlayerComponent = Cast<UPrimitiveComponent>(this->m_Player->GetRootComponent());
	if (PlayerComponent)
	{
		PlayerComponent->SetPhysicsLinearVelocity(FVector::ZeroVector);
	}
}

void UPlayerNodeGenState::ExitState()
{
	Super::ExitState();
	UE_LOG(LogTemp, Log, TEXT("Exiting Node Gen State"));
}

void UPlayerNodeGenState::UpdateState(float DeltaTime)
{
	Super::UpdateState(DeltaTime);
	UE_LOG(LogTemp, Log, TEXT("Updating Node Gen State"));
}
