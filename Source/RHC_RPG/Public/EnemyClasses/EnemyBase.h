// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Characters/CharacterTypes.h"
#include "Characters/CharacterBase.h"
#include "Perception/AIPerceptionTypes.h"
#include "EnemyBase.generated.h"


class UAIPerceptionComponent;
class UAISenseConfig_Sight;
UCLASS()
class RHC_RPG_API AEnemyBase : public ACharacterBase
{
	GENERATED_BODY()

public:
	
	AEnemyBase();
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual void WhenGetHit_Implementation(const FVector& ImpactPoint) override;
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser)override;
	virtual void Destroyed() override;

protected:

	virtual void BeginPlay() override;
	
	//AI Navigation
	void CheckAttackTarget();
	void LoseInterest();
	void ChasePlayer();
	void AttackPlayer();
	void CheckPatrolTarget();
	virtual void OnDeath() override;
	bool IsInTargetRange(AActor* TargetActor, double RangeRadius);
	void MoveToTarget(AActor* TargetActor);
	AActor* ChoosePatrolTarget();
	
	UFUNCTION()
	void OnTargetPerceived(AActor* SensedActor, FAIStimulus Stimulus);
	

	
	UPROPERTY(BlueprintReadOnly, Category=Montage)
	EDeathposes Deathpose= EDeathposes::EDP_Alive;
	
	UPROPERTY(BlueprintReadOnly)
	AActor* AttackTarget;	
	
	//NPC Navigation
	UPROPERTY()
	class AAIController* EnemyController;
	
	UPROPERTY(EditAnywhere, Category = "AI Navigation")
	AActor* PatrolTarget;

	UPROPERTY(EditAnywhere, Category = "AI Navigation")
	TArray<AActor*> PatrolTargets;
	

	
private:
	//Movement
	UPROPERTY(EditAnywhere, Category = "Movement")
	float WalkingSpeed = 200.f;
	UPROPERTY(EditAnywhere, Category = "Movement")
	float RunningSpeed = 400.f;
	
	UPROPERTY(VisibleAnywhere)
	class UHealthBarWidgetComponent* HealthBarWidget;;
	
	UPROPERTY(VisibleAnywhere)
	UAIPerceptionComponent* AIPerception;

	UPROPERTY()
	UAISenseConfig_Sight* SightConfig;
	
	
	//NPC Navigation
	UPROPERTY(EditAnywhere, Category=Combat)
	double CombatRadius = 300.0;
	UPROPERTY(EditAnywhere, Category="AI Navigation")
	double PatrolRadius = 200.f;
	UPROPERTY(EditAnywhere, Category="AI Navigation")
	double AttackRadius = 150.f;

	//AI Perception (Sight)
	UPROPERTY(EditAnywhere, Category="AI Perception", meta=(ClampMin="0.0", Units="cm"))
	float SightRadius = 1500.f;
	
	UPROPERTY(EditAnywhere, Category="AI Perception", meta=(ClampMin="0.0", Units="cm"))
	float LoseSightRadius = 1667.f;
	
	UPROPERTY(EditAnywhere, Category="AI Perception", meta=(ClampMin="0.0", ClampMax="180.0", Units="deg"))
	float SightHalfAngle = 45.f;

	void ApplySightSettings();

	FTimerHandle PatrolTimer;
	void OnPatrolTimerEnd();
	float SetPatrolWaitRange(float min, float max);
	
	UPROPERTY(BlueprintReadOnly, Category="AI Navigation", meta=(AllowPrivateAccess=true))
	EEnemyActionState EnemyState= EEnemyActionState::EAS_Patroling;
	
	//Weapon
	UPROPERTY(EditAnywhere)
	TSubclassOf<class AWeapon> WeaponClass;
};