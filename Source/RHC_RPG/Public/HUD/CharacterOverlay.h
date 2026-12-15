// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CharacterOverlay.generated.h"

class UProgressBar;
class UTextBlock;

/**
 * 
 */
UCLASS()
class RHC_RPG_API UCharacterOverlay : public UUserWidget
{
	GENERATED_BODY()
public:
	
	void SetHealthBarPercent(float Percent);
	void SetStaminaBarPercent(float Percent);
	void SetGoldCount(int32 GoldCount);
	void SetSoulCount(int32 SoulCount);
	
	
	
	
private:
	UPROPERTY(meta=(BindWidget))
	UProgressBar* HealthProgressBar;
	
	UPROPERTY(meta=(BindWidget))
	UProgressBar* StaminaProgressBar;
	
	UPROPERTY(meta=(BindWidget))
	UTextBlock* SoulCountText;
	UPROPERTY(meta=(BindWidget))
	UTextBlock* GoldCountText;
	
	
};
