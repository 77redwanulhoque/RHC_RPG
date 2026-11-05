// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Characters/CharacterTypes.h"
#include "Echo.generated.h"

class USpringArmComponent;
class UCameraComponent;
class USkeletalMeshComponent;
class UGroomComponent;

class AItem;
class UAnimMontage;
class AWeapon;


UCLASS()
class RHC_RPG_API AEcho : public ACharacter
{
	GENERATED_BODY()

public:
	AEcho();
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
	UFUNCTION(BlueprintCallable)
	void SetBladeCollisionEnabled(ECollisionEnabled::Type CollisionType);
	

protected: 
	
	virtual void BeginPlay() override;
	
	//Movement inputs callbacks
	void MoveForward(float AxisValue);
	void MoveRight(float AxisValue);
	void Turn(float AxisValue);
	void LookUp(float AxisValue);
	void EKeyPressed();
	void Attack();
	
	//Play  Attack Montage Function
	
	void PlayAttackMontage();
	UFUNCTION(BlueprintCallable)
	void AttackEnd();
	bool CanAttack();
	
	//Play  Equip Montage Function
	void PlayEquipMontage( const FName& SectionName);
	bool CanUnequip();
	bool CanEquip();
	
	UFUNCTION(BlueprintCallable)
	void DisarmWeapon();
	UFUNCTION(BlueprintCallable)
	void ArmWeapon();
	UFUNCTION(BlueprintCallable)
	void FinishedEquipping();
	
	
private:
	
	//E States
	ECharacterStates CharacterStates=ECharacterStates::ECS_Unequipped;
	
	UPROPERTY(BlueprintReadWrite, meta=(AllowPrivateAccess=true))
	ECharacterActionState ActionState=ECharacterActionState::EAS_UnOccupied;
	
	UPROPERTY(VisibleAnywhere)
	USpringArmComponent* CameraBoom;

	UPROPERTY(VisibleAnywhere)
	UCameraComponent* ViewCamera;
	
	UPROPERTY(VisibleAnywhere)
	USkeletalMeshComponent* HairMesh;
	
	UPROPERTY(VisibleAnywhere, Category = Hair)
	UGroomComponent* Hair;

	UPROPERTY(VisibleAnywhere, Category = Hair)
	UGroomComponent* Eyebrows;
	
	UPROPERTY(VisibleInstanceOnly, Category = Overlaps)
	AItem* OverlappedItem;
	
	UPROPERTY(VisibleInstanceOnly, Category = Weapon)
	AWeapon* EquippedWeapon;
	
	//Animation Montages
	
	UPROPERTY(EditDefaultsOnly, Category=Montage)
	UAnimMontage* AttackMontage;
	UPROPERTY(EditDefaultsOnly, Category=Montage)
	UAnimMontage* EquipMontage;
	
	
public:
	FORCEINLINE void SetOverlappedItem(AItem* Item){OverlappedItem = Item;}
	FORCEINLINE ECharacterStates GetCharacterStates() const {return CharacterStates;}

};
