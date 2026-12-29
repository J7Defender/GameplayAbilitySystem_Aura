// Copyright Druid Mechanics


#include "AbilitySystem/Abilities/AuraGameplayAbility.h"
#include "AbilitySystem/AuraAttributeSet.h"
#include "GameplayEffect.h"

void UAuraGameplayAbility::GetDisplayInfo(int32 Level, FAuraAbilityDisplayInfo& OutInfo) const
{
	OutInfo = FAuraAbilityDisplayInfo();
	OutInfo.AbilityClass = GetClass();
	OutInfo.DisplayName = DisplayName.IsEmpty() ? FText::FromString(GetClass()->GetName()) : DisplayName;
	OutInfo.Description = Description;
	OutInfo.Tooltip = Description;
	OutInfo.Icon = Icon;
	OutInfo.InputTag = StartupInputTag;
	OutInfo.Level = Level;

	if (const UGameplayEffect* Cost = GetCostGameplayEffect())
	{
		float ManaChange = 0.f;
		for (const FGameplayModifierInfo& Modifier : Cost->Modifiers)
		{
			if (Modifier.Attribute != UAuraAttributeSet::GetManaAttribute()) continue;
			float Magnitude = 0.f;
			if (Modifier.ModifierOp != EGameplayModOp::Additive ||
				!Modifier.ModifierMagnitude.GetStaticMagnitudeIfPossible(Level, Magnitude))
			{
				OutInfo.bManaCostKnown = false;
				break;
			}
			ManaChange += Magnitude;
		}
		OutInfo.ManaCost = OutInfo.bManaCostKnown ? FMath::Max(0.f, -ManaChange) : 0.f;
	}

	if (const UGameplayEffect* CooldownEffect = GetCooldownGameplayEffect())
	{
		OutInfo.bCooldownKnown = CooldownEffect->DurationPolicy == EGameplayEffectDurationType::HasDuration &&
			CooldownEffect->DurationMagnitude.GetStaticMagnitudeIfPossible(Level, OutInfo.Cooldown);
	}
}

