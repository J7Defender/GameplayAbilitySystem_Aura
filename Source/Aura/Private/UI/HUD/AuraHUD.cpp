// Copyright Druid Mechanics


#include "UI/HUD/AuraHUD.h"

#include "AbilitySystem/Abilities/AuraFrostNova.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/KismetSystemLibrary.h"
#include "UI/Widget/AuraUserWidget.h"
#include "UI/WidgetController/AttributeMenuWidgetController.h"
#include "UI/WidgetController/OverlayWidgetController.h"

UOverlayWidgetController* AAuraHUD::GetOverlayWidgetController(const FWidgetControllerParams& WCParams)
{
	if (OverlayWidgetController == nullptr)
	{
		OverlayWidgetController = NewObject<UOverlayWidgetController>(this, OverlayWidgetControllerClass);
		OverlayWidgetController->SetWidgetControllerParams(WCParams);
		OverlayWidgetController->BindCallbacksToDependencies();
	}
	return OverlayWidgetController;
}

UAttributeMenuWidgetController* AAuraHUD::GetAttributeMenuWidgetController(const FWidgetControllerParams& WCParams)
{
	if (AttributeMenuWidgetController == nullptr)
	{
		AttributeMenuWidgetController = NewObject<UAttributeMenuWidgetController>(this, AttributeMenuWidgetControllerClass);
		AttributeMenuWidgetController->SetWidgetControllerParams(WCParams);
		AttributeMenuWidgetController->BindCallbacksToDependencies();
	}
	return AttributeMenuWidgetController;
}

void AAuraHUD::InitOverlay(APlayerController* PC, APlayerState* PS, UAbilitySystemComponent* ASC, UAttributeSet* AS)
{
	checkf(OverlayWidgetClass, TEXT("Overlay Widget Class uninitialized, please fill out BP_AuraHUD"));
	checkf(OverlayWidgetControllerClass, TEXT("Overlay Widget Controller Class uninitialized, please fill out BP_AuraHUD"));
	
	UUserWidget* Widget = CreateWidget<UUserWidget>(PC, OverlayWidgetClass);
	OverlayWidget = Cast<UAuraUserWidget>(Widget);
	
	const FWidgetControllerParams WidgetControllerParams(PC, PS, ASC, AS);
	UOverlayWidgetController* WidgetController = GetOverlayWidgetController(WidgetControllerParams);

	OverlayWidget->SetWidgetController(WidgetController);
	WidgetController->BroadcastInitialValues();
	Widget->AddToViewport();

#if !(UE_BUILD_SHIPPING || UE_BUILD_TEST)
	if (PC->IsLocalController())
	{
		GetWorldTimerManager().SetTimer(FrostNovaCooldownTimer, this, &AAuraHUD::PrintFrostNovaCooldown, 0.1f, true);
	}
#endif
}

void AAuraHUD::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	GetWorldTimerManager().ClearTimer(FrostNovaCooldownTimer);
	Super::EndPlay(EndPlayReason);
}

void AAuraHUD::PrintFrostNovaCooldown()
{
	FAuraAbilityDisplayInfo Info;
	if (OverlayWidgetController &&
		OverlayWidgetController->GetAbilityDisplayInfo(UAuraFrostNova::StaticClass(), Info) &&
		Info.bOnCooldown && Info.CooldownRemaining > 0.f)
	{
		const float DisplaySeconds = FMath::CeilToFloat(Info.CooldownRemaining * 10.f) / 10.f;
		const FString Message = FString::Printf(TEXT("Frost Nova: %.1fs"), DisplaySeconds);
		UKismetSystemLibrary::PrintString(this, Message, true, false, FLinearColor(0.f, 1.f, 1.f), 0.25f, FName(TEXT("FrostNovaCooldown")));
	}
}
