#include "Player/GHPlayerController.h"

#include "EnhancedInputSubsystems.h"      // UEnhancedInputLocalPlayerSubsystem
#include "InputMappingContext.h"
#include "Engine/LocalPlayer.h"

AGHPlayerController::AGHPlayerController()
{
    bShowMouseCursor = false;
}

void AGHPlayerController::BeginPlay()
{
    Super::BeginPlay();

    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(
            -1, 5.f, FColor::Cyan,
            TEXT("GHPlayerController::BeginPlay"));
    }

    // Достаём LocalPlayer
    ULocalPlayer* LocalPlayer = GetLocalPlayer();
    if (!LocalPlayer)
    {
        if (GEngine)
        {
            GEngine->AddOnScreenDebugMessage(
                -1, 5.f, FColor::Red,
                TEXT("LocalPlayer is NULL"));
        }
        return;
    }

    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(
            -1, 5.f, FColor::Yellow,
            TEXT("LocalPlayer OK"));
    }

    // Достаём EnhancedInput subsystem
    UEnhancedInputLocalPlayerSubsystem* Subsystem =
        LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();

    if (!Subsystem)
    {
        if (GEngine)
        {
            GEngine->AddOnScreenDebugMessage(
                -1, 5.f, FColor::Red,
                TEXT("EnhancedInputSubsystem is NULL"));
        }
        return;
    }

    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(
            -1, 5.f, FColor::Green,
            TEXT("EnhancedInputSubsystem OK"));
    }

    // Проверяем, задан ли MappingContext из блюпринта
    if (!PlayerMappingContext)
    {
        if (GEngine)
        {
            GEngine->AddOnScreenDebugMessage(
                -1, 5.f, FColor::Red,
                TEXT("PlayerMappingContext is NULL (set it in BP_GHPlayerController)"));
        }
        return;
    }

    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(
            -1, 5.f, FColor::Emerald,
            FString::Printf(TEXT("Adding MappingContext: %s"),
                *PlayerMappingContext->GetName()));
    }

    // Наконец добавляем контекст
    Subsystem->AddMappingContext(PlayerMappingContext, 0);
}
