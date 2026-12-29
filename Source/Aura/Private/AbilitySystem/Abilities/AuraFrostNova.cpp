// Copyright Druid Mechanics

#include "AbilitySystem/Abilities/AuraFrostNova.h"
#include "AbilitySystem/AuraAbilitySystemLibrary.h"
#include "AbilitySystem/AuraAttributeSet.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "Character/AuraCharacterBase.h"
#include "AuraGameplayTags.h"
#include "GameplayEffectComponents/TargetTagsGameplayEffectComponent.h"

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
	DamageTypes.Add(TAG_Aura_Damage_Ice, FScalableFloat(8.f));
	DisplayName = NSLOCTEXT("AuraAbilities", "FrostNovaName", "Frost Nova");
	Description = NSLOCTEXT("AuraAbilities", "FrostNovaDescription", "Release a wave of ice that damages nearby enemies and chills survivors.");
}

void UAuraFrostNova::GetDisplayInfo(int32 Level, FAuraAbilityDisplayInfo& OutInfo) const
{
	Super::GetDisplayInfo(Level, OutInfo);
	OutInfo.Radius = FrostNovaRadius;
	GetDefault<UAuraFrostNovaChill>()->DurationMagnitude.GetStaticMagnitudeIfPossible(Level, OutInfo.ChillDuration);
	FFormatNamedArguments Args;
	Args.Add(TEXT("Name"), OutInfo.DisplayName);
	Args.Add(TEXT("Description"), OutInfo.Description);
	Args.Add(TEXT("Level"), FText::AsNumber(Level));
	Args.Add(TEXT("Damage"), FText::AsNumber(OutInfo.DamageByType.FindRef(TAG_Aura_Damage_Ice)));
	Args.Add(TEXT("Mana"), OutInfo.bManaCostKnown ? FText::AsNumber(OutInfo.ManaCost) : NSLOCTEXT("AuraAbilities", "VariableMana", "Variable"));
	Args.Add(TEXT("Cooldown"), OutInfo.bCooldownKnown ? FText::AsNumber(OutInfo.Cooldown) : NSLOCTEXT("AuraAbilities", "VariableCooldown", "Variable"));
	Args.Add(TEXT("Radius"), FText::AsNumber(OutInfo.Radius / 100.f));
	Args.Add(TEXT("Chill"), FText::AsNumber(OutInfo.ChillDuration));
	OutInfo.Tooltip = FText::Format(NSLOCTEXT("AuraAbilities", "FrostNovaTooltip",
		"{Name} - Level {Level}\n{Description}\nBase ice damage: {Damage}\nMana cost: {Mana}\nCooldown (s): {Cooldown}\nRadius (m): {Radius}\nChill (s): {Chill}"), Args);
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
			if (UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(Target);
				TargetASC && !ICombatInterface::Execute_IsDead(Target))
			{
				UAbilitySystemComponent* SourceASC = GetAbilitySystemComponentFromActorInfo();
				FGameplayEffectContextHandle Context = SourceASC->MakeEffectContext();
				Context.SetAbility(this);
				const UAuraFrostNovaChill* ChillEffect = GetDefault<UAuraFrostNovaChill>();
				TargetASC->ApplyGameplayEffectToSelf(ChillEffect, GetAbilityLevel(), Context);
			}
		}
	}

	EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}
UAuraFrostNovaChill::UAuraFrostNovaChill()
{
	DurationPolicy = EGameplayEffectDurationType::HasDuration;
	DurationMagnitude = FGameplayEffectModifierMagnitude(FScalableFloat(2.f));
	UTargetTagsGameplayEffectComponent* TargetTags = CreateDefaultSubobject<UTargetTagsGameplayEffectComponent>(TEXT("ChillTargetTags"));
	GEComponents.Add(TargetTags);
	FInheritedTagContainer GrantedTags;
	GrantedTags.Added.AddTag(TAG_Aura_Effects_HitReact);
	TargetTags->SetAndApplyTargetTagChanges(GrantedTags);
	FGameplayEffectCue& ChillCue = GameplayCues.AddDefaulted_GetRef();
	ChillCue.GameplayCueTags.AddTag(TAG_Aura_GameplayCue_FrostNova_Chill);
}

