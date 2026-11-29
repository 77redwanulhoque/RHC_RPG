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
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "Items/Weapons/Weapon.h"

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

void AEnemyBase::BeginPlay()
{
	Super::BeginPlay();
	if (HealthBarWidget)
	{
		HealthBarWidget->SetVisibility(false);
	}
	EnemyController= Cast<AAIController>(GetController());
	GetCharacterMovement()->MaxWalkSpeed = WalkingSpeed;
	MoveToTarget(PatrolTarget);
	if (AIPerception)
	{
		ApplySightSettings();
		AIPerception->OnTargetPerceptionUpdated.AddDynamic(this, &AEnemyBase::OnTargetPerceived);
	}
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


void AEnemyBase::ApplySightSettings()
{
	if (!AIPerception || !SightConfig) return;
	SightConfig->SightRadius = SightRadius;
	SightConfig->LoseSightRadius = FMath::Max(LoseSightRadius, SightRadius);
	SightConfig->PeripheralVisionAngleDegrees = SightHalfAngle;
	AIPerception->ConfigureSense(*SightConfig);
}
void AEnemyBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (EnemyState> EEnemyActionState::EAS_Patroling)
	{
		CheckAttackTarget();
	}
	else
	{
		CheckPatrolTarget();
	}
	
}
void AEnemyBase::CheckAttackTarget()
{
	if (!IsInTargetRange(AttackTarget, SightRadius))
	{
		// Outside sight radius, lose interest
		LoseInterest();
		UE_LOG(LogTemp, Warning, TEXT("Lose Interest"));
	}
	else if (!IsInTargetRange(AttackTarget, AttackRadius) && EnemyState != EEnemyActionState::EAS_Chasing)
	{
		// Outside attack range, chase character
		ChasePlayer();
	}
	else if (IsInTargetRange(AttackTarget, AttackRadius) && EnemyState != EEnemyActionState::EAS_Attacking)
	{
		// Inside attack range, attack character
		AttackPlayer();
	}

}

void AEnemyBase::ChasePlayer()
{
	EnemyState = EEnemyActionState::EAS_Chasing;
	GetWorldTimerManager().ClearTimer(PatrolTimer);
	GetCharacterMovement()->MaxWalkSpeed = RunningSpeed;
	MoveToTarget(AttackTarget);
	UE_LOG(LogTemp, Warning, TEXT("Chase Player"));
}

void AEnemyBase::AttackPlayer()
{
	EnemyState = EEnemyActionState::EAS_Attacking;
	// TODO: Attack montage
	UE_LOG(LogTemp, Warning, TEXT("Attack"));
}

void AEnemyBase::LoseInterest()
{
	AttackTarget = nullptr;
	if (HealthBarWidget)
	{
		HealthBarWidget->SetVisibility(false);
	}
	EnemyState = EEnemyActionState::EAS_Patroling;
	GetCharacterMovement()->MaxWalkSpeed = WalkingSpeed;
	MoveToTarget(PatrolTarget);
}

void AEnemyBase::CheckPatrolTarget()
{
	if (IsInTargetRange(PatrolTarget, PatrolRadius))
	{
		PatrolTarget= ChoosePatrolTarget();
		GetWorldTimerManager().SetTimer(PatrolTimer,this, &AEnemyBase::OnPatrolTimerEnd,SetPatrolWaitRange(3.f,10.f));
	}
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
		MoveRequest.SetGoalActor(TargetActor);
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

void AEnemyBase::OnTargetPerceived(AActor* SensedActor, FAIStimulus Stimulus)
{
	if (EnemyState != EEnemyActionState::EAS_Patroling) return;
	if (!Stimulus.WasSuccessfullySensed()) return; // fired when sight is lost too
	APawn* SeenPawn = Cast<APawn>(SensedActor);
	if (SeenPawn && SeenPawn->ActorHasTag(FName("Player")))
	{
		AttackTarget = SeenPawn;
		ChasePlayer();
	}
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

//Taking Damage When Hit
float AEnemyBase::TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser)
{
	if (Attributes && HealthBarWidget)
	{
		Attributes->ReceiveDamage(DamageAmount);
		HealthBarWidget->SetHealthBarPercentage(Attributes->GetHealthPercentage());
	
	}
	AttackTarget=EventInstigator->GetPawn();
	ChasePlayer();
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

