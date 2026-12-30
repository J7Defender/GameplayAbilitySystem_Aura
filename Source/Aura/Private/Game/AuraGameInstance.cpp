// Copyright Druid Mechanics

#include "Game/AuraGameInstance.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/GameUserSettings.h"

void UAuraGameInstance::OnStart()
{
	Super::OnStart();

#if PLATFORM_WINDOWS
	if (!GetWorld() || GetWorld()->WorldType != EWorldType::Game || IsRunningDedicatedServer() || !GEngine)
	{
		return;
	}

	if (UGameUserSettings* Settings = GEngine->GetGameUserSettings())
	{
		Settings->SetFullscreenMode(EWindowMode::Windowed);
		Settings->SetScreenResolution(FIntPoint(1600, 900));
		Settings->ApplyResolutionSettings(false);
		Settings->ConfirmVideoMode();
		Settings->SaveSettings();
	}
#endif
}
