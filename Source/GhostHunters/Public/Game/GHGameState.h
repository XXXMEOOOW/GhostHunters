#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "Data/GHTypes.h"
#include "GHGameState.generated.h"

UCLASS()
class GHOSTHUNTERS_API AGHGameState : public AGameStateBase
{
    GENERATED_BODY()

public:
    AGHGameState();

    UPROPERTY(ReplicatedUsing = OnRep_MatchPhase, BlueprintReadOnly, Category = "Match")
    EGHMatchPhase MatchPhase;

    UFUNCTION()
    void OnRep_MatchPhase();

    void SetMatchPhase(EGHMatchPhase NewPhase);

    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};
