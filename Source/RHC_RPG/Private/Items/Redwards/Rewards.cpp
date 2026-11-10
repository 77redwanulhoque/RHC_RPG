// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/Redwards/Rewards.h"
#include "Characters/Echo.h"
#include "Kismet/GameplayStatics.h"
#include "Components/SphereComponent.h"

void ARewards::OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	AEcho* EchoCharacter = Cast<AEcho>(OtherActor);
	if (EchoCharacter)
	{
		
		Destroy();
		if (PickupSound)
		{
			UGameplayStatics::PlaySoundAtLocation(this, PickupSound, GetActorLocation());
		}
		
	}
}
