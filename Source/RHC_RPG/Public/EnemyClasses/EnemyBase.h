// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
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

protected:

	virtual void BeginPlay() override;
	
	//Anim Montage Function
	void PlayHitReactMontage( const FName& SectionName);
	
private:
	//Animation Montages Var
	UPROPERTY(EditDefaultsOnly, Category=Montage)
	UAnimMontage* OnHitMontage;
	
	UPROPERTY(EditAnywhere, Category=Sound)
	USoundBase* OnHitSound;
	
	UPROPERTY(EditAnywhere, Category=VFX)
	UNiagaraSystem* BloodSplatter;
};
