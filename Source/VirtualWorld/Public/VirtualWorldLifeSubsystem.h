#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "VirtualWorldCharacterData.h"
#include "VirtualWorldLifeSubsystem.generated.h"

UENUM(BlueprintType)
enum class EVWHouseholdTier : uint8
{
    ExtremelyPoor UMETA(DisplayName = "Extremely Poor"),
    Poor          UMETA(DisplayName = "Poor"),
    MiddleClass   UMETA(DisplayName = "Middle Class"),
    Rich          UMETA(DisplayName = "Rich"),
    VeryRich      UMETA(DisplayName = "Very Rich")
};

UENUM(BlueprintType)
enum class EVWLifeStage : uint8
{
    Baby,
    Toddler,
    Child,
    Teenager,
    YoungAdult,
    Adult,
    Senior,
    Elder
};

USTRUCT(BlueprintType)
struct FVWNewLifeRequest
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Virtual World")
    FString CharacterName = TEXT("New Citizen");

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Virtual World")
    FName GenderPresentation = FName(TEXT("Unspecified"));

    // Set to a positive value to reproduce a life during development.
    // Zero asks the system to generate a seed.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Virtual World")
    int32 Seed = 0;

    // -1 means random. 0..4 force a tier for QA and debugging.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Virtual World")
    int32 DebugHouseholdTier = -1;
};

USTRUCT(BlueprintType)
struct FVWLifeProfile
{
    GENERATED_BODY()

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Virtual World")
    FGuid CharacterId;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Virtual World")
    FString CharacterName;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Virtual World")
    FName GenderPresentation = NAME_None;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Virtual World")
    int32 WorldSeed = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Virtual World")
    int64 AgeInDays = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Virtual World")
    EVWHouseholdTier HouseholdTier = EVWHouseholdTier::MiddleClass;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Virtual World")
    int64 StartingFunds = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Virtual World")
    FGuid HouseholdId;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Virtual World")
    EVWLifeStage LifeStage = EVWLifeStage::Baby;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Virtual World")
    int32 SchemaVersion = 1;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Virtual World|Character")
    FVWCharacterAttributes Attributes;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Virtual World|Character")
    FVWCharacterPersonality Personality;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Virtual World|Character")
    FVWCharacterAppearance Appearance;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Virtual World|Family")
    TArray<FVWFamilyLink> FamilyLinks;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Virtual World|Family")
    TArray<FVWHouseholdMember> HouseholdMembers;
};

UCLASS()
class VIRTUALWORLD_API UVirtualWorldLifeSubsystem : public UGameInstanceSubsystem
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category = "Virtual World|Life")
    bool CreateNewLife(const FVWNewLifeRequest& Request, FVWLifeProfile& OutProfile);

    UFUNCTION(BlueprintCallable, Category = "Virtual World|Life")
    bool AdvanceLifeByDays(int32 DaysToAdvance);

    UFUNCTION(BlueprintPure, Category = "Virtual World|Life")
    FVWLifeProfile GetCurrentLife() const { return CurrentLife; }

    UFUNCTION(BlueprintPure, Category = "Virtual World|Life")
    bool HasActiveLife() const { return bHasActiveLife; }

    UFUNCTION(BlueprintPure, Category = "Virtual World|Life")
    static EVWLifeStage GetLifeStageForAgeDays(int64 AgeInDays);

private:
    UPROPERTY()
    FVWLifeProfile CurrentLife;

    UPROPERTY()
    bool bHasActiveLife = false;

    static EVWHouseholdTier ChooseHouseholdTier(FRandomStream& Random, int32 DebugOverride);
    static int64 ChooseStartingFunds(FRandomStream& Random, EVWHouseholdTier Tier);
};