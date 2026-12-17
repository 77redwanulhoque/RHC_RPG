// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "Characters/CharacterTypes.h"
#include "EchoAnimInstance.generated.h"

/**
 * 
 */
UCLASS()
class RHC_RPG_API UEchoAnimInstance : public UAnimInstance
{
	GENERATED_BODY()
public:
	virtual void NativeInitializeAnimation() override;
	virtual void NativeUpdateAnimation(float DeltaTime) override;
	
	UPROPERTY(BlueprintReadOnly)
	class AEcho* EchoCharacter;
	UPROPERTY(BlueprintReadOnly, Category=Movement)
	class UCharacterMovementComponent* EchoCharacterMovement;
	UPROPERTY(BlueprintReadOnly, Category=Movement)
	float GroundSpeed;
	UPROPERTY(BlueprintReadOnly, Category=Movement)
	bool bIsFalling;
	
	UPROPERTY(BlueprintReadOnly, Category=Movement)
	ECharacterStates CharacterStates;
	
	UPROPERTY(BlueprintReadOnly, Category=ActionState)
	ECharacterActionState CharacterActionStates;

	UPROPERTY(BlueprintReadOnly, Category=ActionState)
	TEnumAsByte<EDeathposes> Deathpose;

};
