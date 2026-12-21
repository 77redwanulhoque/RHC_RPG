// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/Redwards/Rewards.h"

#include "Kismet/GameplayStatics.h"
#include "Components/SphereComponent.h"
#include "Interfaces/PickupInterface.h"

void ARewards::OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	IPickupInterface* PickUpInterface = Cast<IPickupInterface>(OtherActor);
	if (PickUpInterface)
	{
		PickUpInterface->AddGold(this);
		SpawnPickupSound();
		Destroy();
	}
}
