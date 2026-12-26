#pragma once
#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"

class UVirtualWorldLifeSubsystem;
class SEditableTextBox;

// Text-only playable screen: create a life, age year by year, make choices.
class SVWLifeScreen : public SCompoundWidget
{
public:
    SLATE_BEGIN_ARGS(SVWLifeScreen) : _Life(nullptr) {}
        SLATE_ARGUMENT(UVirtualWorldLifeSubsystem*, Life)
    SLATE_END_ARGS()

    void Construct(const FArguments& Args);

private:
    void Born(FName Gender);
    void NextYear();
    void Choose(bool bFirst);

    TWeakObjectPtr<UVirtualWorldLifeSubsystem> Life;
    TSharedPtr<SEditableTextBox> NameBox;
    FString Story = TEXT("Type your name, then choose how you are born.");
    FString OptionA, OptionB;
    int32 Health = 100, Knowledge = 0, Age = 0;
    int64 Money = 0;
    bool bAlive = false, bChoosing = false, bStudied = false;
};
