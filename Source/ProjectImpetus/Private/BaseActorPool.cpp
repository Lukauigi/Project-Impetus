// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseActorPool.h"
#include "Poolable.h"

// Sets default values
ABaseActorPool::ABaseActorPool()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

AActor* ABaseActorPool::AcquireFromPool()
{
	return nullptr;
}

bool ABaseActorPool::ReturnToPool(AActor* Actor)
{
	return false;
}

// Called when the game starts or when spawned
void ABaseActorPool::BeginPlay()
{
	Super::BeginPlay();
	InitPool();
}

void ABaseActorPool::InitPool()
{
}

void ABaseActorPool::ApplyPooledState(AActor* Actor, bool IsActive)
{
	if (!Actor) { return; }
	Actor->SetActorHiddenInGame(!IsActive);
	Actor->SetActorEnableCollision(IsActive);
	Actor->SetActorTickEnabled(IsActive);

	if (Actor->GetClass()->ImplementsInterface(UPoolable::StaticClass())) {
		IPoolable::Execute_SetIsActive(Actor, IsActive);
	}
}

// Called every frame
void ABaseActorPool::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

