// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyClasses/EnemyBase.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/AttributeComponent.h"
#include "HUD/HealthBarWidgetComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "AIController.h"
#include "Navigation/PathFollowingComponent.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "Items/Weapons/Weapon.h"
#include "Items/Soul.h"

AEnemyBase::AEnemyBase()
{
	PrimaryActorTick.bCanEverTick = true;
	
	
	GetMesh()->SetCollisionObjectType(ECollisionChannel::ECC_WorldDynamic);
	GetMesh()->SetCollisionResponseToChannel(ECollisionChannel::ECC_Visibility,ECR_Block);
	GetMesh()->SetCollisionResponseToChannel(ECollisionChannel::ECC_Camera,ECR_Ignore);
	GetCapsuleComponent()->SetCollisionResponseToChannel(ECollisionChannel::ECC_Camera,ECR_Ignore);
	GetMesh()->SetGenerateOverlapEvents(true);
	GetMesh()->SetGenerateOverlapEvents(true);
	
	HealthBarWidget = CreateDefaultSubobject<UHealthBarWidgetComponent>(TEXT("HaltBar"));
	HealthBarWidget->SetupAttachment(GetRootComponent());
	
	GetCharacterMovement()->bOrientRotationToMovement= true;
	bUseControllerRotationYaw=false;
	bUseControllerRotationPitch=false;
	bUseControllerRotationRoll=false;
	
	//AI Perception
	AIPerception = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("AIPerception"));
	SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SightConfig"));
	SightConfig->SightRadius = SightRadius;
	SightConfig->LoseSightRadius = LoseSightRadius;
	SightConfig->PeripheralVisionAngleDegrees = SightHalfAngle;

	SightConfig->DetectionByAffiliation.bDetectEnemies = true;
	SightConfig->DetectionByAffiliation.bDetectNeutrals = true;
	SightConfig->DetectionByAffiliation.bDetectFriendlies = true;
	AIPerception->ConfigureSense(*SightConfig);
	AIPerception->SetDominantSense(SightConfig->GetSenseImplementation());
}

void AEnemyBase::SpawnDefaultWeapon()
{
	UWorld* World = GetWorld();
	if (World &&  WeaponClass)
	{
		AWeapon* DefaultWeapon = World->SpawnActor<AWeapon>(WeaponClass);
		if (DefaultWeapon)
		{
			DefaultWeapon->EquiItem(GetMesh(),FName("WeaponSocket"),this, this);
			EquippedWeapon=DefaultWeapon;
		}
	}
}

void AEnemyBase::BeginPlay()
{
	Super::BeginPlay();
	Tags.Add(FName("Enemy"));
	HideHealthBar();
	EnemyController= Cast<AAIController>(GetController());
	GetCharacterMovement()->MaxWalkSpeed = WalkingSpeed;
	MoveToTarget(PatrolTarget);
	if (AIPerception)
	{
		ApplySightSettings();
		AIPerception->OnTargetPerceptionUpdated.AddDynamic(this, &AEnemyBase::OnTargetPerceived);
	}
	SpawnDefaultWeapon();
}

void AEnemyBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (IsDead()) return;
	if (EnemyState> EEnemyActionState::EAS_Patroling)
	{
		CheckAttackTarget();
	}
	else
	{
		CheckPatrolTarget();
	}
	
}

void AEnemyBase::HandleDamage(float DamageAmount)
{
	Super::HandleDamage(DamageAmount);
	if (HealthBarWidget)
	{
		HealthBarWidget->SetHealthBarPercentage(Attributes->GetHealthPercentage());
	}
}

void AEnemyBase::ApplySightSettings()
{
	if (!AIPerception || !SightConfig) return;
	SightConfig->SightRadius = SightRadius;
	SightConfig->LoseSightRadius = FMath::Max(LoseSightRadius, SightRadius);
	SightConfig->PeripheralVisionAngleDegrees = SightHalfAngle;
	AIPerception->ConfigureSense(*SightConfig);
}

