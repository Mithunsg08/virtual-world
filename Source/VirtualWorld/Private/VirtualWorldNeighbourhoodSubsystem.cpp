#include "VirtualWorldNeighbourhoodSubsystem.h"

const FVWWorldBuilding* UVirtualWorldNeighbourhoodSubsystem::FindBuilding(FGuid BuildingId) const
{
    return Buildings.FindByPredicate([BuildingId](const FVWWorldBuilding& Item)
    {
        return Item.BuildingId == BuildingId;
    });
}

const FVWWorldHome* UVirtualWorldNeighbourhoodSubsystem::FindHome(FGuid HomeId) const
{
    return Homes.FindByPredicate([HomeId](const FVWWorldHome& Item)
    {
        return Item.HomeId == HomeId;
    });
}

int32 UVirtualWorldNeighbourhoodSubsystem::CountResidentsAtHome(
    FGuid HomeId, FGuid ExcludeCharacterId) const
{
    int32 Count = 0;
    for (const FVWWorldResident& Resident : Residents)
    {
        if (Resident.HomeId == HomeId &&
            (!ExcludeCharacterId.IsValid() || Resident.CharacterId != ExcludeCharacterId))
        {
            ++Count;
        }
    }
    return Count;
}

bool UVirtualWorldNeighbourhoodSubsystem::RegisterDistrict(const FVWWorldDistrict& District)
{
    if (District.DistrictId.IsNone() || District.DisplayName.IsEmpty() ||
        District.PopulationCapacity <= 0 ||
        Districts.ContainsByPredicate([&District](const FVWWorldDistrict& Item)
        {
            return Item.DistrictId == District.DistrictId;
        }))
    {
        return false;
    }

    Districts.Add(District);
    return true;
}

bool UVirtualWorldNeighbourhoodSubsystem::RegisterBuilding(const FVWWorldBuilding& Building)
{
    const bool bDistrictExists = Districts.ContainsByPredicate([&Building](const FVWWorldDistrict& Item)
    {
        return Item.DistrictId == Building.DistrictId;
    });

    if (!Building.BuildingId.IsValid() || !bDistrictExists ||
        Buildings.ContainsByPredicate([&Building](const FVWWorldBuilding& Item)
        {
            return Item.BuildingId == Building.BuildingId;
        }))
    {
        return false;
    }

    Buildings.Add(Building);
    return true;
}

bool UVirtualWorldNeighbourhoodSubsystem::RegisterHome(const FVWWorldHome& Home)
{
    const FVWWorldBuilding* Building = FindBuilding(Home.BuildingId);
    if (!Home.HomeId.IsValid() || Home.OccupancyCapacity <= 0 || !Building ||
        Building->BuildingUse != EVWBuildingUse::Residential ||
        Homes.ContainsByPredicate([&Home](const FVWWorldHome& Item)
        {
            return Item.HomeId == Home.HomeId;
        }))
    {
        return false;
    }

    Homes.Add(Home);
    return true;
}

bool UVirtualWorldNeighbourhoodSubsystem::RegisterResident(const FVWWorldResident& Resident)
{
    const FVWWorldHome* Home = FindHome(Resident.HomeId);
    if (!Resident.CharacterId.IsValid() || !Home || Resident.DisplayName.IsEmpty() ||
        Residents.ContainsByPredicate([&Resident](const FVWWorldResident& Item)
        {
            return Item.CharacterId == Resident.CharacterId;
        }) ||
        CountResidentsAtHome(Resident.HomeId) >= Home->OccupancyCapacity)
    {
        return false;
    }

    const FVWWorldBuilding* Building = FindBuilding(Home->BuildingId);
    if (!Building)
    {
        return false;
    }

    const FVWWorldDistrict* District = Districts.FindByPredicate([Building](const FVWWorldDistrict& Item)
    {
        return Item.DistrictId == Building->DistrictId;
    });
    if (!District)
    {
        return false;
    }

    int32 DistrictPopulation = 0;
    for (const FVWWorldResident& Existing : Residents)
    {
        if (Existing.DistrictId == District->DistrictId)
        {
            ++DistrictPopulation;
        }
    }
    if (DistrictPopulation >= District->PopulationCapacity)
    {
        return false;
    }

    FVWWorldResident NewResident = Resident;
    NewResident.DistrictId = District->DistrictId;
    Residents.Add(NewResident);
    return true;
}

bool UVirtualWorldNeighbourhoodSubsystem::MoveResident(FGuid CharacterId, FGuid NewHomeId)
{
    FVWWorldResident* Resident = Residents.FindByPredicate([CharacterId](const FVWWorldResident& Item)
    {
        return Item.CharacterId == CharacterId;
    });
    const FVWWorldHome* NewHome = FindHome(NewHomeId);

    if (!Resident || !NewHome ||
        CountResidentsAtHome(NewHomeId, CharacterId) >= NewHome->OccupancyCapacity)
    {
        return false;
    }

    const FVWWorldBuilding* Building = FindBuilding(NewHome->BuildingId);
    if (!Building)
    {
        return false;
    }

    const FVWWorldDistrict* NewDistrict = Districts.FindByPredicate([Building](const FVWWorldDistrict& Item)
    {
        return Item.DistrictId == Building->DistrictId;
    });
    if (!NewDistrict)
    {
        return false;
    }

    if (Resident->DistrictId != NewDistrict->DistrictId)
    {
        int32 Population = 0;
        for (const FVWWorldResident& Existing : Residents)
        {
            if (Existing.DistrictId == NewDistrict->DistrictId)
            {
                ++Population;
            }
        }
        if (Population >= NewDistrict->PopulationCapacity)
        {
            return false;
        }
    }

    Resident->HomeId = NewHomeId;
    Resident->DistrictId = NewDistrict->DistrictId;
    return true;
}

TArray<FVWWorldResident> UVirtualWorldNeighbourhoodSubsystem::GetResidentsInDistrict(FName DistrictId) const
{
    TArray<FVWWorldResident> Result;
    for (const FVWWorldResident& Resident : Residents)
    {
        if (Resident.DistrictId == DistrictId)
        {
            Result.Add(Resident);
        }
    }
    return Result;
}

TArray<FVWWorldResident> UVirtualWorldNeighbourhoodSubsystem::GetResidentsAtHome(FGuid HomeId) const
{
    TArray<FVWWorldResident> Result;
    for (const FVWWorldResident& Resident : Residents)
    {
        if (Resident.HomeId == HomeId)
        {
            Result.Add(Resident);
        }
    }
    return Result;
}
