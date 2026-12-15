// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PaperCharacter.h"
#include "BaseActorPool.generated.h"

UCLASS(Abstract, Blueprintable)
class PROJECTIMPETUS_API ABaseActorPool : public APaperCharacter
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABaseActorPool();

	UFUNCTION(BlueprintCallable, Category = "Pool")
	virtual AActor* AcquireFromPool();
	UFUNCTION(BlueprintCallable, Category = "Pool")
	virtual bool ReturnToPool(AActor* Actor);
	int32 GetMaxPoolSize() const { return maxPoolSize; }

	// Called every frame
	virtual void Tick(float DeltaTime) override;
		
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, Category = "Pool")
	virtual void InitPool();
	/** Hides / disables the actor while pooled, restores it when handed out, and calls IPoolable::SetInUse. */
	static void ApplyPooledState(AActor* Actor, bool IsActive);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pool", meta = (AllowPrivateAccess = "true", ClampMin = "2", ClampMax = "32"))
	int32 initPoolSize = 8;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Pool", meta = (AllowPrivateAccess = "true", ClampMin = "2", ClampMax = "32"))
	int32 maxPoolSize = 32;

};
