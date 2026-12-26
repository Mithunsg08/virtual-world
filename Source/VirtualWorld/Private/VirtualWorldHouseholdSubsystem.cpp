#include "VirtualWorldHouseholdSubsystem.h"

void UVirtualWorldHouseholdSubsystem::InitialiseHousehold(
    const TArray<FVWHouseholdNPC>& InMembers,
    int32 Seed)
{
    Members = InMembers;
    GenerationSeed = Seed;
    SimulationMinuteOfDay = 8 * 60;

    for (FVWHouseholdNPC& Member : Members)
    {
        ClampNeeds(Member.Needs);
        Member.RelationshipToPlayer = FMath::Clamp(Member.RelationshipToPlayer, 0.f, 100.f);

        // Provide a predictable 24-hour starter schedule when none is supplied.
        if (Member.Schedule.ActivityByHour.Num() == 0)
        {
            Member.Schedule.ActivityByHour.SetNum(24);
            for (int32 Hour = 0; Hour < 24; ++Hour)
            {
                if (Hour < 7) Member.Schedule.ActivityByHour[Hour] = FName(TEXT("Sleep"));
                else if (Hour < 9) Member.Schedule.ActivityByHour[Hour] = FName(TEXT("MorningRoutine"));
                else if (Hour < 17) Member.Schedule.ActivityByHour[Hour] = FName(TEXT("WorkOrStudy"));
                else if (Hour < 21) Member.Schedule.ActivityByHour[Hour] = FName(TEXT("FreeTime"));
                else Member.Schedule.ActivityByHour[Hour] = FName(TEXT("Sleep"));
            }
        }
    }
}

void UVirtualWorldHouseholdSubsystem::AdvanceHouseholdMinutes(int32 Minutes)
{
    if (Minutes <= 0 || Members.Num() == 0)
    {
        return;
    }

    // Bound one call to avoid accidental huge simulation jumps.
    const int32 SafeMinutes = FMath::Min(Minutes, 7 * 24 * 60);
    for (int32 Step = 0; Step < SafeMinutes; ++Step)
    {
        SimulationMinuteOfDay = (SimulationMinuteOfDay + 1) % (24 * 60);
        const int32 Hour = SimulationMinuteOfDay / 60;

        for (FVWHouseholdNPC& Member : Members)
        {
            const FName Activity = Member.Schedule.ActivityByHour.IsValidIndex(Hour)
                ? Member.Schedule.ActivityByHour[Hour]
                : FName(TEXT("FreeTime"));

            // Needs rise gradually; activity modifies the rate. These are gameplay
            // abstractions and will be tuned after in-engine playtesting.
            Member.Needs.Hunger += (Activity == FName(TEXT("Eat")) ? -0.12f : 0.025f);
            Member.Needs.Hygiene += (Activity == FName(TEXT("Wash")) ? -0.2f : 0.008f);
            Member.Needs.Fun += (Activity == FName(TEXT("Play")) ? -0.15f : 0.012f);
            Member.Needs.Social += (Activity == FName(TEXT("Socialise")) ? -0.12f : 0.01f);
            Member.Needs.Rest += (Activity == FName(TEXT("Sleep")) ? -0.18f : 0.018f);

            ClampNeeds(Member.Needs);
        }
    }
}

bool UVirtualWorldHouseholdSubsystem::ModifyNeed(
    FGuid CharacterId,
    EVWNeedType Need,
    float Delta)
{
    FVWHouseholdNPC* Member = Members.FindByPredicate(
        [&CharacterId](const FVWHouseholdNPC& Candidate)
        {
            return Candidate.CharacterId == CharacterId;
        });

    if (!Member)
    {
        return false;
    }

    switch (Need)
    {
        case EVWNeedType::Hunger: Member->Needs.Hunger += Delta; break;
        case EVWNeedType::Rest: Member->Needs.Rest += Delta; break;
        case EVWNeedType::Social: Member->Needs.Social += Delta; break;
        case EVWNeedType::Hygiene: Member->Needs.Hygiene += Delta; break;
        case EVWNeedType::Fun: Member->Needs.Fun += Delta; break;
        default: return false;
    }

    ClampNeeds(Member->Needs);
    return true;
}

bool UVirtualWorldHouseholdSubsystem::ModifyPlayerRelationship(
    FGuid CharacterId,
    float Delta)
{
    FVWHouseholdNPC* Member = Members.FindByPredicate(
        [&CharacterId](const FVWHouseholdNPC& Candidate)
        {
            return Candidate.CharacterId == CharacterId;
        });

    if (!Member)
    {
        return false;
    }

    Member->RelationshipToPlayer = FMath::Clamp(
        Member->RelationshipToPlayer + Delta, 0.f, 100.f);
    return true;
}

void UVirtualWorldHouseholdSubsystem::ClampNeeds(FVWNeedState& Needs)
{
    Needs.Hunger = FMath::Clamp(Needs.Hunger, 0.f, 100.f);
    Needs.Rest = FMath::Clamp(Needs.Rest, 0.f, 100.f);
    Needs.Social = FMath::Clamp(Needs.Social, 0.f, 100.f);
    Needs.Hygiene = FMath::Clamp(Needs.Hygiene, 0.f, 100.f);
    Needs.Fun = FMath::Clamp(Needs.Fun, 0.f, 100.f);
}