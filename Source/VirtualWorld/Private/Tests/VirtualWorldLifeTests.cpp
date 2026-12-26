#if WITH_DEV_AUTOMATION_TESTS

#include "Misc/AutomationTest.h"
#include "VirtualWorldLifeSubsystem.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
    FVirtualWorldLifeStageBoundariesTest,
    "VirtualWorld.Life.StageBoundaries",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FVirtualWorldLifeStageBoundariesTest::RunTest(const FString& Parameters)
{
    TestEqual(TEXT("Newborn is a baby"),
        UVirtualWorldLifeSubsystem::GetLifeStageForAgeDays(0), EVWLifeStage::Baby);
    TestEqual(TEXT("Age 2 is toddler"),
        UVirtualWorldLifeSubsystem::GetLifeStageForAgeDays(2 * 365), EVWLifeStage::Toddler);
    TestEqual(TEXT("Age 5 is child"),
        UVirtualWorldLifeSubsystem::GetLifeStageForAgeDays(5 * 365), EVWLifeStage::Child);
    TestEqual(TEXT("Age 13 is teenager"),
        UVirtualWorldLifeSubsystem::GetLifeStageForAgeDays(13 * 365), EVWLifeStage::Teenager);
    TestEqual(TEXT("Age 18 is young adult"),
        UVirtualWorldLifeSubsystem::GetLifeStageForAgeDays(18 * 365), EVWLifeStage::YoungAdult);
    TestEqual(TEXT("Age 30 is adult"),
        UVirtualWorldLifeSubsystem::GetLifeStageForAgeDays(30 * 365), EVWLifeStage::Adult);
    TestEqual(TEXT("Age 60 is senior"),
        UVirtualWorldLifeSubsystem::GetLifeStageForAgeDays(60 * 365), EVWLifeStage::Senior);
    TestEqual(TEXT("Age 100 is elder"),
        UVirtualWorldLifeSubsystem::GetLifeStageForAgeDays(100 * 365), EVWLifeStage::Elder);
    return true;
}

#endif
