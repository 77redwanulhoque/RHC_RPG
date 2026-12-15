// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Characters/CharacterBase.h"
#include "Characters/CharacterTypes.h"
#include "Perception/AIPerceptionTypes.h"
#include "EnemyBase.generated.h"

class AAIController;
class AWeapon;
class UAIPerceptionComponent;
class UAISenseConfig_Sight;
class UHealthBarWidgetComponent;

UCLASS()
class RHC_RPG_API AEnemyBase : public ACharacterBase
{
	GENERATED_BODY()

public:
	AEnemyBase();
	virtual void Tick(float DeltaTime) override;
	

	/** IOnHitInterface / damage */
	virtual void WhenGetHit_Implementation(const FVector& ImpactPoint,  AActor* AttackedBy) override;
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;
	virtual void Destroyed() override;

protected:
	virtual void BeginPlay() override;

	/** ACharacterBase overrides */
	virtual void Attack() override;
	virtual void AttackEnd() override;
	virtual bool CanAttack() override;
	virtual void HandleDamage(float DamageAmount) override;
	virtual void OnDeath() override;
	
	/** Montage PLay */
	virtual int32 PlayDeathMontage() override;

	/** AI navigation */
	void CheckAttackTarget();
	void CheckPatrolTarget();
	bool IsInTargetRange(AActor* TargetActor, double RangeRadius);
	void MoveToTarget(AActor* TargetActor, float AcceptanceRadius = 10.f);
	AActor* ChoosePatrolTarget();

	/** AI perception callback */
	UFUNCTION()
	void OnTargetPerceived(AActor* SensedActor, FAIStimulus Stimulus);

	/** Read by the Anim Blueprint */
	UPROPERTY(BlueprintReadOnly, Category = Montage)
	TEnumAsByte<EDeathposes> Deathpose;

	UPROPERTY(BlueprintReadOnly)
	AActor* AttackTarget;

	/** AI navigation */
	UPROPERTY()
	AAIController* EnemyController;

	UPROPERTY(EditAnywhere, Category = "AI Navigation")
	AActor* PatrolTarget;

	UPROPERTY(EditAnywhere, Category = "AI Navigation")
	TArray<AActor*> PatrolTargets;
	
	UPROPERTY(EditAnywhere, Category = "AI Navigation")
	float LifeSpan=3.f;

private:
	/** AI behaviour */
	void StartPatrol();
	void ChasePlayer();
	void LoseInterest();

	/** AI state queries */
	bool IsOutsideCombatRange();
	bool IsOutsideAttackRange();
	bool IsInAttackRange();
	bool IsChasingTarget();
	bool IsAttackingTarget();
	bool IsEngaged();
	bool IsDead();

	/** Patrol */
	void OnPatrolTimerEnd();
	void ClearPatrolTimer();
	float SetPatrolWaitRange(float min, float max);

	/** Combat */
	void SetAttackTimer();
	void ClearAttackTimer();
	void SpawnDefaultWeapon();

	/** Health bar */
	void ShowHealthBar();
	void HideHealthBar();

	/** Perception */
	void ApplySightSettings();

	/** Components */
	UPROPERTY(VisibleAnywhere)
	UHealthBarWidgetComponent* HealthBarWidget;

	UPROPERTY(VisibleAnywhere)
	UAIPerceptionComponent* AIPerception;

	UPROPERTY()
	UAISenseConfig_Sight* SightConfig;

	/** State */
	UPROPERTY(BlueprintReadOnly, Category = "AI Navigation", meta = (AllowPrivateAccess = true))
	EEnemyActionState EnemyState = EEnemyActionState::EAS_Patroling;

	/** Weapon */
	UPROPERTY(EditAnywhere)
	TSubclassOf<AWeapon> WeaponClass;

	/** Movement */
	UPROPERTY(EditAnywhere, Category = "Movement")
	float WalkingSpeed = 200.f;

	UPROPERTY(EditAnywhere, Category = "AI Navigation")
	float ChaseSpeed = 300.f;

	/** Ranges */
	UPROPERTY(EditAnywhere, Category = "AI Navigation")
	double PatrolRadius = 200.f;

	UPROPERTY(EditAnywhere, Category = "AI Navigation")
	double AttackRadius = 150.f;

	/** How close (capsule edge to capsule edge) the enemy gets before it stops chasing. Keep it small enough that it ends up inside AttackRadius. */
	UPROPERTY(EditAnywhere, Category = "AI Navigation")
	float ChaseAcceptanceRadius = 50.f;

	/** Perception (sight) */
	UPROPERTY(EditAnywhere, Category = "AI Perception", meta = (ClampMin = "0.0", Units = "cm"))
	float SightRadius = 1500.f;

	UPROPERTY(EditAnywhere, Category = "AI Perception", meta = (ClampMin = "0.0", Units = "cm"))
	float LoseSightRadius = 1667.f;

	UPROPERTY(EditAnywhere, Category = "AI Perception", meta = (ClampMin = "0.0", ClampMax = "180.0", Units = "deg"))
	float SightHalfAngle = 45.f;

	/** Timers */
	FTimerHandle PatrolTimer;
	FTimerHandle AttackTimer;

	UPROPERTY(EditAnywhere, Category = Combat)
	float AttackMin = 0.f;

	UPROPERTY(EditAnywhere, Category = Combat)
	float AttackMax = 2.f;
	
	UPROPERTY(EditAnywhere, Category = Patrol)
	float PatrolWaitMin = 0.f;
	
	UPROPERTY(EditAnywhere, Category = Patrol)
	float PatrolWaitMax = 3.f;
};
