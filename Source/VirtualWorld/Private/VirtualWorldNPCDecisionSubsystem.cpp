#include "VirtualWorldNPCDecisionSubsystem.h"

float UVirtualWorldNPCDecisionSubsystem::ScoreNeed(float NeedValue, float Weight)
{
    return FMath::Clamp(NeedValue, 0.f, 100.f) * Weight;
}

FName UVirtualWorldNPCDecisionSubsystem::ChooseNextActivity(
    const FVWHouseholdNPC& NPC,
    int32 HourOfDay) const
{
    const int32 Hour = ((HourOfDay % 24) + 24) % 24;

    // Urgent needs take priority over routine preferences.
    const float HungerScore = ScoreNeed(NPC.Needs.Hunger, 1.15f);
    const float RestScore = ScoreNeed(NPC.Needs.Rest, 1.1f);
    const float SocialScore = ScoreNeed(NPC.Needs.Social, 0.85f);
    const float HygieneScore = ScoreNeed(NPC.Needs.Hygiene, 0.9f);
    const float FunScore = ScoreNeed(NPC.Needs.Fun, 0.7f);

    float HighestScore = 35.f;
    FName ChosenActivity = NAME_None;

    if (HungerScore > HighestScore)
    {
        HighestScore = HungerScore;
        ChosenActivity = FName(TEXT("Eat"));
    }
    if (RestScore > HighestScore)
    {
        HighestScore = RestScore;
        ChosenActivity = FName(TEXT("Sleep"));
    }
    if (HygieneScore > HighestScore)
    {
        HighestScore = HygieneScore;
        ChosenActivity = FName(TEXT("Wash"));
    }
    if (SocialScore > HighestScore)
    {
        HighestScore = SocialScore;
        ChosenActivity = FName(TEXT("Socialise"));
    }
    if (FunScore > HighestScore)
    {
        ChosenActivity = FName(TEXT("Play"));
    }

    if (ChosenActivity != NAME_None)
    {
        return ChosenActivity;
    }

    // No urgent need: follow a simple age-neutral daily routine.
    if (Hour >= 22 || Hour < 6)
    {
        return FName(TEXT("Sleep"));
    }
    if (Hour < 8)
    {
        return FName(TEXT("MorningRoutine"));
    }
    if (Hour < 17)
    {
        return FName(TEXT("WorkOrStudy"));
    }
    return FName(TEXT("FreeTime"));
}