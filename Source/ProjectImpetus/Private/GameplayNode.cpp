// Fill out your copyright notice in the Description page of Project Settings.


#include "GameplayNode.h"

void AGameplayNode::ActivateNode(const FVector2D& Location)
{
	isActive = true;
	Links.Reset();

	//UE_LOG(LogTemp, Log, TEXT("ActivateNode at following location: %s"), *Location.ToString());
	SetActorLocationAndRotation(FVector(Location.X, Location.Y, 0.f), FRotator(0.f, 0.f, -90.f));
}

void AGameplayNode::DeactivateNode()
{
	isActive = false;
	Links.Reset();
}

void AGameplayNode::SetIsActive_Implementation(const bool IsActive)
{
	this->isActive = IsActive;
}

bool AGameplayNode::GetIsActive_Implementation() const
{
	return this->isActive;
}
