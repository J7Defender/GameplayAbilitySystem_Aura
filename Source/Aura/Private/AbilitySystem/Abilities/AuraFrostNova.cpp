// Copyright Druid Mechanics

#include "AbilitySystem/Abilities/AuraFrostNova.h"
#include "AbilitySystem/AuraAbilitySystemLibrary.h"
#include "AbilitySystem/AuraAttributeSet.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "Character/AuraCharacterBase.h"
#include "AuraGameplayTags.h"

UAuraFrostNovaCost::UAuraFrostNovaCost()
{
	DurationPolicy = EGameplayEffectDurationType::Instant;
	FGameplayModifierInfo& Modifier = Modifiers.AddDefaulted_GetRef();
	Modifier.Attribute = UAuraAttributeSet::GetManaAttribute();
	Modifier.ModifierOp = EGameplayModOp::Additive;
	Modifier.ModifierMagnitude = FGameplayEffectModifierMagnitude(FScalableFloat(-15.f));
}

UAuraFrostNova::UAuraFrostNova()
{
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::ServerOnly;
	CostGameplayEffectClass = UAuraFrostNovaCost::StaticClass();
	DamageTypes.Add(FAuraGameplayTags::Get().Damage_Ice, FScalableFloat(8.f));
}

void UAuraFrostNova::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	AActor* Avatar = GetAvatarActorFromActorInfo();
	if (!IsValid(Avatar) || !Avatar->HasAuthority() || !DamageEffectClass ||
		!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	if (AAuraCharacterBase* AuraAvatar = Cast<AAuraCharacterBase>(Avatar))
	{
		const FVector EffectLocation = Avatar->GetActorLocation() + FVector(0.f, 0.f, EffectZOffset);
		AuraAvatar->MulticastPlayFrostNovaPresentation(CastMontage, NovaEffect, CastSound, EffectLocation);
	}

	TArray<AActor*> Targets;
	UAuraAbilitySystemLibrary::GetLivePlayersWithinRadius(Avatar, Targets, {Avatar},
		FrostNovaRadius, Avatar->GetActorLocation());

	for (AActor* Target : Targets)
	{
		if (IsValid(Target) && Target != Avatar && Target->ActorHasTag(TEXT("Enemy")) &&
			UAuraAbilitySystemLibrary::IsNotFriend(Avatar, Target) &&
			Target->Implements<UCombatInterface>() && !ICombatInterface::Execute_IsDead(Target) &&
			UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(Target))
		{
			CauseDamage(Target);
			if (UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(Target))
			{
				TargetASC->ApplyGameplayEffectToSelf(NewObject<UAuraFrostNovaChill>(this), 1.f, TargetASC->MakeEffectContext());
			}
		}
	}

	EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}
UAuraFrostNovaChill::UAuraFrostNovaChill()
{
	DurationPolicy = EGameplayEffectDurationType::HasDuration;
	DurationMagnitude = FGameplayEffectModifierMagnitude(FScalableFloat(2.f));
	InheritableOwnedTagsContainer.Added.AddTag(FAuraGameplayTags::Get().Effects_HitReact);
}

