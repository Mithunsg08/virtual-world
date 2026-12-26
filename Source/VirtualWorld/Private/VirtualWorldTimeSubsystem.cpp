#include "VirtualWorldTimeSubsystem.h"

void UVirtualWorldTimeSubsystem::Tick(float DeltaTime)
{
    if (bPaused || SecondsPerGameMinute <= 0.0f || DeltaTime <= 0.0f)
    {
        return;
    }

    AccumulatedSeconds += DeltaTime;
    const int64 MinutesToAdvance = FMath::FloorToInt64(AccumulatedSeconds / SecondsPerGameMinute);
    if (MinutesToAdvance <= 0)
    {
        return;
    }

    AccumulatedSeconds -= static_cast<float>(MinutesToAdvance) * SecondsPerGameMinute;
    Clock.TotalMinutes += MinutesToAdvance;

    const int64 MinutesPerDay = 24 * 60;
    const int64 DaysElapsed = Clock.TotalMinutes / MinutesPerDay;
    Clock.Day = static_cast<int32>((DaysElapsed % 365) + 1);
    Clock.Year = static_cast<int32>((DaysElapsed / 365) + 1);
    RefreshClockFields();
    BroadcastClock();
}

TStatId UVirtualWorldTimeSubsystem::GetStatId() const
{
    RETURN_QUICK_DECLARE_CYCLE_STAT(UVirtualWorldTimeSubsystem, STATGROUP_Tickables);
}

void UVirtualWorldTimeSubsystem::SetClockSpeed(float RealSecondsPerGameMinute)
{
    SecondsPerGameMinute = FMath::Clamp(RealSecondsPerGameMinute, 0.05f, 3600.0f);
}

void UVirtualWorldTimeSubsystem::SetPaused(bool bNewPaused)
{
    bPaused = bNewPaused;
}

void UVirtualWorldTimeSubsystem::SetWorldTime(
    int32 NewDay, int32 NewHour, int32 NewMinute, int32 NewYear)
{
    const int32 SafeYear = FMath::Max(1, NewYear);
    const int32 SafeDay = FMath::Clamp(NewDay, 1, 365);
    const int32 SafeHour = FMath::Clamp(NewHour, 0, 23);
    const int32 SafeMinute = FMath::Clamp(NewMinute, 0, 59);

    Clock.TotalMinutes =
        (static_cast<int64>(SafeYear - 1) * 365 + (SafeDay - 1)) * 24 * 60
        + SafeHour * 60 + SafeMinute;
    Clock.Day = SafeDay;
    Clock.Year = SafeYear;
    AccumulatedSeconds = 0.0f;
    RefreshClockFields();
    BroadcastClock();
}

void UVirtualWorldTimeSubsystem::RefreshClockFields()
{
    const int32 MinuteOfDay = static_cast<int32>(Clock.TotalMinutes % (24 * 60));
    Clock.Hour = MinuteOfDay / 60;
    Clock.Minute = MinuteOfDay % 60;

    // Smooth daylight approximation: sunrise around 06:00, sunset around 18:00.
    const float SolarPhase = (static_cast<float>(MinuteOfDay) / 1440.0f) * 2.0f * PI;
    const float SunHeight = FMath::Sin(SolarPhase - (PI * 0.5f));
    Clock.Daylight = FMath::Clamp((SunHeight + 0.15f) / 1.15f, 0.0f, 1.0f);
    Clock.bIsNight = Clock.Hour < 6 || Clock.Hour >= 19;
}

void UVirtualWorldTimeSubsystem::BroadcastClock()
{
    OnWorldTimeChanged.Broadcast(Clock);
}
