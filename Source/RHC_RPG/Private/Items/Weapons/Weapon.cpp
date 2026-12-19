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
	ItemState=EItemState::EIS_Equippeed;
	SetOwner(WeaponOwner);
	SetInstigator(WeaponInstigator);
	AttachMeshToSocket(InParent, InSocketName);
	PlayEquipSound();
	DisableSphereCollision();
	DisableEmbers();
}

void AWeapon::BeginPlay()
{
	Super::BeginPlay();
	
	WeaponCollisionBox->OnComponentBeginOverlap.AddDynamic(this, &AWeapon::OnBoxOverlap);
}

void AWeapon::ExecuteGetHit(const FHitResult& BoxHitResult)
{
	AActor* HitActor = BoxHitResult.GetActor();
	if (HitActor && HitActor->Implements<UOnHitInterface>())
	{
		IOnHitInterface::Execute_WhenGetHit(HitActor, BoxHitResult.ImpactPoint,GetOwner());
	}
}

void AWeapon::OnBoxOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (ActorIsSameType(OtherActor)) return; // no friendly fire between enemies

	FHitResult BoxHitResult;
	BoxTrace(BoxHitResult);
	
	if (BoxHitResult.GetActor() && !ActorIsSameType(BoxHitResult.GetActor()))
	{
		UGameplayStatics::ApplyDamage(BoxHitResult.GetActor(),DamageToCause,GetInstigator()->GetController(),this,UDamageType::StaticClass());
		ExecuteGetHit(BoxHitResult);
		CreateFields(BoxHitResult.ImpactPoint);
	}
}

void AWeapon::BoxTrace(FHitResult& HitResult)
{
	const FVector StartLocation = BladeStartLocation->GetComponentLocation();
	const FVector EndLocation = BladeEndLocation->GetComponentLocation();
	TArray<AActor*> ActorsToIgnore;
	ActorsToIgnore.Add(this);
	ActorsToIgnore.Add(GetOwner()); // never hit whoever is holding this weapon
	
	for (AActor* Actor : IgnoreActors)
	{
		ActorsToIgnore.AddUnique(Actor);
	}
	
	UKismetSystemLibrary::BoxTraceSingle(
		this,
		StartLocation,
		EndLocation,
		BoxTraceExtent,
		BladeStartLocation->GetComponentRotation(), 
		ETraceTypeQuery::TraceTypeQuery1,
		false,ActorsToIgnore,
		bShowBoxDebug ? EDrawDebugTrace::ForDuration : EDrawDebugTrace::None,
		HitResult,
		true
		);
	IgnoreActors.AddUnique(HitResult.GetActor());
}

void AWeapon::PlayEquipSound()
{
	if (EquipSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, EquipSound, GetActorLocation());
	}
}

void AWeapon::DisableSphereCollision()
{
	if (Sphere)
	{
		Sphere->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
}

void AWeapon::DisableEmbers()
{
	if (NSItemAffects)
	{
		NSItemAffects->Deactivate();
	}
}
bool AWeapon::ActorIsSameType(AActor* OtherActor) const
{
	return GetOwner() && OtherActor &&
		GetOwner()->ActorHasTag(FName("Enemy")) && OtherActor->ActorHasTag(FName("Enemy"));
}
