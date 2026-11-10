// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyClasses/EnemyBase.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/CapsuleComponent.h"
#include "RHC_RPG/DebugMacros.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"

AEnemyBase::AEnemyBase()
{
	PrimaryActorTick.bCanEverTick = true;
	
	
	GetMesh()->SetCollisionObjectType(ECollisionChannel::ECC_WorldDynamic);
	GetMesh()->SetCollisionResponseToChannel(ECollisionChannel::ECC_Visibility,ECR_Block);
	GetMesh()->SetCollisionResponseToChannel(ECollisionChannel::ECC_Camera,ECR_Ignore);
	GetCapsuleComponent()->SetCollisionResponseToChannel(ECollisionChannel::ECC_Camera,ECR_Ignore);
	GetMesh()->SetGenerateOverlapEvents(true);
	GetMesh()->SetGenerateOverlapEvents(true);
	
}

void AEnemyBase::BeginPlay()
{
	Super::BeginPlay();
	
}

void AEnemyBase::PlayHitReactMontage(const FName& SectionName)
{
	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
	if(AnimInstance && OnHitMontage)
	{
		AnimInstance->Montage_Play(OnHitMontage);
		AnimInstance->Montage_JumpToSection(SectionName,OnHitMontage);
	}
}

void AEnemyBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AEnemyBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void AEnemyBase::WhenGetHit_Implementation(const FVector& ImpactPoint)
{
	DRAW_SPHERE_TIME(ImpactPoint, FColor::Cyan,5.f);
	DirectionalHitReact(ImpactPoint);
	if (OnHitSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this,OnHitSound,ImpactPoint);
	}
	if (BloodSplatter)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, BloodSplatter,ImpactPoint);
	}
}

void AEnemyBase::DirectionalHitReact(const FVector& ImpactPoint)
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
	/*
	UKismetSystemLibrary::DrawDebugArrow(this, GetActorLocation(), GetActorLocation()+CrossProduct*50,5.f,FColor::Red,5.f);
	
	 if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(1, 5.f, FColor::Blue, FString::Printf(TEXT("Angle: %f"), AngleInBetween) );
	}
	UKismetSystemLibrary::DrawDebugArrow(this, GetActorLocation(), GetActorLocation()+ActorForward*50,5.f,FColor::Red,5.f);
	UKismetSystemLibrary::DrawDebugArrow(this, GetActorLocation(), GetActorLocation()+FromCharacterToHitPoint*50,5.f,FColor::Green,5.f);
	*/
}


