// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interfaces/OnHitInterface.h"
#include "Physics/Experimental/ChaosEventType.h"
#include "DestructableActor.generated.h"


class UGeometryCollectionComponent;
class UCapsuleComponent;

UCLASS()
class RHC_RPG_API ADestructableActor : public AActor, public IOnHitInterface
{
	GENERATED_BODY()
	
public:	
	
	ADestructableActor();
	virtual void Tick(float DeltaTime) override;
	virtual void WhenGetHit_Implementation(const FVector& ImpactPoint, AActor* AttackedBy) override;

protected:
	
	virtual void BeginPlay() override;
	
	UPROPERTY(VisibleAnywhere)
	UGeometryCollectionComponent* GeometryCollection;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	UCapsuleComponent* Capsule;
	
	UFUNCTION()
	virtual void OnChaosBreakEvent(const FChaosBreakEvent& BreakEvent);

	UPROPERTY(EditAnywhere, Category = "Destruction")
	float LifeSpanAfterBreak = 5.f;
private:
	UPROPERTY(EditAnywhere, Category = "Reward Classes")
	TArray<TSubclassOf<class ARewards>> RewardClasses;
	
	bool bBroken = false;
	

};
