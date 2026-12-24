// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Interfaces/OnHitInterface.h"
#include "CharacterTypes.h"
#include "CharacterBase.generated.h"


class AWeapon;
class UAnimMontage;
class UAttributeComponent;
class USoundBase;
class UNiagaraSystem;

UCLASS()
class RHC_RPG_API ACharacterBase : public ACharacter, public IOnHitInterface
{
	GENERATED_BODY()

public:
	ACharacterBase();
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintCallable)
	void SetBladeCollisionEnabled(ECollisionEnabled::Type CollisionType);

	FORCEINLINE TEnumAsByte<EDeathposes> GetDeathpose() const { return Deathpose; }

protected:
	virtual void BeginPlay() override;
	virtual void WhenGetHit_Implementation(const FVector& ImpactPoint,  AActor* AttackedBy) override;
	void DisableCapsule();
	void DisableMeshCollision();

	/** Combat */
	virtual void Attack();
	virtual bool CanAttack();
	UFUNCTION(BlueprintCallable)
	virtual void AttackEnd();
	virtual void HandleDamage(float DamageAmount);
	virtual void OnDeath();
	bool IsAlive();
	UFUNCTION(BlueprintCallable)
	virtual void DodgeEnd();
	
	UPROPERTY(BlueprintReadOnly, Category= Combat)
	AActor* AttackTarget;
	UPROPERTY(EditAnywhere, Category= Combat)
	double WarpTargetDistance=75.f;

	/** Hit reaction */
	void DirectionalHitReact(const FVector& ImpactPoint);
	void PlayHitSound(const FVector& ImpactPoint);
	void SpawnHitParticles(const FVector& ImpactPoint);

	/** Montages */
	int32 PlayRandomMontageSection(UAnimMontage* Montage, const TArray<FName>& MontageSectionNames);
	void PlayHitReactMontage(const FName& SectionName);
	void PlayMontageSection(UAnimMontage* Montage, const FName& SectionName);
	virtual int32 PlayAttackMontage();
	virtual int32 PlayDeathMontage();
	virtual void PlayDodgeMontage();
	void StopAttackMontage();
	UFUNCTION(BlueprintCallable)
	FVector GetTranslationWarpTarget();
	UFUNCTION(BlueprintCallable)
	FVector GetRotationWarpTarget();
	
	/** Read by the Anim Blueprint */
	UPROPERTY(BlueprintReadOnly, Category = Montage)
	TEnumAsByte<EDeathposes> Deathpose;
	
	

	/** Components */
	UPROPERTY(VisibleAnywhere)
	UAttributeComponent* Attributes;

	/** Weapon */
	UPROPERTY(VisibleInstanceOnly, Category = Weapon)
	AWeapon* EquippedWeapon;

	/** Animation montages */
	UPROPERTY(EditDefaultsOnly, Category = Montage)
	UAnimMontage* AttackMontage;

	UPROPERTY(EditDefaultsOnly, Category = Montage)
	UAnimMontage* OnHitMontage;

	UPROPERTY(EditDefaultsOnly, Category = Montage)
	UAnimMontage* OnDeathMontage;
	
	UPROPERTY(EditDefaultsOnly, Category = Montage)
	UAnimMontage* DodgeMontage;
	
	UPROPERTY(EditDefaultsOnly, Category = Montage)
	TArray<FName> AttackMontageSectionNames;
	UPROPERTY(EditDefaultsOnly, Category = Montage)
	TArray<FName> DeathMontageSectionNames;

private:
	/** Hit effects */
	UPROPERTY(EditAnywhere, Category = Sound)
	USoundBase* OnHitSound;

	UPROPERTY(EditAnywhere, Category = VFX)
	UNiagaraSystem* BloodSplatter;
};
