// Copyright Druid Mechanics


#include "AbilitySystem/AuraAbilitySystemComponent.h"

#include "AuraGameplayTags.h"
#include "AbilitySystem/Abilities/AuraGameplayAbility.h"
#include "AbilitySystem/AuraAttributeSet.h"

void UAuraAbilitySystemComponent::AbilityActorInfoSet()
{
	OnGameplayEffectAppliedDelegateToSelf.AddUObject(this, &UAuraAbilitySystemComponent::ClientEffectApplied);
	
}

void UAuraAbilitySystemComponent::AddCharacterAbilities(const TArray<TSubclassOf<UGameplayAbility>>& StartupAbilities)
{
	for (const TSubclassOf<UGameplayAbility> AbilityClass : StartupAbilities)
	{
		FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(AbilityClass, 1);
		if (const UAuraGameplayAbility* AuraAbility = Cast<UAuraGameplayAbility>(AbilitySpec.Ability))
		{
			AbilitySpec.Level = FMath::Max(1, AuraAbility->StartupAbilityLevel);
			AbilitySpec.DynamicAbilityTags.AddTag(AuraAbility->StartupInputTag);
			GiveAbility(AbilitySpec);
		}
	}
}

void UAuraAbilitySystemComponent::AbilityInputTagHeld(const FGameplayTag& InputTag)
{
	if (!InputTag.IsValid()) return;

	for (FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		if (AbilitySpec.DynamicAbilityTags.HasTagExact(InputTag))
		{
			AbilitySpecInputPressed(AbilitySpec);
			if (!AbilitySpec.IsActive())
			{
				TryActivateAbility(AbilitySpec.Handle);
			}
		}
	}
	
}

void UAuraAbilitySystemComponent::AbilityInputTagReleased(const FGameplayTag& InputTag)
{
	if (!InputTag.IsValid()) return;

	for (FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		if (AbilitySpec.DynamicAbilityTags.HasTagExact(InputTag))
		{
			AbilitySpecInputReleased(AbilitySpec);
		}
	}
}

bool UAuraAbilitySystemComponent::GetAbilityDisplayInfo(TSubclassOf<UAuraGameplayAbility> AbilityClass, FAuraAbilityDisplayInfo& OutInfo) const
{
	OutInfo = FAuraAbilityDisplayInfo();
	if (!AbilityClass) return false;

	for (const FGameplayAbilitySpec& Spec : GetActivatableAbilities())
	{
		const UAuraGameplayAbility* Ability = Cast<UAuraGameplayAbility>(Spec.Ability);
		if (!Ability || !Ability->IsA(AbilityClass.Get())) continue;

		Ability->GetDisplayInfo(Spec.Level, OutInfo);
		const FGameplayTag InputRoot = FGameplayTag::RequestGameplayTag(FName("InputTag"));
		OutInfo.InputTag = FGameplayTag();
		for (const FGameplayTag& Tag : Spec.DynamicAbilityTags)
		{
			if (Tag.MatchesTag(InputRoot))
			{
				OutInfo.InputTag = Tag;
				break;
			}
		}
		OutInfo.bHasEnoughMana = OutInfo.bManaCostKnown &&
			GetNumericAttribute(UAuraAttributeSet::GetManaAttribute()) >= OutInfo.ManaCost;

		if (const FGameplayTagContainer* CooldownTags = Ability->GetCooldownTags(); CooldownTags && !CooldownTags->IsEmpty())
		{
			OutInfo.bOnCooldown = HasAnyMatchingGameplayTags(*CooldownTags);
			const FGameplayEffectQuery Query = FGameplayEffectQuery::MakeQuery_MatchAnyOwningTags(*CooldownTags);
			for (const TPair<float, float>& Times : GetActiveEffectsTimeRemainingAndDuration(Query))
			{
				if (Times.Key > OutInfo.CooldownRemaining)
				{
					OutInfo.CooldownRemaining = Times.Key;
					OutInfo.ActiveCooldownDuration = Times.Value;
				}
			}
			if (OutInfo.ActiveCooldownDuration > 0.f)
			{
				OutInfo.CooldownFraction = FMath::Clamp(OutInfo.CooldownRemaining / OutInfo.ActiveCooldownDuration, 0.f, 1.f);
			}
		}
		return true;
	}
	return false;
}

void UAuraAbilitySystemComponent::ClientEffectApplied_Implementation(UAbilitySystemComponent* AbilitySystemComponent,
                                                const FGameplayEffectSpec& EffectSpec, FActiveGameplayEffectHandle ActiveEffectHandle)
{
	FGameplayTagContainer TagContainer;
	EffectSpec.GetAllAssetTags(TagContainer);

	EffectAssetTags.Broadcast(TagContainer);
}
