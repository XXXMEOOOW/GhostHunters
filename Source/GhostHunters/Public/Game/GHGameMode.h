#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "Data/GHTypes.h"
#include "GHGameMode.generated.h"

UCLASS()
class GHOSTHUNTERS_API AGHGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AGHGameMode();

    virtual void BeginPlay() override;

    UFUNCTION(BlueprintCallable, Category = "Match")
    void AdvanceMatchPhase();

protected:
    void SetMatchPhase(EGHMatchPhase NewPhase);
};
