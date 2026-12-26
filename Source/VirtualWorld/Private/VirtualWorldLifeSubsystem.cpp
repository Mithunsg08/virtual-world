#include "VirtualWorldLifeSubsystem.h"

namespace VWLife
{
    // Initial design weights: 10, 20, 45, 20, 5.
    // Keep these as balancing data when a data-asset pipeline is added.
    constexpr int32 TierWeights[] = { 10, 20, 45, 20, 5 };

    constexpr int64 DaysPerYear = 365;
}

bool UVirtualWorldLifeSubsystem::CreateNewLife(
    const FVWNewLifeRequest& Request,
    FVWLifeProfile& OutProfile)
{
    const FString CleanName = Request.CharacterName.TrimStartAndEnd();
    if (CleanName.IsEmpty())
    {
        return false;
    }

    const int32 Seed = Request.Seed != 0
        ? Request.Seed
        : FMath::RandRange(1, MAX_int32 - 1);

    FRandomStream Random(Seed);

    FVWLifeProfile NewProfile;
    // Derive IDs from the same seeded stream so a debug seed reproduces
    // the complete initial identity, household tier, and starting funds.
    const auto MakeSeededGuid = [&Random]() -> FGuid
    {
        return FGuid(
            static_cast<int32>(Random.GetUnsignedInt()),
            static_cast<int32>(Random.GetUnsignedInt()),
            static_cast<int32>(Random.GetUnsignedInt()),
            static_cast<int32>(Random.GetUnsignedInt()));
    };
    NewProfile.CharacterId = MakeSeededGuid();
    NewProfile.HouseholdId = MakeSeededGuid();
    NewProfile.CharacterName = CleanName;
    NewProfile.GenderPresentation = Request.GenderPresentation;
    NewProfile.WorldSeed = Seed;
    NewProfile.AgeInDays = 0;
    NewProfile.HouseholdTier = ChooseHouseholdTier(Random, Request.DebugHouseholdTier);
    NewProfile.StartingFunds = ChooseStartingFunds(Random, NewProfile.HouseholdTier);
    NewProfile.LifeStage = EVWLifeStage::Baby;
    NewProfile.SchemaVersion = 1;

    CurrentLife = NewProfile;
    bHasActiveLife = true;
    OutProfile = CurrentLife;
    return true;
}

bool UVirtualWorldLifeSubsystem::AdvanceLifeByDays(int32 DaysToAdvance)
{
    if (!bHasActiveLife || DaysToAdvance < 0)
    {
        return false;
    }

    // Guard against corrupt or accidental enormous time jumps.
    constexpr int32 MaxDaysPerCall = 36500;
    const int32 SafeDays = FMath::Min(DaysToAdvance, MaxDaysPerCall);

    if (CurrentLife.AgeInDays > MAX_int64 - SafeDays)
    {
        return false;
    }

    CurrentLife.AgeInDays += SafeDays;
    CurrentLife.LifeStage = GetLifeStageForAgeDays(CurrentLife.AgeInDays);
    return true;
}

EVWLifeStage UVirtualWorldLifeSubsystem::GetLifeStageForAgeDays(int64 AgeInDays)
{
    const int64 SafeAge = FMath::Max<int64>(0, AgeInDays);
    const int64 AgeYears = SafeAge / VWLife::DaysPerYear;

    if (AgeYears < 2)  return EVWLifeStage::Baby;
    if (AgeYears < 5)  return EVWLifeStage::Toddler;
    if (AgeYears < 13) return EVWLifeStage::Child;
    if (AgeYears < 18) return EVWLifeStage::Teenager;
    if (AgeYears < 30) return EVWLifeStage::YoungAdult;
    if (AgeYears < 60) return EVWLifeStage::Adult;
    if (AgeYears < 100) return EVWLifeStage::Senior;
    return EVWLifeStage::Elder;
}

EVWHouseholdTier UVirtualWorldLifeSubsystem::ChooseHouseholdTier(
    FRandomStream& Random,
    int32 DebugOverride)
{
    if (DebugOverride >= 0 && DebugOverride <= 4)
    {
        return static_cast<EVWHouseholdTier>(DebugOverride);
    }

    constexpr int32 TotalWeight =
        VWLife::TierWeights[0] + VWLife::TierWeights[1] +
        VWLife::TierWeights[2] + VWLife::TierWeights[3] +
        VWLife::TierWeights[4];

    int32 Roll = Random.RandRange(1, TotalWeight);
    for (int32 Index = 0; Index < UE_ARRAY_COUNT(VWLife::TierWeights); ++Index)
    {
        Roll -= VWLife::TierWeights[Index];
        if (Roll <= 0)
        {
            return static_cast<EVWHouseholdTier>(Index);
        }
    }

    return EVWHouseholdTier::MiddleClass;
}

int64 UVirtualWorldLifeSubsystem::ChooseStartingFunds(
    FRandomStream& Random,
    EVWHouseholdTier Tier)
{
    int32 Minimum = 0;
    int32 Maximum = 0;

    switch (Tier)
    {
        case EVWHouseholdTier::ExtremelyPoor: Minimum = 0; Maximum = 100; break;
        case EVWHouseholdTier::Poor:          Minimum = 100; Maximum = 500; break;
        case EVWHouseholdTier::MiddleClass:   Minimum = 500; Maximum = 2500; break;
        case EVWHouseholdTier::Rich:          Minimum = 2500; Maximum = 10000; break;
        case EVWHouseholdTier::VeryRich:      Minimum = 10000; Maximum = 50000; break;
        default:                              Minimum = 500; Maximum = 2500; break;
    }

    return static_cast<int64>(Random.RandRange(Minimum, Maximum));
}