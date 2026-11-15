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
	
public:
	void ReceiveDamage(float Damage);
	float GetHealthPercentage();
	bool IsAlive();
		
};
