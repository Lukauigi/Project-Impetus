// Fill out your copyright notice in the Description page of Project Settings.


#include "NodePoolManagerComponent.h"

// Sets default values for this component's properties
UNodePoolManagerComponent::UNodePoolManagerComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

AActor* UNodePoolManagerComponent::CreateNode(const FVector2D& Location)
{
	AGameplayNode* Node = SpawnNode(Location);
	return Node;
}

void UNodePoolManagerComponent::CreateNodeLinkCombo()
{
	// get node & link from pool
	// set node pos to player pos
	// set node link startPnt to player pos
	// set node link to node's prev link or nextLink
}

void UNodePoolManagerComponent::DestroyNodeLinkCombo()
{
}

void UNodePoolManagerComponent::DestroyAll()
{
}

void UNodePoolManagerComponent::RedirectNodeLink()
{
}

void UNodePoolManagerComponent::DestroyNodeLink()
{
}


// Called when the game starts
void UNodePoolManagerComponent::BeginPlay()
{
	Super::BeginPlay();

	if (UWorld* World = GetWorld())
	{
		FActorSpawnParameters Params;
		Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		Params.Owner = GetOwner();

		if (nodePool) { NodePoolInstance = World->SpawnActor<AAtomicActorPool>(nodePool, FTransform::Identity, Params); }
		//if (linkPool) { LinkPoolInstance = World->SpawnActor<AAtomicActorPool>(linkPool, FTransform::Identity, Params); }
	}
	//ValidatePoolCapacity();
	
}


// Called every frame
void UNodePoolManagerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

AGameplayNode* UNodePoolManagerComponent::SpawnNode(const FVector2D& Location)
{
	if (GetAvailableNodeCount() <= 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("SpawnNode: Node Count returns 0 or less: %d"), GetAvailableNodeCount());
		return nullptr;
	}
	AGameplayNode* Node = NodePoolInstance ? Cast<AGameplayNode>(NodePoolInstance->AcquireFromPool()) : nullptr;
	if (!Node)
	{
		UE_LOG(LogTemp, Warning, TEXT("SpawnNode: Node gen via NodePoolInstance->AcquireFromPool() did not work"));
		return nullptr;
	}
	Node->ActivateNode(Location);
	ActiveNodes.Add(Node);
	return Node;
}

