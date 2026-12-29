// Copyright Druid Mechanics

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "AuraGameplayAbility.generated.h"

class UTexture2D;

USTRUCT(BlueprintType)
struct FAuraAbilityDisplayInfo
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Ability")
	TSubclassOf<UGameplayAbility> AbilityClass;
	UPROPERTY(BlueprintReadOnly, Category = "Ability")
	FText DisplayName;
	UPROPERTY(BlueprintReadOnly, Category = "Ability")
	FText Description;
	UPROPERTY(BlueprintReadOnly, Category = "Ability")
	FText Tooltip;
	UPROPERTY(BlueprintReadOnly, Category = "Ability")
	TObjectPtr<UTexture2D> Icon = nullptr;
	UPROPERTY(BlueprintReadOnly, Category = "Ability")
	FGameplayTag InputTag;
	UPROPERTY(BlueprintReadOnly, Category = "Ability")
	FText InputLabel;
	UPROPERTY(BlueprintReadOnly, Category = "Ability")
	int32 Level = 0;
	UPROPERTY(BlueprintReadOnly, Category = "Ability")
	TMap<FGameplayTag, float> DamageByType;
	UPROPERTY(BlueprintReadOnly, Category = "Ability")
	float ManaCost = 0.f;
	UPROPERTY(BlueprintReadOnly, Category = "Ability")
	bool bManaCostKnown = true;
	UPROPERTY(BlueprintReadOnly, Category = "Ability")
	float Cooldown = 0.f;
	UPROPERTY(BlueprintReadOnly, Category = "Ability")
	bool bCooldownKnown = true;
	UPROPERTY(BlueprintReadOnly, Category = "Ability")
	float Radius = 0.f;
	UPROPERTY(BlueprintReadOnly, Category = "Ability")
	float ChillDuration = 0.f;
	UPROPERTY(BlueprintReadOnly, Category = "Ability")
	bool bHasEnoughMana = false;
	UPROPERTY(BlueprintReadOnly, Category = "Ability")
	bool bOnCooldown = false;
	UPROPERTY(BlueprintReadOnly, Category = "Ability")
	float CooldownRemaining = 0.f;
	UPROPERTY(BlueprintReadOnly, Category = "Ability")
	float ActiveCooldownDuration = 0.f;
	UPROPERTY(BlueprintReadOnly, Category = "Ability")
	float CooldownFraction = 0.f;
};

/**
 * 
 */
UCLASS()
class AURA_API UAuraGameplayAbility : public UGameplayAbility
{
	GENERATED_BODY()
public:

	UPROPERTY(EditDefaultsOnly, Category="Input")
	FGameplayTag StartupInputTag;

	UPROPERTY(EditDefaultsOnly, Category = "Ability", meta = (ClampMin = "1"))
	int32 StartupAbilityLevel = 1;

	virtual void GetDisplayInfo(int32 Level, FAuraAbilityDisplayInfo& OutInfo) const;

protected:
	UPROPERTY(EditDefaultsOnly, Category = "Ability|UI")
	FText DisplayName;
	UPROPERTY(EditDefaultsOnly, Category = "Ability|UI", meta = (MultiLine = true))
	FText Description;
	UPROPERTY(EditDefaultsOnly, Category = "Ability|UI")
	TObjectPtr<UTexture2D> Icon;
};
