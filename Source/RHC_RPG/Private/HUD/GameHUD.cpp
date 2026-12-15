// Fill out your copyright notice in the Description page of Project Settings.


#include "HUD/GameHUD.h"
#include "HUD/CharacterOverlay.h"

#include "Blueprint/UserWidget.h"

void AGameHUD::BeginPlay()
{
	Super::BeginPlay();
	
	UWorld* World = GetWorld();
	if (World)
	{
		APlayerController* PlayerController= World->GetFirstPlayerController();
		if (PlayerController && OverlayClass)
		{
			CharacterOverlay =  CreateWidget<UCharacterOverlay>(PlayerController,OverlayClass);
			CharacterOverlay->AddToViewport();
		}
		
	}
		
}
