// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "NiagaraComponent.h"
#include "Interfaces/PickupInterface.h"
#include "Item.generated.h"


class USphereComponent;
enum class EItemState : uint8
{
	EIS_Hovering,
	EIS_Equippeed
};

UCLASS()
class RHC_RPG_API AItem : public AActor
{
	GENERATED_BODY()
	
public:	

	AItem(const FObjectInitializer& ObjectInitializer);
	virtual void Tick(float DeltaTime) override;
	

protected:
	virtual void BeginPlay() override;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UMeshComponent* ItemMesh; 
	
	UFUNCTION(BlueprintPure)
	float TransformedSin();

	UFUNCTION(BlueprintPure)
	float TransformedCos();
	
	template<typename T>
	T Avg(T First, T Second);
	
	UFUNCTION()
	virtual void OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult & SweepResult);
	
	UFUNCTION()
	virtual void OnSphereEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
	
	EItemState ItemState=EItemState::EIS_Hovering;
	
	UPROPERTY(VisibleAnywhere)
	USphereComponent* Sphere;
	
	UPROPERTY(EditAnywhere)
	class UNiagaraComponent* NSItemAffects;

	virtual void SpawnPickupEffect();
	virtual void SpawnPickupSound();

	UPROPERTY(EditAnywhere)
	class UNiagaraSystem* PickupEffect;
	
	UPROPERTY(EditAnywhere)
	class USoundBase* PickupSound;
	
	

	
private:
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true));
	float RunningTime;

	UPROPERTY(EditAnywhere)
	float Amplitude = 0.25f;

	UPROPERTY(EditAnywhere)
	float TimeConstant = 5.f;
	
	
};

template <typename T>
T AItem::Avg(T First, T Second)
{
	return T(First+Second/2);
}
