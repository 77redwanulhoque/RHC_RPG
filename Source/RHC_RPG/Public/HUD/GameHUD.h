// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "GameHUD.generated.h"

/**
 * 
 */
class UCharacterOverlay;

UCLASS()
class RHC_RPG_API AGameHUD : public AHUD
{
	GENERATED_BODY()
protected:
	virtual void BeginPlay() override;
private:	
	UPROPERTY(EditDefaultsOnly, Category=GameHUD)
	TSubclassOf<UCharacterOverlay> OverlayClass;
	UPROPERTY()
	UCharacterOverlay* CharacterOverlay;
public:
	FORCEINLINE UCharacterOverlay* GetOverlay() const { return CharacterOverlay; }
};
