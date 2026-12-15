// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BaseActorPool.h"
#include "AtomicActorPool.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTIMPETUS_API AAtomicActorPool : public ABaseActorPool
{
	GENERATED_BODY()
	
public:
	virtual AActor* AcquireFromPool() override;
	virtual bool ReturnToPool(AActor* Actor) override;
	int32 GetCurrPoolSize() const override { return pooledActors.Num(); }
	int32 GetFreePoolSize() const { return freeActors.Num(); }

protected:
	virtual void InitPool() override;

private:
	bool GrowByOne();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	TSubclassOf<AActor> pooledActorDef;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	TArray<AActor*> pooledActors;
	
	UPROPERTY() TArray<TObjectPtr<AActor>> freeActors;
	bool poolInitialized = false;
};
