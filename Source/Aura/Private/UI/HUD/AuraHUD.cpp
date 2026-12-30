// Copyright Druid Mechanics


#include "UI/HUD/AuraHUD.h"

#include "AbilitySystem/Abilities/AuraFrostNova.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Border.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/TextBlock.h"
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
	ShowControlsGuide(PC);

#if !(UE_BUILD_SHIPPING || UE_BUILD_TEST)
	if (PC->IsLocalController())
	{
		GetWorldTimerManager().SetTimer(FrostNovaCooldownTimer, this, &AAuraHUD::PrintFrostNovaCooldown, 0.1f, true);
	}
#endif
}

void AAuraHUD::ShowControlsGuide(APlayerController* PC)
{
	if (!PC->IsLocalController() || ControlsGuide)
	{
		return;
	}

	ControlsGuide = CreateWidget<UAuraUserWidget>(PC);
	if (!ControlsGuide)
	{
		return;
	}

	UWidgetTree* Tree = ControlsGuide->WidgetTree;
	UCanvasPanel* CanvasPanel = Tree->ConstructWidget<UCanvasPanel>();
	Tree->RootWidget = CanvasPanel;
	ControlsGuide->SetVisibility(ESlateVisibility::HitTestInvisible);

	UBorder* Panel = Tree->ConstructWidget<UBorder>();
	Panel->SetBrushColor(FLinearColor(0.03f, 0.04f, 0.06f, 0.85f));
	Panel->SetPadding(FMargin(14.f, 10.f));
	UCanvasPanelSlot* PanelSlot = CanvasPanel->AddChildToCanvas(Panel);
	PanelSlot->SetAnchors(FAnchors(1.f, 0.f));
	PanelSlot->SetAlignment(FVector2D(1.f, 0.f));
	PanelSlot->SetPosition(FVector2D(-24.f, 24.f));
	PanelSlot->SetAutoSize(true);

	UTextBlock* Instructions = Tree->ConstructWidget<UTextBlock>();
	FSlateFontInfo Font = Instructions->GetFont();
	Font.Size = 16;
	Instructions->SetFont(Font);
	Instructions->SetText(NSLOCTEXT("AuraHUD", "ControlsGuide",
		"CONTROLS\n"
		"WASD  Move\n"
		"Left click  Move or attack an enemy\n"
		"Shift + Left click  Attack in place\n"
		"1  Frost Nova\n"
		"R  Restart\n"
		"Esc  Main menu"));
	Panel->SetContent(Instructions);
	ControlsGuide->AddToPlayerScreen(1);
}

void AAuraHUD::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	GetWorldTimerManager().ClearTimer(FrostNovaCooldownTimer);
	if (ControlsGuide)
	{
		ControlsGuide->RemoveFromParent();
	}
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
