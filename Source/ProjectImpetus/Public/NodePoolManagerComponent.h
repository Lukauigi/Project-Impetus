// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AtomicActorPool.h"
#include "GameplayNode.h"
#include "NodeLink.h"
#include "NodePoolManagerComponent.generated.h"

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class PROJECTIMPETUS_API UNodePoolManagerComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UNodePoolManagerComponent();

	// ---- Limits ----
	/*UFUNCTION(BlueprintCallable, Category = "Nodes")
	void SetMaxNodes(int32 NewMax);*/
	UFUNCTION(BlueprintPure, Category = "Node Data")
	int32 GetActiveNodeCount() const { return ActiveNodes.Num(); }
	UFUNCTION(BlueprintPure, Category = "Node Data")
	int32 GetAvailableNodeCount() const { return NodePoolInstance->GetFreePoolSize(); }

	UFUNCTION(BlueprintCallable, Category = "Create")
	AActor* CreateNode(const FVector2D& Location);

	UFUNCTION(BlueprintCallable, Category = "Create")
	void CreateNodeLinkCombo();
	UFUNCTION(BlueprintCallable, Category = "Destroy")
	void DestroyNodeLinkCombo();
	UFUNCTION(BlueprintCallable, Category = "Create")
	void DestroyAll();
	UFUNCTION(BlueprintCallable, Category = "Update")
	void RedirectNodeLink();
	UFUNCTION(BlueprintCallable, Category = "Create")
	void DestroyNodeLink();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	UFUNCTION(BlueprintCallable, Category = "Create")
	AGameplayNode* SpawnNode(const FVector2D& Location);

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, meta = (AllowPrivateAccess = "true"))
	TSubclassOf<AAtomicActorPool> nodePool;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, meta = (AllowPrivateAccess = "true"))
	TSubclassOf<AAtomicActorPool> linkPool;
	/*UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Nodes", meta = (AllowPrivateAccess = "true"))
	int32 MaxNodes = 3;*/

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Management", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<AAtomicActorPool> NodePoolInstance;
	UPROPERTY() TObjectPtr<AAtomicActorPool> LinkPoolInstance;
	UPROPERTY() TArray<TObjectPtr<AGameplayNode>> ActiveNodes;
	UPROPERTY() TArray<TObjectPtr<ANodeLink>> ActiveLinks;
	/** What the player is currently tethered to: a node, a surface point, or nothing. */
	UPROPERTY() FVector2D TetherAnchor;
};
