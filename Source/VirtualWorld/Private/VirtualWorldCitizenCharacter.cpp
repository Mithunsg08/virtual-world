#include "VirtualWorldCitizenCharacter.h"

#include "AIController.h"
#include "Navigation/PathFollowingComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

AVirtualWorldCitizenCharacter::AVirtualWorldCitizenCharacter()
{
    PrimaryActorTick.bCanEverTick = false;

    AIControllerClass = AAIController::StaticClass();
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

    bUseControllerRotationPitch = false;
    bUseControllerRotationYaw = false;
    bUseControllerRotationRoll = false;

    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.f, 420.f, 0.f);
    GetCharacterMovement()->MaxWalkSpeed = 220.f;
    GetCharacterMovement()->MaxAcceleration = 900.f;
    GetCharacterMovement()->BrakingDecelerationWalking = 700.f;
}

void AVirtualWorldCitizenCharacter::BeginPlay()
{
    Super::BeginPlay();
    ApplyMovementStyle();
}

bool AVirtualWorldCitizenCharacter::SetActivityAndMove(FName Activity, FVector Destination)
{
    if (Activity.IsNone())
    {
        return false;
    }

    CurrentActivity = Activity;
    return MoveToWorldLocation(Destination);
}

bool AVirtualWorldCitizenCharacter::MoveToWorldLocation(FVector Destination)
{
    if (!GetWorld())
    {
        return false;
    }

    AAIController* AIController = Cast<AAIController>(GetController());
    if (!AIController)
    {
        SpawnDefaultController();
        AIController = Cast<AAIController>(GetController());
    }

    if (!AIController)
    {
        return false;
    }

    const EPathFollowingRequestResult::Type Result =
        AIController->MoveToLocation(Destination, 60.f, true, true, true, true, nullptr, true);

    return Result != EPathFollowingRequestResult::Failed;
}

void AVirtualWorldCitizenCharacter::StopCitizen()
{
    if (AAIController* AIController = Cast<AAIController>(GetController()))
    {
        AIController->StopMovement();
    }
}

void AVirtualWorldCitizenCharacter::SetMovementStyle(EVWCitizenMovementStyle NewStyle)
{
    MovementStyle = NewStyle;
    ApplyMovementStyle();
}

void AVirtualWorldCitizenCharacter::ApplyMovementStyle()
{
    if (!GetCharacterMovement())
    {
        return;
    }

    switch (MovementStyle)
    {
    case EVWCitizenMovementStyle::Relaxed:
        GetCharacterMovement()->MaxWalkSpeed = 150.f;
        break;
    case EVWCitizenMovementStyle::Brisk:
        GetCharacterMovement()->MaxWalkSpeed = 340.f;
        break;
    case EVWCitizenMovementStyle::Normal:
    default:
        GetCharacterMovement()->MaxWalkSpeed = 220.f;
        break;
    }
}
