#pragma once

UENUM(BlueprintType)
enum class ECharacterStates : uint8
{
	ECS_Unequipped UMETA(DisplayName = "Unequipped"),
	ECS_EquippedOneHandedWeapon UMETA(DisplayName = "Equipped OneHanded"),
	ECS_EquippedTwoHandedWeapon UMETA(DisplayName = "Equipped TwoHanded")
};


UENUM(BlueprintType)
enum class ECharacterActionState : uint8
{
	EAS_UnOccupied UMETA(DisplayName = "UnOccupied"),
	EAS_hitReaction UMETA(DisplayName = "HitReaction"),
	EAS_Attacking UMETA(DisplayName = "Attacking"),
	EAS_Equipping UMETA(DisplayName = "Equipping"),
	EAS_Dodging UMETA(DisplayName = "Dodging"),
	EAS_Dead UMETA(DisplayName = "Dead")	
};
UENUM(BlueprintType)
enum EDeathposes	
{
	EDP_Death1 UMETA(DisplayName = "Death1"),
	EDP_Death2 UMETA(DisplayName = "Death2"),
	EDP_Death3 UMETA(DisplayName = "Death3"),
	EDP_Death4 UMETA(DisplayName = "Death4"),
	EDP_MAX UMETA(DisplayName = "DefaultMax"),
};
UENUM(BlueprintType)
enum class EEnemyActionState : uint8
{
	EAS_NoState UMETA(DisplayName = "NoState"),
	EAS_Dead UMETA(DisplayName = "Dead"),
	EAS_Patroling UMETA(DisplayName = "Patroling"),
	EAS_Chasing UMETA(DisplayName = "Chasing"),
	EAS_Attacking UMETA(DisplayName = "Attacking"),
	EAS_Engaged UMETA(DisplayName = "Engaged")
	
};