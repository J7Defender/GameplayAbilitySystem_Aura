// Copyright Druid Mechanics

#include "AbilitySystem/Abilities/AuraFrostNova.h"
#include "AbilitySystem/AuraAbilitySystemLibrary.h"
#include "AbilitySystem/AuraAttributeSet.h"
#include "AbilitySystemBlueprintLibrary.h"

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
		}
	}

	EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}
