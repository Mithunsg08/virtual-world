#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "VirtualWorldCitizenCharacter.generated.h"

UENUM(BlueprintType)
enum class EVWCitizenMovementStyle : uint8
{
    Relaxed,
    Normal,
    Brisk
};

/**
 * Physical citizen pawn for neighbourhood scenes.
 * Assign a skeletal mesh and animation Blueprint in a Blueprint child.
 * Navigation requires a NavMeshBoundsVolume in the level.
 */
UCLASS(Blueprintable)
class VIRTUALWORLD_API AVirtualWorldCitizenCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AVirtualWorldCitizenCharacter();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Virtual World|Citizen")
    FGuid CharacterId;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Virtual World|Citizen")
    FName CurrentActivity = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Virtual World|Citizen")
    EVWCitizenMovementStyle MovementStyle = EVWCitizenMovementStyle::Normal;

    UFUNCTION(BlueprintCallable, Category="Virtual World|Citizen")
    bool SetActivityAndMove(FName Activity, FVector Destination);

    UFUNCTION(BlueprintCallable, Category="Virtual World|Citizen")
    bool MoveToWorldLocation(FVector Destination);

    UFUNCTION(BlueprintCallable, Category="Virtual World|Citizen")
    void StopCitizen();

    UFUNCTION(BlueprintCallable, Category="Virtual World|Citizen")
    void SetMovementStyle(EVWCitizenMovementStyle NewStyle);

protected:
    virtual void BeginPlay() override;

private:
    void ApplyMovementStyle();
};
