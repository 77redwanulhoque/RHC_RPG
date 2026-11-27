// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Characters/CharacterBase.h"
#include "Characters/CharacterTypes.h"
#include "Echo.generated.h"

class USpringArmComponent;
class UCameraComponent;
class USkeletalMeshComponent;
class UGroomComponent;

class AItem;
class UAnimMontage;



UCLASS()
class RHC_RPG_API AEcho : public ACharacterBase
{
	GENERATED_BODY()

public:
	AEcho();
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	

protected: 
	
	virtual void BeginPlay() override;
	
	//Movement inputs callbacks
	void MoveForward(float AxisValue);
	void MoveRight(float AxisValue);
	void Turn(float AxisValue);
	void LookUp(float AxisValue);
	void EKeyPressed();
	virtual void Attack() override;
	
	//Play  Attack Montage Function
	virtual void PlayAttackMontage() override;
	virtual void AttackEnd() override;
	virtual bool CanAttack() override;
	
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
	
	UPROPERTY(EditDefaultsOnly, Category=Montage)
	UAnimMontage* EquipMontage;
	
	
public:
	FORCEINLINE void SetOverlappedItem(AItem* Item){OverlappedItem = Item;}
	FORCEINLINE ECharacterStates GetCharacterStates() const {return CharacterStates;}

};
