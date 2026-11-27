// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/CharacterBase.h"
#include "Components/BoxComponent.h"
#include "Items/Weapons/Weapon.h"
#include "Components/AttributeComponent.h"

ACharacterBase::ACharacterBase()
{
	PrimaryActorTick.bCanEverTick = true;
	Attributes= CreateDefaultSubobject<UAttributeComponent>(TEXT("Attributes"));

}

void ACharacterBase::BeginPlay()
{
	Super::BeginPlay();
	
}

void ACharacterBase::Attack()
{
}

void ACharacterBase::OnDeath()
{
}

void ACharacterBase::AttackEnd()
{
}

void ACharacterBase::DirectionalHitReact(const FVector& ImpactPoint)
{
	const FVector ActorForward = GetActorForwardVector();
	const FVector ImpactLowered(ImpactPoint.X, ImpactPoint.Y, GetActorLocation().Z);
	const FVector FromCharacterToHitPoint = (ImpactLowered - GetActorLocation()).GetSafeNormal(); //normalised the character to hit location Vector
	// ForwardVector*HitPoint= |Forward| |ToHitPoint|* Cos(AngleInBetween)
	const double CosAngleBetween= FVector::DotProduct(ActorForward, FromCharacterToHitPoint);
	double AngleInBetween=FMath::Acos(CosAngleBetween); //inverse the value of cos(AngleInBetween) to get the AngleInBetween
	AngleInBetween=FMath::RadiansToDegrees(AngleInBetween); 
	const FVector CrossProduct= FVector::CrossProduct(ActorForward,FromCharacterToHitPoint);
	if (CrossProduct.Z<0)
	{
		AngleInBetween*=-1.f;
	}
	FName SectionToPlay("FromBack");

	if (AngleInBetween >= -45.f && AngleInBetween < 45.f)
	{
		SectionToPlay = FName("FromFront");
	}
	else if (AngleInBetween >= -135.f && AngleInBetween < -45.f)
	{
		SectionToPlay = FName("FromLeft");
	}
	else if (AngleInBetween >= 45.f && AngleInBetween < 135.f)
	{
		SectionToPlay = FName("FromRight");
	}
	
	PlayHitReactMontage(SectionToPlay);
}

void ACharacterBase::PlayAttackMontage()
{
}

void ACharacterBase::PlayHitReactMontage(const FName& SectionName)
{
	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
	if(AnimInstance && OnHitMontage)
	{
		AnimInstance->Montage_Play(OnHitMontage);
		AnimInstance->Montage_JumpToSection(SectionName,OnHitMontage);
	}
}

bool ACharacterBase::CanAttack()
{
	return false;
}


void ACharacterBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ACharacterBase::SetBladeCollisionEnabled(ECollisionEnabled::Type CollisionType)
{
	if (EquippedWeapon && EquippedWeapon->GetWeaponCollisioBox())
	{
		EquippedWeapon->GetWeaponCollisioBox()->SetCollisionEnabled(CollisionType);
		EquippedWeapon->IgnoreActors.Empty();
	}
}



