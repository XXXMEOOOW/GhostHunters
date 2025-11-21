#pragma once

#include "CoreMinimal.h"
#include "GHTypes.generated.h"

UENUM(BlueprintType)
enum class EGHMatchPhase : uint8
{
    Setup         UMETA(DisplayName = "Setup"),
    Investigation UMETA(DisplayName = "Investigation"),
    Preparation   UMETA(DisplayName = "Preparation"),
    Ritual        UMETA(DisplayName = "Ritual"),
    Combat        UMETA(DisplayName = "Combat"),
    Resolution    UMETA(DisplayName = "Resolution")
};
