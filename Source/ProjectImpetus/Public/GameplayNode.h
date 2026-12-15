// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
//#include "../../../../../../../../Program Files/Epic Games/UE_5.3/Engine/Source/Runtime/GameplayTags/Classes/GameplayTagContainer.h"
//#include "../../../../../../../../Program Files/Epic Games/UE_5.3/Engine/Source/Runtime/GameplayTags/Classes/GameplayTagAssetInterface.h"
#include "GameplayTagContainer.h"
#include "GameplayTagAssetInterface.h"
#include "PaperSpriteActor.h"
#include "Poolable.h"
#include "GameplayNode.generated.h"

class ANodeLink;

/**
 * 
 */
UCLASS()
class PROJECTIMPETUS_API AGameplayNode : public APaperSpriteActor, public IPoolable, public IGameplayTagAssetInterface
{
	GENERATED_BODY()
public:
	// ---- Pool lifecycle (called by UNodePoolManagerComponent) ----
	/** Reset + configure after acquiring from the pool. */
	void ActivateNode(const FVector2D& Location);
	/** Called right before returning to the pool. All links must already be detached. */
	void DeactivateNode();

	/** --- Poolable Interface---- */
	virtual void SetIsActive_Implementation(const bool IsActive) override;
	virtual bool GetIsActive_Implementation() const override;

	/** --- GameplayTagAssetInterface---- */
	virtual void GetOwnedGameplayTags(FGameplayTagContainer& TagContainer) const override { TagContainer = GameplayTags; }

protected:
	/** Tags a node of this class starts with. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Gameplay Tags")
	FGameplayTagContainer DefaultGameplayTags;

	/** Live tags: change these at runtime. */
	UPROPERTY(BlueprintReadWrite, Category = "Gameplay Tags")
	FGameplayTagContainer GameplayTags;

	/** Every link (incoming and outgoing) touching this node. Direction is resolved from the link itself. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Node", meta = (AllowPrivateAccess = "true"))
	TArray<TObjectPtr<ANodeLink>> Links;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Node", meta = (AllowPrivateAccess = "true"))
	int32 MaxLinks = 4;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Node", meta = (AllowPrivateAccess = "true"))
	bool isActive = false;
};
