// Fill out your copyright notice in the Description page of Project Settings.


#include "Destructable/DestructableActor.h"
#include "GeometryCollection/GeometryCollectionComponent.h"
#include "Items/Redwards/Rewards.h"
#include "Components/CapsuleComponent.h"


ADestructableActor::ADestructableActor()
{
 	
	PrimaryActorTick.bCanEverTick = false;
	
	GeometryCollection= CreateDefaultSubobject<UGeometryCollectionComponent>("GeometryCollection");
	SetRootComponent(GeometryCollection);
	GeometryCollection->SetGenerateOverlapEvents(true);
	GeometryCollection->bNotifyBreaks = true; // required or OnChaosBreakEvent never fires
	GeometryCollection->SetCollisionResponseToChannel(ECollisionChannel::ECC_Camera, ECollisionResponse::ECR_Ignore);
	GeometryCollection->SetCollisionResponseToChannel(ECollisionChannel::ECC_Pawn, ECollisionResponse::ECR_Ignore);
	
	
	Capsule=CreateDefaultSubobject<UCapsuleComponent>(TEXT("PawnBlockerCapsule"));
	Capsule->SetupAttachment(GetRootComponent());
	Capsule->SetCapsuleRadius(45.f);
	Capsule->SetCapsuleHalfHeight(65);
	Capsule->SetCollisionResponseToAllChannels(ECR_Ignore);
	Capsule->SetCollisionResponseToChannel(ECollisionChannel::ECC_Pawn, ECollisionResponse::ECR_Block);
}

void ADestructableActor::BeginPlay()
{
	Super::BeginPlay();
	GeometryCollection->OnChaosBreakEvent.AddDynamic(this, &ADestructableActor::OnChaosBreakEvent);
	
}

void ADestructableActor::OnChaosBreakEvent(const FChaosBreakEvent& BreakEvent)
{
	// Same as the Blueprint "Set Life Span" node: destroy this actor after N seconds
	SetLifeSpan(LifeSpanAfterBreak);
}


void ADestructableActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ADestructableActor::WhenGetHit_Implementation(const FVector& ImpactPoint,  AActor* AttackedBy)
{
	if (bBroken) return;
	bBroken = true;

	UWorld* World = GetWorld();
	if (World && RewardClasses.Num() > 0)
	{
		FVector Location = GetActorLocation();
		Location.Z+=50;
		FRotator Rotation = GetActorRotation();
		const int32 Selection = FMath::RandRange(0, RewardClasses.Num() - 1);
		World->SpawnActor<ARewards>(RewardClasses[Selection], Location, Rotation);
		Capsule->SetCollisionResponseToChannel(ECollisionChannel::ECC_Pawn, ECollisionResponse::ECR_Ignore);
		
	}
}


