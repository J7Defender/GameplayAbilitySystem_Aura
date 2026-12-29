// Copyright Druid Mechanics

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/AuraDamageGameplayAbility.h"
#include "GameplayEffect.h"
#include "AuraFrostNova.generated.h"

class UNiagaraSystem;
class USoundBase;
class UAnimMontage;

UCLASS()
class AURA_API UAuraFrostNovaCost : public UGameplayEffect
{
	GENERATED_BODY()
public:
	UAuraFrostNovaCost();
};

UCLASS()
class AURA_API UAuraFrostNova : public UAuraDamageGameplayAbility
{
	GENERATED_BODY()
public:
	UAuraFrostNova();
	virtual void GetDisplayInfo(int32 Level, FAuraAbilityDisplayInfo& OutInfo) const override;

	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData) override;
protected:
	UPROPERTY(EditDefaultsOnly, Category = "Frost Nova", meta = (ClampMin = "0.0"))
	float FrostNovaRadius = 400.f;

	UPROPERTY(EditDefaultsOnly, Category = "Frost Nova|Presentation")
	TObjectPtr<UAnimMontage> CastMontage;

	UPROPERTY(EditDefaultsOnly, Category = "Frost Nova|Presentation")
	TObjectPtr<UNiagaraSystem> NovaEffect;

	UPROPERTY(EditDefaultsOnly, Category = "Frost Nova|Presentation")
	TObjectPtr<USoundBase> CastSound;

	UPROPERTY(EditDefaultsOnly, Category = "Frost Nova|Presentation")
	float EffectZOffset = 0.f;
};
UCLASS()
class AURA_API UAuraFrostNovaChill : public UGameplayEffect
{
	GENERATED_BODY()
public:
	UAuraFrostNovaChill();
};
