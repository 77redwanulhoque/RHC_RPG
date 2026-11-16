// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyClasses/EnemyBase.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/CapsuleComponent.h"
#include "RHC_RPG/DebugMacros.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"
#include "Components/AttributeComponent.h"
#include "HUD/HealthBarWidgetComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Characters/CharacterTypes.h"
#include "AIController.h"
#include "Navigation/PathFollowingComponent.h"

AEnemyBase::AEnemyBase()
{
	PrimaryActorTick.bCanEverTick = true;
	
	
	GetMesh()->SetCollisionObjectType(ECollisionChannel::ECC_WorldDynamic);
	GetMesh()->SetCollisionResponseToChannel(ECollisionChannel::ECC_Visibility,ECR_Block);
	GetMesh()->SetCollisionResponseToChannel(ECollisionChannel::ECC_Camera,ECR_Ignore);
	GetCapsuleComponent()->SetCollisionResponseToChannel(ECollisionChannel::ECC_Camera,ECR_Ignore);
	GetMesh()->SetGenerateOverlapEvents(true);
	GetMesh()->SetGenerateOverlapEvents(true);
	
	Attributes= CreateDefaultSubobject<UAttributeComponent>(TEXT("Attributes"));
	HealthBarWidget = CreateDefaultSubobject<UHealthBarWidgetComponent>(TEXT("HaltBar"));
	HealthBarWidget->SetupAttachment(GetRootComponent());
	
	GetCharacterMovement()->bOrientRotationToMovement= true;
	bUseControllerRotationYaw=false;
	bUseControllerRotationPitch=false;
	bUseControllerRotationRoll=false;
	
}

void AEnemyBase::BeginPlay()
{
	Super::BeginPlay();
	if (HealthBarWidget)
	{
		HealthBarWidget->SetVisibility(false);
	}
	EnemyController= Cast<AAIController>(GetController());
	MoveToTarget(PatrolTarget);
}

void AEnemyBase::CheckAttackTarget()
{
	if (!IsInTargetRange(AttackTarget, CombatRadius))
	{
		AttackTarget = nullptr;
		if (HealthBarWidget)
		{
			HealthBarWidget->SetVisibility(false);
		}
	}
}

void AEnemyBase::CheckPatrolTarget()
{
	if (IsInTargetRange(PatrolTarget, PatrolRadius))
	{
		PatrolTarget= ChoosePatrolTarget();
		GetWorldTimerManager().SetTimer(PatrolTimer,this, &AEnemyBase::OnPatrolTimerEnd,SetPatrolWaitRange(3.f,10.f));
	}
}

void AEnemyBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	CheckAttackTarget();
	CheckPatrolTarget();
}

void AEnemyBase::OnDeath()
{
	//PlayDeath Montage
	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
	if(AnimInstance && OnDeathMontage)
	{
		const int32 Selection= FMath::RandRange(0,3);
		FName SectionName =FName();
		switch (Selection)
		{
		case 0:
			SectionName=FName("Death1");
			Deathpose= EDeathposes::EDP_Death1;
			break;
		case 1:
			SectionName=FName("Death2");
			Deathpose= EDeathposes::EDP_Death2;
			break;
		case 2:
			SectionName=FName("Death3");
			Deathpose= EDeathposes::EDP_Death3;
			break;	
		case 3:
			SectionName=FName("Death4");
			Deathpose= EDeathposes::EDP_Death4;
			break;
		}
		AnimInstance->Montage_Play(OnDeathMontage);
		AnimInstance->Montage_JumpToSection(SectionName,OnDeathMontage);
	}
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	SetLifeSpan(3.f);
	if (HealthBarWidget)
	{
		HealthBarWidget->SetVisibility(false);
	}
}

bool AEnemyBase::IsInTargetRange(AActor* TargetActor, double RangeRadius)
{
	if (TargetActor==nullptr) return false;
	const double DistanceToTarget = (TargetActor->GetActorLocation()-GetActorLocation()).Size();
	return DistanceToTarget<=RangeRadius;
}

void AEnemyBase::MoveToTarget(AActor* TargetActor)
{
	
	if (EnemyController== nullptr || TargetActor == nullptr) return;
		FAIMoveRequest MoveRequest;
		MoveRequest.SetGoalActor(PatrolTarget);
		MoveRequest.SetAcceptanceRadius(10.f);
		FNavPathSharedPtr NavPath;
		EnemyController->MoveTo(MoveRequest);
}

AActor* AEnemyBase::ChoosePatrolTarget()
{
	TArray<AActor*> ValidTargets;
	for (AActor* NewPatrolTarget : PatrolTargets)
		{
			if (NewPatrolTarget != PatrolTarget)
				{
					ValidTargets.AddUnique(NewPatrolTarget);
				}
		}
			
			const int32 NumTargetSelection= ValidTargets.Num();
			if (NumTargetSelection>0)
			{
				const int32 PatrolTargetSelection= FMath::RandRange(0,NumTargetSelection-1);
				return ValidTargets[PatrolTargetSelection];
				
			}
	return nullptr;	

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

void AEnemyBase::OnPatrolTimerEnd()
{
	MoveToTarget(PatrolTarget);
}

float AEnemyBase::SetPatrolWaitRange(float min, float max)
{
	return FMath::RandRange(min,max);
}


void AEnemyBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void AEnemyBase::WhenGetHit_Implementation(const FVector& ImpactPoint)
{
	if (HealthBarWidget)
	{
		HealthBarWidget->SetVisibility(true);
	}
	
	if (Attributes && Attributes->IsAlive())
	{
		DirectionalHitReact(ImpactPoint);
	}
	else
	{
		OnDeath();
	}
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
}
//Taking Damage When Hit
float AEnemyBase::TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser)
{
	if (Attributes && HealthBarWidget)
	{
		Attributes->ReceiveDamage(DamageAmount);
		HealthBarWidget->SetHealthBarPercentage(Attributes->GetHealthPercentage());
	
	}
	AttackTarget=EventInstigator->GetPawn();
	return DamageAmount;
}

