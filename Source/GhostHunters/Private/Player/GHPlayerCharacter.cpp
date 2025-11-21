#include "Player/GHPlayerCharacter.h"
#include "Camera/CameraComponent.h"
#include "InputAction.h"
#include "EnhancedInputComponent.h"
#include "GameFramework/Controller.h"

AGHPlayerCharacter::AGHPlayerCharacter()
{
    PrimaryActorTick.bCanEverTick = true;

    FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
    FirstPersonCamera->SetupAttachment(RootComponent);
    FirstPersonCamera->bUsePawnControlRotation = true;
    FirstPersonCamera->SetRelativeLocation(FVector(0.f, 0.f, 64.f));
}

void AGHPlayerCharacter::BeginPlay()
{
    Super::BeginPlay();

    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(
            -1, 5.f, FColor::Red,
            FString::Printf(TEXT("BeginPlay: %s"), *GetName()));
    }
}

void AGHPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(
            -1, 5.f, FColor::Cyan,
            TEXT("SetupPlayerInputComponent called"));
    }

    if (UEnhancedInputComponent* EI = Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        if (GEngine)
        {
            GEngine->AddOnScreenDebugMessage(
                -1, 5.f, FColor::Green,
                TEXT("EnhancedInputComponent OK"));
        }

        if (MoveAction)
            EI->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AGHPlayerCharacter::Input_Move);

        if (LookAction)
            EI->BindAction(LookAction, ETriggerEvent::Triggered, this, &AGHPlayerCharacter::Input_Look);

        if (JumpAction)
            EI->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
    }
}

void AGHPlayerCharacter::Input_Move(const FInputActionValue& Value)
{
    const FVector2D Axis = Value.Get<FVector2D>();

    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(
            -1, 0.f, FColor::Emerald,
            FString::Printf(TEXT("Move: X=%f Y=%f"), Axis.X, Axis.Y));
    }

    AddMovementInput(GetActorForwardVector(), Axis.Y);
    AddMovementInput(GetActorRightVector(), Axis.X);
}

void AGHPlayerCharacter::Input_Look(const FInputActionValue& Value)
{
    const FVector2D Axis = Value.Get<FVector2D>();

    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(
            -1, 0.f, FColor::Yellow,
            FString::Printf(TEXT("Look: X=%f Y=%f"), Axis.X, Axis.Y));
    }

    AddControllerYawInput(Axis.X);
    AddControllerPitchInput(Axis.Y);
}
