// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Interfaces/OnHitInterface.h"
#include "CharacterBase.generated.h"


class AWeapon;
class UAnimMontage;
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
	

protected:
	
	virtual void BeginPlay() override;
	
	virtual void Attack();
	virtual void OnDeath();
	virtual bool CanAttack();
	UFUNCTION(BlueprintCallable)
	virtual void AttackEnd();
	void DirectionalHitReact(const FVector& ImpactPoint);
	
	//Play Montage Function
	virtual void PlayAttackMontage();
	void PlayHitReactMontage( const FName& SectionName);
	
	UPROPERTY(VisibleInstanceOnly, Category = Weapon)
	AWeapon* EquippedWeapon;
	//Components
	UPROPERTY(VisibleAnywhere)
	class UAttributeComponent* Attributes;
	
	//Variables
	UPROPERTY(EditDefaultsOnly, Category=Montage)
	UAnimMontage* AttackMontage;
	UPROPERTY(EditDefaultsOnly, Category=Montage)
	UAnimMontage* OnHitMontage;
	UPROPERTY(EditDefaultsOnly, Category=Montage)
	UAnimMontage* OnDeathMontage;
	UPROPERTY(EditAnywhere, Category=Sound)
	USoundBase* OnHitSound;
	UPROPERTY(EditAnywhere, Category=VFX)
	UNiagaraSystem* BloodSplatter;

};
