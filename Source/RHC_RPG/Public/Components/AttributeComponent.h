// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AttributeComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class RHC_RPG_API UAttributeComponent : public UActorComponent
{
	GENERATED_BODY()

public:	

	UAttributeComponent();
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
protected:

	virtual void BeginPlay() override;

private:
	
	UPROPERTY(EditAnywhere)
	float MaxHealth=100.f;
	
	UPROPERTY(EditAnywhere)
	float CurrentHealth= 100.f;
	
	UPROPERTY(EditAnywhere)
	int32 Gold;
	UPROPERTY(EditAnywhere)
	int32 Soul;
	
public:
	void ReceiveDamage(float Damage);
	float GetHealthPercentage();
	bool IsAlive();
	void AddSouls(int32 SoulCount);
	void AddGolds(int32 GoldCount);
	FORCEINLINE int32 GetGold() const { return Gold; }
	FORCEINLINE int32 GetSoul() const { return Soul; }
		
};
