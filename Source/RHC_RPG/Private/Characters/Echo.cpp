// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/Echo.h"

#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GroomComponent.h"
#include "Items/Item.h"
#include "Items/Weapons/Weapon.h"
#include "Animation/AnimMontage.h"
#include "Components/BoxComponent.h"


// Sets default values
AEcho::AEcho()
{
	PrimaryActorTick.bCanEverTick = true;
	
	bUseControllerRotationPitch=false;
	bUseControllerRotationYaw=false;
	bUseControllerRotationRoll=false;
	
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 400.f, 0.f);
	
	
	//camera boom/spring arm
	CameraBoom=CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArmComponent"));
	CameraBoom->SetupAttachment(GetRootComponent());
	CameraBoom->TargetArmLength = 300.0f;
	
	//attaching camera to spring arm
	ViewCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	ViewCamera->SetupAttachment(CameraBoom);
	
	//adding hair
	Hair = CreateDefaultSubobject<UGroomComponent>(TEXT("Hair"));
	Hair->SetupAttachment(GetMesh());
	Hair->AttachmentName = FString("head");

	Eyebrows = CreateDefaultSubobject<UGroomComponent>(TEXT("Eyebrows"));
	Eyebrows->SetupAttachment(GetMesh());
	Eyebrows->AttachmentName = FString("head");
	
	

}


void AEcho::BeginPlay()
{
	Super::BeginPlay();
	
}


void AEcho::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}


void AEcho::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	PlayerInputComponent->BindAxis(FName("MoveForward"), this, &AEcho::MoveForward);
	PlayerInputComponent->BindAxis(FName("MoveRight"), this, &AEcho::MoveRight);
	PlayerInputComponent->BindAxis(FName("Turn"), this, &AEcho::Turn);
	PlayerInputComponent->BindAxis(FName("LookUp"), this, &AEcho::LookUp);
	
	PlayerInputComponent->BindAction(FName("Jump"), IE_Pressed, this, &ACharacter::Jump);
	PlayerInputComponent->BindAction(FName("Equip"),IE_Pressed,this,&AEcho::EKeyPressed );
	PlayerInputComponent->BindAction(FName("Attack"),IE_Pressed,this,&AEcho::Attack );

}



void AEcho::MoveForward(float AxisValue)
{
	if (ActionState!=ECharacterActionState::EAS_UnOccupied) return;
	if (Controller && (AxisValue != 0.0f))
	{
		//finding out which way is the camera looking
		const FRotator ControlRotation=GetControlRotation(); //Getting the controller rotation
		const FRotator YawRotation(0.f,ControlRotation.Yaw,0.f); // as need the direction based on YAW
		const FVector RelativeForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X); //X is the vector the controller is looking in
		AddMovementInput(RelativeForwardDirection,AxisValue);
	}
}

void AEcho::MoveRight(float AxisValue)
{
	if (ActionState!=ECharacterActionState::EAS_UnOccupied) return;
	if (Controller && (AxisValue != 0.0f))
	{
		//finding out which way is right	
		const FRotator ControlRotation=GetControlRotation();
		const FRotator YawRotation(0.f,ControlRotation.Yaw,0.f);
		const FVector RelativeRightDirection=FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);//Y is the Right Vector
		AddMovementInput(RelativeRightDirection,AxisValue);
	}
}

void AEcho::Turn(float AxisValue)
{
	AddControllerYawInput(AxisValue);
}

void AEcho::LookUp(float AxisValue)
{
	AddControllerPitchInput(AxisValue);
}

void AEcho::EKeyPressed()
{
	AWeapon* OverlappingWeapon=Cast<AWeapon>(OverlappedItem);
	
	if (OverlappingWeapon)
	{
		OverlappingWeapon->EquiItem(GetMesh(), FName("S_r_sword"),this,this);
		CharacterStates = ECharacterStates::ECS_EquippedOneHandedWeapon;
		EquippedWeapon = OverlappingWeapon;
		OverlappedItem = nullptr;   // stop treating the held sword as a pickup
		UE_LOG(LogTemp, Warning, TEXT("Sword Equipped"));
	}
	else
	{
		if (CanUnequip())
		{
			PlayEquipMontage(FName("UnEquip"));
			CharacterStates=ECharacterStates::ECS_Unequipped;
			ActionState=ECharacterActionState::EAS_Equipping;
			UE_LOG(LogTemp, Warning, TEXT("EQUIP MONTAGE Played"));
		}
		else if (CanEquip())
		{
			PlayEquipMontage(FName("Equip"));
			CharacterStates=ECharacterStates::ECS_EquippedOneHandedWeapon;
			ActionState=ECharacterActionState::EAS_Equipping;
			UE_LOG(LogTemp, Warning, TEXT("UNEQUIP MONTAGE Played"));
		}
	}
		
	
}

void AEcho::Attack()
{
		
	if (CanAttack())
	{
		PlayAttackMontage();
		ActionState=ECharacterActionState::EAS_Attacking;
	}
}
bool AEcho::CanAttack()
{
	return ActionState==ECharacterActionState::EAS_UnOccupied && CharacterStates!=ECharacterStates::ECS_Unequipped;	
}



bool AEcho::CanUnequip()
{
	return	ActionState==ECharacterActionState::EAS_UnOccupied && 
			CharacterStates!=ECharacterStates::ECS_Unequipped;
			
}

bool AEcho::CanEquip()
{
	return	ActionState==ECharacterActionState::EAS_UnOccupied &&
			CharacterStates==ECharacterStates::ECS_Unequipped&&
			EquippedWeapon;		
}



//Attack Montage
void AEcho::PlayAttackMontage()
{
	UAnimInstance* AnimInstance=GetMesh()->GetAnimInstance();
	if (AnimInstance && AttackMontage)
	{
		AnimInstance->Montage_Play(AttackMontage);
		const int32 Selection= FMath::RandRange(0,2);
		FName SectionName =FName();
		switch (Selection)
		{
		case 0:
			SectionName=FName("Attack1");
			break;
		case 1:
			SectionName=FName("Attack2");
			break;
		case 2:
			SectionName=FName("Attack3");
			break;	
		}
		AnimInstance->Montage_JumpToSection(SectionName,AttackMontage);
	}
}

// Equip or Unequip Montage
void AEcho::PlayEquipMontage(const FName& SectionName)
{
	UAnimInstance* AnimInstance=GetMesh()->GetAnimInstance();
	if (AnimInstance && EquipMontage)
	{
		AnimInstance->Montage_Play(EquipMontage);
		AnimInstance->Montage_JumpToSection(SectionName,EquipMontage);
		
	}
}
void AEcho::DisarmWeapon()
{
	if (EquippedWeapon)
	{
		EquippedWeapon->AttachMeshToSocket(GetMesh(),FName("S_SpineSword"));
		
	}
		
}

void AEcho::ArmWeapon()
{
	if (EquippedWeapon)
	{
		EquippedWeapon->AttachMeshToSocket(GetMesh(),FName("S_r_sword"));
	}
}

void AEcho::FinishedEquipping()
{
	ActionState=ECharacterActionState::EAS_UnOccupied;

}

void AEcho::AttackEnd()
{
	ActionState=ECharacterActionState::EAS_UnOccupied;
}

void AEcho::SetBladeCollisionEnabled(ECollisionEnabled::Type CollisionType)
{
	if (EquippedWeapon && EquippedWeapon->GetWeaponCollisioBox())
	{
		EquippedWeapon->GetWeaponCollisioBox()->SetCollisionEnabled(CollisionType);
		EquippedWeapon->IgnoreActors.Empty();
	}
}






