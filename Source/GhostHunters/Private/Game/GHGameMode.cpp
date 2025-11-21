#include "Game/GHGameMode.h"
#include "Game/GHGameState.h"
#include "Player/GHPlayerCharacter.h"
#include "Player/GHPlayerController.h"

AGHGameMode::AGHGameMode()
{
    GameStateClass = AGHGameState::StaticClass();
    DefaultPawnClass = AGHPlayerCharacter::StaticClass();
    PlayerControllerClass = AGHPlayerController::StaticClass();
}

void AGHGameMode::BeginPlay()
{
    Super::BeginPlay();

    SetMatchPhase(EGHMatchPhase::Setup);
}

void AGHGameMode::SetMatchPhase(EGHMatchPhase NewPhase)
{
    if (AGHGameState* GHState = GetGameState<AGHGameState>())
    {
        if (HasAuthority())
        {
            GHState->SetMatchPhase(NewPhase);
        }
    }
}

void AGHGameMode::AdvanceMatchPhase()
{
    if (!HasAuthority())
    {
        return;
    }

    if (AGHGameState* GHState = GetGameState<AGHGameState>())
    {
        EGHMatchPhase Current = GHState->MatchPhase;
        EGHMatchPhase Next = EGHMatchPhase::Resolution;

        switch (Current)
        {
        case EGHMatchPhase::Setup:         Next = EGHMatchPhase::Investigation; break;
        case EGHMatchPhase::Investigation: Next = EGHMatchPhase::Preparation;   break;
        case EGHMatchPhase::Preparation:   Next = EGHMatchPhase::Ritual;        break;
        case EGHMatchPhase::Ritual:        Next = EGHMatchPhase::Combat;        break;
        case EGHMatchPhase::Combat:        Next = EGHMatchPhase::Resolution;    break;
        case EGHMatchPhase::Resolution:    Next = EGHMatchPhase::Setup;         break;
        }

        SetMatchPhase(Next);
    }
}
