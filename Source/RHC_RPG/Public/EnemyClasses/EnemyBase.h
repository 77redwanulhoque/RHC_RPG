// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Characters/CharacterTypes.h"
#include "GameFramework/Character.h"
#include "Interfaces/OnHitInterface.h"
#include "EnemyBase.generated.h"

class UAnimMontage;
class USoundBase;
class UNiagaraSystem;
UCLASS()
class RHC_RPG_API AEnemyBase : public ACharacter, public IOnHitInterface
{
	GENERATED_BODY()

public:
	
	AEnemyBase();
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	void DirectionalHitReact(const FVector& ImpactPoint);
	virtual void WhenGetHit_Implementation(const FVector& ImpactPoint) override;
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser)override;

protected:

	virtual void BeginPlay() override;
	void CheckAttackTarget();
	void CheckPatrolTarget();
	void OnDeath();
	bool IsInTargetRange(AActor* TargetActor, double RangeRadius);
	void MoveToTarget(AActor* TargetActor);
	AActor* ChoosePatrolTarget();
	
	//Anim Montage Function
	void PlayHitReactMontage( const FName& SectionName);
	
	UPROPERTY(BlueprintReadOnly, Category=Montage)
	EDeathposes Deathpose= EDeathposes::EDP_Alive;
	
	UPROPERTY(BlueprintReadOnly)
	AActor* AttackTarget;	
	
	//NPC Navigation
	UPROPERTY()
	class AAIController* EnemyController;

	// Current patrol target
	UPROPERTY(EditAnywhere, Category = "AI Navigation")
	AActor* PatrolTarget;

	UPROPERTY(EditAnywhere, Category = "AI Navigation")
	TArray<AActor*> PatrolTargets;
	
private:
	
	UPROPERTY(VisibleAnywhere)
	class UAttributeComponent* Attributes;
	
	UPROPERTY(VisibleAnywhere)
	class UHealthBarWidgetComponent* HealthBarWidget;;
	
	//Animation Montages Var
	UPROPERTY(EditDefaultsOnly, Category=Montage)
	UAnimMontage* OnHitMontage;
	
	UPROPERTY(EditDefaultsOnly, Category=Montage)
	UAnimMontage* OnDeathMontage;
	
	UPROPERTY(EditAnywhere, Category=Sound)
	USoundBase* OnHitSound;
	
	UPROPERTY(EditAnywhere, Category=VFX)
	UNiagaraSystem* BloodSplatter;
	
	UPROPERTY(EditAnywhere, Category=Combat)
	double CombatRadius = 300.0;
	UPROPERTY(EditAnywhere, Category="AI Navigation")
	double PatrolRadius = 200.f;
	
	FTimerHandle PatrolTimer;
	void OnPatrolTimerEnd();
	float SetPatrolWaitRange(float min, float max);
	
};