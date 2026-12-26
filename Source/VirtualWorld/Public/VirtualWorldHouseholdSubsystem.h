#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "VirtualWorldHouseholdSubsystem.generated.h"

UENUM(BlueprintType)
enum class EVWNeedType : uint8
{
    Hunger,
    Rest,
    Social,
    Hygiene,
    Fun
};

USTRUCT(BlueprintType)
struct FVWNeedState
{
    GENERATED_BODY()

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Virtual World|NPC")
    float Hunger = 0.f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Virtual World|NPC")
    float Rest = 0.f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Virtual World|NPC")
    float Social = 0.f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Virtual World|NPC")
    float Hygiene = 0.f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Virtual World|NPC")
    float Fun = 0.f;
};

USTRUCT(BlueprintType)
struct FVWNPCSchedule
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Virtual World|NPC")
    TArray<FName> ActivityByHour;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Virtual World|NPC")
    FName HomeLocationId = FName(TEXT("Home"));
};

USTRUCT(BlueprintType)
struct FVWHouseholdNPC
{
    GENERATED_BODY()

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Virtual World|NPC")
    FGuid CharacterId;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Virtual World|NPC")
    FString DisplayName;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Virtual World|NPC")
    int32 AgeYears = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Virtual World|NPC")
    FName Role = NAME_None;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Virtual World|NPC")
    FVWNeedState Needs;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Virtual World|NPC")
    FVWNPCSchedule Schedule;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Virtual World|NPC")
    float RelationshipToPlayer = 50.f;
};

UCLASS()
class VIRTUALWORLD_API UVirtualWorldHouseholdSubsystem : public UGameInstanceSubsystem
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category="Virtual World|Household")
    void InitialiseHousehold(const TArray<FVWHouseholdNPC>& Members, int32 Seed);

    UFUNCTION(BlueprintCallable, Category="Virtual World|Household")
    void AdvanceHouseholdMinutes(int32 Minutes);

    UFUNCTION(BlueprintPure, Category="Virtual World|Household")
    TArray<FVWHouseholdNPC> GetHouseholdMembers() const { return Members; }

    UFUNCTION(BlueprintCallable, Category="Virtual World|Household")
    bool ModifyNeed(FGuid CharacterId, EVWNeedType Need, float Delta);

    UFUNCTION(BlueprintCallable, Category="Virtual World|Household")
    bool ModifyPlayerRelationship(FGuid CharacterId, float Delta);

private:
    UPROPERTY()
    TArray<FVWHouseholdNPC> Members;

    UPROPERTY()
    int32 SimulationMinuteOfDay = 8 * 60;

    UPROPERTY()
    int32 GenerationSeed = 0;

    static void ClampNeeds(FVWNeedState& Needs);
};