// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Characters/CharacterBase.h"
#include "Characters/CharacterTypes.h"
#include "interfaces/PickupInterface.h"
#include "Echo.generated.h"

class USpringArmComponent;
class UCameraComponent;
class USkeletalMeshComponent;
class UGroomComponent;
class ASoul;
class ARewards;
class AItem;
class UAnimMontage;



UCLASS()
class RHC_RPG_API AEcho : public ACharacterBase, public IPickupInterface
{
	GENERATED_BODY()

public:
	AEcho();

	virtual void Jump() override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;
	
	/** Interface */
	virtual void WhenGetHit_Implementation(const FVector& ImpactPoint,  AActor* AttackedBy) override;
	virtual void SetOverlappingItem(class AItem* Item) override;
	virtual void AddSoul(class ASoul* Soul)override;
	virtual void AddGold(class ARewards* Reward)override;

	

protected: 
	
	virtual void BeginPlay() override;
	
	//Movement inputs callbacks
	void MoveForward(float AxisValue);
	void MoveRight(float AxisValue);
	void Turn(float AxisValue);
	void LookUp(float AxisValue);
	void EKeyPressed();
	virtual void Attack() override;
	void Dodge();
	
	//Play  Attack Montage Function
	virtual void AttackEnd() override;
	virtual bool CanAttack() override;
	virtual void DodgeEnd() override;
	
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
	UFUNCTION(BlueprintCallable)
	void EndHitReact();
	void OnDeath() override;
	
	
	
private:
	bool IsUnOccupied();
	
	//Character Components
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
	
	//E States
	ECharacterStates CharacterStates=ECharacterStates::ECS_Unequipped;
	
	UPROPERTY(BlueprintReadWrite, meta=(AllowPrivateAccess=true))
	ECharacterActionState ActionState=ECharacterActionState::EAS_UnOccupied;
	
	//UI
	UPROPERTY()
	class UCharacterOverlay* CharacterOverlay;
	
	void InitializeCharacterOverlay();
	void UpdateHUDHealth();

	
public:
	
	FORCEINLINE ECharacterStates GetCharacterStates() const {return CharacterStates;}
	FORCEINLINE ECharacterActionState GetActionState() const {return ActionState;}

};
