// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/Weapons/Weapon.h"
#include "Characters/Echo.h"
#include "Kismet/GameplayStatics.h"
#include "Components/SphereComponent.h"
#include "Components/BoxComponent.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Interfaces/OnHitInterface.h"
#include "Components/SkeletalMeshComponent.h"
#include "NiagaraComponent.h"

AWeapon::AWeapon(const FObjectInitializer& ObjectInitializer)
: Super(ObjectInitializer.SetDefaultSubobjectClass<USkeletalMeshComponent>(TEXT("ITEM MESH COMPONENT")))
{
	//Collision Box
	WeaponCollisionBox=CreateDefaultSubobject<UBoxComponent>(TEXT("WeaponCollisionBox"));
	WeaponCollisionBox->SetupAttachment(GetRootComponent());
	WeaponCollisionBox->SetCollisionEnabled(ECollisionEnabled::NoCollision );
	WeaponCollisionBox->SetCollisionResponseToAllChannels(ECR_Overlap);
	WeaponCollisionBox->SetCollisionResponseToChannel(ECollisionChannel::ECC_Pawn,ECollisionResponse::ECR_Ignore);
	//Blade Start &  End for box trace
	BladeStartLocation=CreateDefaultSubobject<USceneComponent>(TEXT("StartLocation"));
	BladeStartLocation->SetupAttachment(GetRootComponent());
	BladeEndLocation=CreateDefaultSubobject<USceneComponent>(TEXT("EndLocation"));
	BladeEndLocation->SetupAttachment(GetRootComponent());
	
	
		
	
}

void AWeapon::AttachMeshToSocket(USceneComponent* InParent, FName InSocketName)
{
	FAttachmentTransformRules TransformRules(EAttachmentRule::SnapToTarget,true);
	ItemMesh->AttachToComponent(InParent,TransformRules,InSocketName);
}

void AWeapon::EquiItem(USceneComponent* InParent, FName InSocketName, AActor* WeaponOwner, APawn* WeaponInstigator)
{
	SetOwner(WeaponOwner);
	SetInstigator(WeaponInstigator);
	AttachMeshToSocket(InParent, InSocketName);
	ItemState=EItemState::EIS_Equippeed;
	if (EquipSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, EquipSound, GetActorLocation());
	}
	if (Sphere)
	{
		Sphere->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
	if (NSEmbers)
	{
		NSEmbers->Deactivate();
	}
}

void AWeapon::BeginPlay()
{
	Super::BeginPlay();
	
	WeaponCollisionBox->OnComponentBeginOverlap.AddDynamic(this, &AWeapon::OnBoxOverlap);
}

void AWeapon::OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	Super::OnSphereOverlap(OverlappedComponent, OtherActor, OtherComp, OtherBodyIndex, bFromSweep, SweepResult);
}

void AWeapon::OnSphereEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	Super::OnSphereEndOverlap(OverlappedComponent, OtherActor, OtherComp, OtherBodyIndex);
}

void AWeapon::OnBoxOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	const FVector StartLocation = BladeStartLocation->GetComponentLocation();
	const FVector EndLocation = BladeEndLocation->GetComponentLocation();
	TArray<AActor*> ActorsToIgnore;
	ActorsToIgnore.Add(this);
	
	for (AActor* Actor : IgnoreActors)
	{
		ActorsToIgnore.AddUnique(Actor);
	}
	
	FHitResult BoxHitResult;
	
	UKismetSystemLibrary::BoxTraceSingle(
		this,
		StartLocation,
		EndLocation,
		FVector(5.f,5.f,5.f),
		BladeStartLocation->GetComponentRotation(), 
		ETraceTypeQuery::TraceTypeQuery1,
		false,ActorsToIgnore,
		EDrawDebugTrace::ForDuration,
		BoxHitResult,
		true
		);
	AActor* HitActor = BoxHitResult.GetActor();
	if (HitActor && !IgnoreActors.Contains(HitActor))
	{
		UGameplayStatics::ApplyDamage(
			HitActor,
			DamageToCause,
			GetInstigator()->GetController(),
			this,
			UDamageType::StaticClass());
		
		IgnoreActors.AddUnique(HitActor);
		if (HitActor->Implements<UOnHitInterface>())
		{
			IOnHitInterface::Execute_WhenGetHit(HitActor, BoxHitResult.ImpactPoint);
		}
		CreateFields(BoxHitResult.ImpactPoint);
	}
}
