#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "VirtualWorldTimeSubsystem.generated.h"

USTRUCT(BlueprintType)
struct FVWWorldClock
{
    GENERATED_BODY()

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Virtual World|Time")
    int64 TotalMinutes = 8 * 60;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Virtual World|Time")
    int32 Day = 1;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Virtual World|Time")
    int32 Year = 1;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Virtual World|Time")
    int32 Hour = 8;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Virtual World|Time")
    int32 Minute = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Virtual World|Time")
    float Daylight = 0.5f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Virtual World|Time")
    bool bIsNight = false;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FVWWorldTimeChanged, const FVWWorldClock&, Clock);

/**
 * Authoritative world clock. One simulated minute advances every configured
 * number of real seconds. Rendering, lighting and NPC schedules subscribe to it.
 */
UCLASS()
class VIRTUALWORLD_API UVirtualWorldTimeSubsystem : public UTickableWorldSubsystem
{
    GENERATED_BODY()

public:
    virtual void Tick(float DeltaTime) override;
    virtual TStatId GetStatId() const override;
    virtual bool IsTickable() const override { return !bPaused; }

    UFUNCTION(BlueprintCallable, Category="Virtual World|Time")
    void SetClockSpeed(float RealSecondsPerGameMinute);

    UFUNCTION(BlueprintCallable, Category="Virtual World|Time")
    void SetPaused(bool bNewPaused);

    UFUNCTION(BlueprintCallable, Category="Virtual World|Time")
    void SetWorldTime(int32 NewDay, int32 NewHour, int32 NewMinute, int32 NewYear);

    UFUNCTION(BlueprintPure, Category="Virtual World|Time")
    FVWWorldClock GetClock() const { return Clock; }

    UFUNCTION(BlueprintPure, Category="Virtual World|Time")
    float GetClockSpeed() const { return SecondsPerGameMinute; }

    UPROPERTY(BlueprintAssignable, Category="Virtual World|Time")
    FVWWorldTimeChanged OnWorldTimeChanged;

private:
    void RefreshClockFields();
    void BroadcastClock();

    UPROPERTY()
    FVWWorldClock Clock;

    UPROPERTY()
    float SecondsPerGameMinute = 1.0f;

    UPROPERTY()
    bool bPaused = false;

    float AccumulatedSeconds = 0.0f;
};
