#pragma once

#include "CoreMinimal.h"
#include "VirtualWorldCharacterData.generated.h"

UENUM(BlueprintType)
enum class EVWPersonalityTrait : uint8
{
    Kind,
    Ambitious,
    Curious,
    Creative,
    Disciplined,
    Sociable,
    Shy,
    Brave,
    Cautious,
    Playful,
    Patient,
    Impulsive
};

USTRUCT(BlueprintType)
struct FVWCharacterAttributes
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Virtual World|Character", meta=(ClampMin="0", ClampMax="100"))
    float Health = 100.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Virtual World|Character", meta=(ClampMin="0", ClampMax="100"))
    float Energy = 100.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Virtual World|Character", meta=(ClampMin="0", ClampMax="100"))
    float Happiness = 70.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Virtual World|Character", meta=(ClampMin="0", ClampMax="100"))
    float Confidence = 50.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Virtual World|Character", meta=(ClampMin="0", ClampMax="100"))
    float Intelligence = 50.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Virtual World|Character", meta=(ClampMin="0", ClampMax="100"))
    float Creativity = 50.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Virtual World|Character", meta=(ClampMin="0", ClampMax="100"))
    float Fitness = 50.f;
};

USTRUCT(BlueprintType)
struct FVWCharacterAppearance
{
    GENERATED_BODY()

    // These are asset-driven identifiers, not assumptions about real-world identity.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Virtual World|Appearance")
    FName BodyTypeId = FName(TEXT("Default"));

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Virtual World|Appearance")
    FName SkinMaterialId = FName(TEXT("Default"));

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Virtual World|Appearance")
    FName HairStyleId = FName(TEXT("Default"));

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Virtual World|Appearance")
    FName OutfitId = FName(TEXT("Default"));
};

USTRUCT(BlueprintType)
struct FVWCharacterPersonality
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Virtual World|Personality")
    TArray<EVWPersonalityTrait> Traits;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Virtual World|Personality", meta=(ClampMin="0", ClampMax="100"))
    float Sociability = 50.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Virtual World|Personality", meta=(ClampMin="0", ClampMax="100"))
    float RiskTolerance = 50.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Virtual World|Personality", meta=(ClampMin="0", ClampMax="100"))
    float EmotionalStability = 50.f;
};

USTRUCT(BlueprintType)
struct FVWFamilyLink
{
    GENERATED_BODY()

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Virtual World|Family")
    FGuid RelatedCharacterId;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Virtual World|Family")
    FName Relationship = NAME_None;
};

USTRUCT(BlueprintType)
struct FVWHouseholdMember
{
    GENERATED_BODY()

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Virtual World|Family")
    FGuid CharacterId;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Virtual World|Family")
    FString DisplayName;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Virtual World|Family")
    int32 AgeYears = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Virtual World|Family")
    FName RelationshipToPlayer = NAME_None;
};