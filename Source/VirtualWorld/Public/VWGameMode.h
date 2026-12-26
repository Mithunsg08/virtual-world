#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "VWGameMode.generated.h"

UCLASS()
class VIRTUALWORLD_API AVWGameMode : public AGameModeBase
{
    GENERATED_BODY()
protected:
    virtual void BeginPlay() override;
};
