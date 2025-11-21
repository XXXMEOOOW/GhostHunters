#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "GHPlayerController.generated.h"

class UInputMappingContext;

UCLASS()
class GHOSTHUNTERS_API AGHPlayerController : public APlayerController
{
    GENERATED_BODY()

public:
    AGHPlayerController();

protected:
    virtual void BeginPlay() override;

    /** Главный mapping context для игрока */
    UPROPERTY(EditDefaultsOnly, Category = "Input")
    UInputMappingContext* PlayerMappingContext;
};
