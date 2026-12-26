#include "VWGameMode.h"
#include "SVWLifeScreen.h"
#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "VirtualWorldLifeSubsystem.h"

void AVWGameMode::BeginPlay()
{
    Super::BeginPlay();
    if (!GEngine || !GEngine->GameViewport) return;

    GEngine->GameViewport->AddViewportWidgetContent(
        SNew(SVWLifeScreen)
        .Life(GetGameInstance()->GetSubsystem<UVirtualWorldLifeSubsystem>()));

    if (APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0))
    {
        PC->bShowMouseCursor = true;
        PC->SetInputMode(FInputModeUIOnly());
    }
}
