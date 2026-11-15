// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Items/Item.h"
#include "Weapon.generated.h"

class USkeletalMeshComponent;
class UBoxComponent;
class USoundBase;


/**
 * 
 */
UCLASS()
class RHC_RPG_API AWeapon : public AItem
{
	GENERATED_BODY()
	
public:
	AWeapon(const FObjectInitializer& ObjectInitializer);
	void AttachMeshToSocket(USceneComponent* InParent, FName InSocketName);
	void EquiItem(USceneComponent* InParent, FName InSocketName, AActor* WeaponOwner, APawn* WeaponInstigator);
	TArray<AActor*> IgnoreActors;
	
protected:
	virtual void BeginPlay() override;
	virtual void OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult & SweepResult) override;
	virtual void OnSphereEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex) override;
	UFUNCTION()
	void OnBoxOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult & SweepResult);
	
	UFUNCTION(BlueprintImplementableEvent)
	void CreateFields(const FVector& FliedLocation);
private:
	UPROPERTY(EditAnywhere, Category="Weapon Properties")
	USoundBase* EquipSound;
	
	UPROPERTY(EditAnywhere, Category="Weapon Properties")
	UBoxComponent* WeaponCollisionBox;
	
	UPROPERTY(VisibleAnywhere, Category="Weapon Properties")
	USceneComponent* BladeStartLocation;
	UPROPERTY(VisibleAnywhere, Category="Weapon Properties")
	USceneComponent* BladeEndLocation;
	
	UPROPERTY(EditAnywhere, Category="Weapon Properties")
	float DamageToCause=20.f;
public:	
	FORCEINLINE UBoxComponent* GetWeaponCollisioBox() const { return WeaponCollisionBox; }
	FORCEINLINE USkeletalMeshComponent* GetWeaponMesh() const { return Cast<USkeletalMeshComponent>(ItemMesh); }
	
	
	
};
