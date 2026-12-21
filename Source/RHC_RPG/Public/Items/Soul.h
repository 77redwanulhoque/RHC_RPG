// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Items/Item.h"
#include "Soul.generated.h"

/**
 * 
 */
UCLASS()
class RHC_RPG_API ASoul : public AItem
{
	GENERATED_BODY()
	
protected:
	virtual void OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult & SweepResult) override;
private:
	UPROPERTY(EditAnywhere)
	int32 SoulCount = 1 ;
public:
	FORCEINLINE int32 GetSoulCount() const { return SoulCount; }
	FORCEINLINE void SetSoulCount(int32 NumberOfSouls) { SoulCount = NumberOfSouls; }
};
