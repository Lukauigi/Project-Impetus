// Fill out your copyright notice in the Description page of Project Settings.


#include "AtomicActorPool.h"
#include "Poolable.h"

AActor* AAtomicActorPool::AcquireFromPool()
{
	if (!poolInitialized) { InitPool(); }

	// every actor is in use & pool is at max capacity
	if (freeActors.Num() == 0 && !GrowByOne()) { return nullptr; }

	AActor* Actor = freeActors.Pop();
	if (IsValid(Actor)) {
		ApplyPooledState(Actor, true);
		return Actor;
	}
	pooledActors.Remove(Actor); // It has been destroyed, remove it from pool
	return nullptr;
}

bool AAtomicActorPool::ReturnToPool(AActor* Actor)
{
	if (!Actor || !pooledActors.Contains(Actor) || freeActors.Contains(Actor)) {
		return false;
	}
	
	// if given actor is valid in pool and is being used
	ApplyPooledState(Actor, false);
	freeActors.Add(Actor);
	return true;
}

void AAtomicActorPool::InitPool()
{
	if (poolInitialized) { return; }
	poolInitialized = true;

	if (!pooledActorDef)
	{
		UE_LOG(LogTemp, Warning, TEXT("%s: pooledActorDef is not set"), *GetName());
		return;
	}
	if (!pooledActorDef->ImplementsInterface(UPoolable::StaticClass()))
	{
		UE_LOG(LogTemp, Warning, TEXT("%s: %s does not implement IPoolable, SetInUse will never be called"),
			*GetName(), *pooledActorDef->GetName());
	}

	initPoolSize = FMath::Min(initPoolSize, maxPoolSize);
	for (size_t i = 0; i <= initPoolSize; ++i) {
		if (!GrowByOne()) { break; }
	}
}

bool AAtomicActorPool::GrowByOne()
{
	UWorld* World = GetWorld();
	// validate
	if (!World || !pooledActorDef || pooledActors.Num() >= maxPoolSize) {
		return false;
	}

	FActorSpawnParameters ActorParams;
	ActorParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	ActorParams.Owner = this;

	AActor* Actor = World->SpawnActor<AActor>(pooledActorDef, FTransform::Identity, ActorParams);
	if (!Actor) { return false; }

	UE_LOG(LogTemp, Log, TEXT("Grew pool for: %s"), *GetName());
	ApplyPooledState(Actor, false);
	pooledActors.Add(Actor);
	freeActors.Add(Actor);
	return true;
}
