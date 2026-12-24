// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/CharacterBase.h"

#include "NiagaraFunctionLibrary.h"
#include "Characters/CharacterTypes.h"
#include "Components/BoxComponent.h"
#include "Items/Weapons/Weapon.h"
#include "Components/AttributeComponent.h"
#include "Components/CapsuleComponent.h"
#include "Kismet/GameplayStatics.h"

ACharacterBase::ACharacterBase()
{
	PrimaryActorTick.bCanEverTick = true;
	Attributes= CreateDefaultSubobject<UAttributeComponent>(TEXT("Attributes"));

}

void ACharacterBase::BeginPlay()
{
	Super::BeginPlay();
	
}

void ACharacterBase::WhenGetHit_Implementation(const FVector& ImpactPoint,  AActor* AttackedBy)
{
	IOnHitInterface::WhenGetHit_Implementation(ImpactPoint, AttackedBy);
	if (IsAlive() && AttackedBy)
	{
		DirectionalHitReact(AttackedBy->GetActorLocation());
	}
	else OnDeath();
	SpawnHitParticles(ImpactPoint);
	PlayHitSound(ImpactPoint);
}

void ACharacterBase::DisableCapsule()
{
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void ACharacterBase::DisableMeshCollision()
{
	GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void ACharacterBase::Attack()
{
	if (AttackTarget && AttackTarget->ActorHasTag(FName("Dead")))
	{
		AttackTarget = nullptr;
	}
}

void ACharacterBase::OnDeath()
{
	Tags.Add(FName("Dead"));
	PlayDeathMontage();
}

bool ACharacterBase::IsAlive()
{
	return Attributes && Attributes->IsAlive();
}

void ACharacterBase::DodgeEnd()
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

void ACharacterBase::PlayHitSound(const FVector& ImpactPoint)
{
	if (OnHitSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this,OnHitSound,ImpactPoint);
	}
}

void ACharacterBase::SpawnHitParticles(const FVector& ImpactPoint)
{
	if (BloodSplatter)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, BloodSplatter,ImpactPoint);
	}
}

void ACharacterBase::HandleDamage(float DamageAmount)
{
	if (Attributes)
	{
		Attributes->ReceiveDamage(DamageAmount);
	}

}


int32 ACharacterBase::PlayRandomMontageSection(UAnimMontage* Montage, const TArray<FName>& MontageSectionNames)
{
	if (MontageSectionNames.Num()<=0) return -1; // no sections: nothing played
	const int32 MaxSectionIndex = MontageSectionNames.Num()-1;
	const int32 Selection= FMath::RandRange(0,MaxSectionIndex);
	PlayMontageSection(Montage,MontageSectionNames[Selection]);
	return Selection;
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

void ACharacterBase::PlayMontageSection(UAnimMontage* Montage, const FName& SectionName)
{
	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
	if(AnimInstance && Montage)
	{
		AnimInstance->Montage_Play(Montage);
		AnimInstance->Montage_JumpToSection(SectionName,Montage);
	}
}

int32 ACharacterBase::PlayAttackMontage()
{
	return PlayRandomMontageSection(AttackMontage, AttackMontageSectionNames);
}

int32 ACharacterBase::PlayDeathMontage()
{
	const int32 selection = PlayRandomMontageSection(OnDeathMontage, DeathMontageSectionNames);
	TEnumAsByte<EDeathposes>Pose(selection);
	if (Pose<EDeathposes::EDP_MAX)
	{
		Deathpose = Pose;
	}
	return selection;
}

void ACharacterBase::PlayDodgeMontage()
{
	PlayMontageSection(DodgeMontage, FName("Default"));
}

void ACharacterBase::StopAttackMontage()
{
	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
	if(AnimInstance)
	{
		AnimInstance->Montage_Stop(0.25, AttackMontage);
	}
}

FVector ACharacterBase::GetTranslationWarpTarget()
{
	if (AttackTarget== nullptr) return FVector();
	
	const FVector AttackTargetLocation= AttackTarget->GetActorLocation();
	const FVector Location = GetActorLocation();
	
	FVector TargetToMe =  (Location-AttackTargetLocation).GetSafeNormal();
	TargetToMe*=WarpTargetDistance;
	
	return AttackTargetLocation + TargetToMe;
}

FVector ACharacterBase::GetRotationWarpTarget()
{
	if (AttackTarget)
	{
		return AttackTarget->GetActorLocation();
	}
	return FVector();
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



