#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "VirtualWorldNeighbourhoodSubsystem.generated.h"

UENUM(BlueprintType)
enum class EVWBuildingUse : uint8
{
    Residential,
    Shop,
    Workplace,
    School,
    Hospital,
    Park,
    PublicService
};

USTRUCT(BlueprintType)
struct FVWWorldDistrict
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Virtual World|World")
    FName DistrictId = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Virtual World|World")
    FString DisplayName;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Virtual World|World")
    int32 PopulationCapacity = 500;
};

USTRUCT(BlueprintType)
struct FVWWorldBuilding
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Virtual World|World")
    FGuid BuildingId;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Virtual World|World")
    FName DistrictId = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Virtual World|World")
    EVWBuildingUse BuildingUse = EVWBuildingUse::Residential;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Virtual World|World")
    FString DisplayName;
};

USTRUCT(BlueprintType)
struct FVWWorldHome
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Virtual World|World")
    FGuid HomeId;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Virtual World|World")
    FGuid BuildingId;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Virtual World|World")
    int32 OccupancyCapacity = 4;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Virtual World|World")
    FString Address;
};

USTRUCT(BlueprintType)
struct FVWWorldResident
{
    GENERATED_BODY()

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Virtual World|World")
    FGuid CharacterId;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Virtual World|World")
    FGuid HomeId;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Virtual World|World")
    FName DistrictId = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Virtual World|World")
    FString DisplayName;
};

UCLASS()
class VIRTUALWORLD_API UVirtualWorldNeighbourhoodSubsystem : public UGameInstanceSubsystem
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category="Virtual World|World")
    bool RegisterDistrict(const FVWWorldDistrict& District);

    UFUNCTION(BlueprintCallable, Category="Virtual World|World")
    bool RegisterBuilding(const FVWWorldBuilding& Building);

    UFUNCTION(BlueprintCallable, Category="Virtual World|World")
    bool RegisterHome(const FVWWorldHome& Home);

    UFUNCTION(BlueprintCallable, Category="Virtual World|World")
    bool RegisterResident(const FVWWorldResident& Resident);

    UFUNCTION(BlueprintCallable, Category="Virtual World|World")
    bool MoveResident(FGuid CharacterId, FGuid NewHomeId);

    UFUNCTION(BlueprintPure, Category="Virtual World|World")
    TArray<FVWWorldResident> GetResidentsInDistrict(FName DistrictId) const;

    UFUNCTION(BlueprintPure, Category="Virtual World|World")
    TArray<FVWWorldResident> GetResidentsAtHome(FGuid HomeId) const;

    UFUNCTION(BlueprintPure, Category="Virtual World|World")
    TArray<FVWWorldDistrict> GetDistricts() const { return Districts; }

private:
    UPROPERTY()
    TArray<FVWWorldDistrict> Districts;

    UPROPERTY()
    TArray<FVWWorldBuilding> Buildings;

    UPROPERTY()
    TArray<FVWWorldHome> Homes;

    UPROPERTY()
    TArray<FVWWorldResident> Residents;

    const FVWWorldBuilding* FindBuilding(FGuid BuildingId) const;
    const FVWWorldHome* FindHome(FGuid HomeId) const;
    int32 CountResidentsAtHome(FGuid HomeId, FGuid ExcludeCharacterId = FGuid()) const;
};