void AEnemyBase::CheckAttackTarget()
{
	if (IsOutsideCombatRange())
	{
		ClearAttackTimer();
		LoseInterest();
		if (!IsEngaged()) StartPatrol();
	}
	else if (IsOutsideAttackRange() && !IsChasingTarget())
	{
		ClearAttackTimer();
		if (!IsEngaged()) ChasePlayer();
	}
	else if (CanAttack())
	{
		SetAttackTimer();
	}
}

void AEnemyBase::CheckPatrolTarget()
{
	if (IsInTargetRange(PatrolTarget, PatrolRadius))
	{
		PatrolTarget= ChoosePatrolTarget();
		GetWorldTimerManager().SetTimer(PatrolTimer,this, &AEnemyBase::OnPatrolTimerEnd,SetPatrolWaitRange(PatrolWaitMin,PatrolWaitMax));
	}
}

void AEnemyBase::SpawnSoul()
{
	UWorld* World = GetWorld();
	if (World && SoulClass && Attributes)
	{
		const FVector SpawnLocation = GetActorLocation() + FVector(0, 0, -75.f);
		ASoul* SpawnedSoul=World->SpawnActor<ASoul>(SoulClass,SpawnLocation,GetActorRotation());
		SpawnedSoul->SetSoulCount(Attributes->GetSoul());
	}
}

void AEnemyBase::OnDeath()
{
	Super::OnDeath();
	EnemyState=EEnemyActionState::EAS_Dead;
	ClearAttackTimer();
	DisableCapsule();
	SetLifeSpan(LifeSpan);
	HideHealthBar();
	SetBladeCollisionEnabled(ECollisionEnabled::NoCollision);
	SpawnSoul();

}


bool AEnemyBase::IsInTargetRange(AActor* TargetActor, double RangeRadius)
{
	if (TargetActor==nullptr) return false;
	const double DistanceToTarget = (TargetActor->GetActorLocation()-GetActorLocation()).Size();
	return DistanceToTarget<=RangeRadius;
}

void AEnemyBase::MoveToTarget(AActor* TargetActor, float AcceptanceRadius)
{
	
	if (EnemyController== nullptr || TargetActor == nullptr) return;
		FAIMoveRequest MoveRequest;
		MoveRequest.SetGoalActor(TargetActor);
		MoveRequest.SetAcceptanceRadius(AcceptanceRadius);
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

void AEnemyBase::OnTargetPerceived(AActor* SensedActor, FAIStimulus Stimulus)
{
	if (!Stimulus.WasSuccessfullySensed()) return; // also fires when sight is lost
	APawn* SeenPawn = Cast<APawn>(SensedActor);

	const bool bShouldChaseTarget =
		SeenPawn &&
		EnemyState != EEnemyActionState::EAS_Dead &&
		EnemyState != EEnemyActionState::EAS_Chasing &&
		EnemyState < EEnemyActionState::EAS_Attacking &&
		SeenPawn->ActorHasTag(FName("EngageableTarget"));

	if (bShouldChaseTarget)
	{
		AttackTarget = SeenPawn;
		ChasePlayer();
	}
}

bool AEnemyBase::CanAttack()
{
	bool bCanAttack= IsInAttackRange() && !IsAttackingTarget() && !IsEngaged() && !IsDead();
	return bCanAttack;
}

void AEnemyBase::OnPatrolTimerEnd()
{
	// Wait is over: walk to the patrol point chosen in CheckPatrolTarget
	MoveToTarget(PatrolTarget);
}

float AEnemyBase::SetPatrolWaitRange(float min, float max)
{
	return FMath::RandRange(min,max);
}

void AEnemyBase::WhenGetHit_Implementation(const FVector& ImpactPoint,  AActor* AttackedBy)
{
	Super::WhenGetHit_Implementation(ImpactPoint, AttackedBy);
	if (!IsDead())ShowHealthBar();
	ClearPatrolTimer();
	ClearAttackTimer();
	StopAttackMontage();
	SetBladeCollisionEnabled(ECollisionEnabled::NoCollision);
}

//Taking Damage When Hit
float AEnemyBase::TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser)
{
	HandleDamage(DamageAmount);
	// Don't re-engage if this hit killed us (TakeDamage runs before WhenGetHit/OnDeath)
	if (IsDead() || !Attributes || !Attributes->IsAlive()) return DamageAmount;
	AttackTarget = EventInstigator ? EventInstigator->GetPawn() : nullptr;
	if (IsInAttackRange())
	{
		EnemyState=EEnemyActionState::EAS_Attacking;
	}
	else if (IsOutsideAttackRange())
	{
		ChasePlayer();
	}
	return DamageAmount;
}

