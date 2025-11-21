#include "Game/GHGameState.h"
#include "Net/UnrealNetwork.h"

AGHGameState::AGHGameState()
{
    MatchPhase = EGHMatchPhase::Setup;
}

void AGHGameState::OnRep_MatchPhase()
{
    // Здесь потом добавим реакцию UI/логики на смену фазы
}

void AGHGameState::SetMatchPhase(EGHMatchPhase NewPhase)
{
    if (MatchPhase != NewPhase)
    {
        MatchPhase = NewPhase;
        OnRep_MatchPhase();
    }
}

void AGHGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(AGHGameState, MatchPhase);
}
