#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "VirtualWorldHouseholdSubsystem.h"
#include "VirtualWorldNPCDecisionSubsystem.generated.h"

/**
 * Lightweight utility-based decision layer for household NPCs.
 * Returns an activity intent; it does not move actors or perform the activity.
 */
UCLASS()
class VIRTUALWORLD_API UVirtualWorldNPCDecisionSubsystem : public UGameInstanceSubsystem
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category="Virtual World|NPC AI")
    FName ChooseNextActivity(const FVWHouseholdNPC& NPC, int32 HourOfDay) const;

private:
    static float ScoreNeed(float NeedValue, float Weight);
};