void AEnemyBase::Destroyed()
{
	Super::Destroyed();
	if (EquippedWeapon)
	{
		EquippedWeapon->Destroy();
	}
}

//NPC AI
void AEnemyBase::HideHealthBar()
{
	if (HealthBarWidget)
	{
		HealthBarWidget->SetVisibility(false);
	}
}

void AEnemyBase::ShowHealthBar()
{
	if (HealthBarWidget)
	{
		HealthBarWidget->SetVisibility(true);
	}
}

void AEnemyBase::LoseInterest()
{
	AttackTarget = nullptr;
	HideHealthBar();
}

void AEnemyBase::StartPatrol()
{
		EnemyState = EEnemyActionState::EAS_Patroling;
		GetCharacterMovement()->MaxWalkSpeed = WalkingSpeed;
		MoveToTarget(PatrolTarget);
}

void AEnemyBase::ChasePlayer()
{
	EnemyState = EEnemyActionState::EAS_Chasing;
	ClearPatrolTimer();
	GetCharacterMovement()->MaxWalkSpeed = ChaseSpeed;
	MoveToTarget(AttackTarget, ChaseAcceptanceRadius);
}

bool AEnemyBase::IsOutsideCombatRange()
{
	return !IsInTargetRange(AttackTarget, SightRadius);
}

bool AEnemyBase::IsOutsideAttackRange()
{
	return !IsInTargetRange(AttackTarget, AttackRadius);
}

bool AEnemyBase::IsChasingTarget()
{
	return EnemyState == EEnemyActionState::EAS_Chasing;
}

bool AEnemyBase::IsInAttackRange()
{
	return IsInTargetRange(AttackTarget,AttackRadius);
}

bool AEnemyBase::IsAttackingTarget()
{
	return EnemyState==EEnemyActionState::EAS_Attacking;
}

bool AEnemyBase::IsDead()
{
	return EnemyState == EEnemyActionState::EAS_Dead;
}

bool AEnemyBase::IsEngaged()
{
	return EnemyState == EEnemyActionState::EAS_Engaged;
}

void AEnemyBase::ClearPatrolTimer()
{
	GetWorldTimerManager().ClearTimer(PatrolTimer);
}

//combat

void AEnemyBase::Attack()
{
	Super::Attack();
	if (AttackTarget == nullptr) return;
	EnemyState = EEnemyActionState::EAS_Engaged; // attack montage is playing
	PlayAttackMontage();
}

// Called by the AttackEnd anim notify in the enemy's attack montage (via ABP_Alien)
void AEnemyBase::AttackEnd()
{
	if (IsDead()) return;
	EnemyState = EEnemyActionState::EAS_NoState; // free to decide again: attack, chase or patrol
	CheckAttackTarget();
}

void AEnemyBase::SetAttackTimer()
{
	EnemyState = EEnemyActionState::EAS_Attacking;
	const float AttackTime= FMath::RandRange(AttackMin,AttackMax);
	GetWorldTimerManager().SetTimer(AttackTimer,this, &AEnemyBase::Attack, AttackTime);
	
}

void AEnemyBase::ClearAttackTimer()
{
	GetWorldTimerManager().ClearTimer(AttackTimer);
}

