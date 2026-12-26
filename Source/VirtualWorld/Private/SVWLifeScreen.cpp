#include "SVWLifeScreen.h"
#include "VirtualWorldLifeSubsystem.h"
#include "Styling/CoreStyle.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Input/SEditableTextBox.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Text/STextBlock.h"

void SVWLifeScreen::Construct(const FArguments& Args)
{
    Life = Args._Life;

    auto Button = [](TFunction<FString()> Label, TFunction<bool()> Show, TFunction<void()> Click)
    {
        return SNew(SButton)
            .Visibility_Lambda([Show] { return Show() ? EVisibility::Visible : EVisibility::Collapsed; })
            .OnClicked_Lambda([Click] { Click(); return FReply::Handled(); })
            [ SNew(STextBlock).Text_Lambda([Label] { return FText::FromString(Label()); }) ];
    };
    auto NotBorn = [this] { return !bAlive; };
    auto Living = [this] { return bAlive && !bChoosing; };
    auto Choosing = [this] { return bAlive && bChoosing; };

    ChildSlot
    [
        SNew(SBorder)
        .BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
        .BorderBackgroundColor(FLinearColor(0.02f, 0.02f, 0.05f))
        .HAlign(HAlign_Center).VAlign(VAlign_Center)
        [
            SNew(SBox).WidthOverride(700)
            [
                SNew(SVerticalBox)
                + SVerticalBox::Slot().AutoHeight().Padding(8)
                [ SNew(STextBlock).AutoWrapText(true).Text_Lambda([this] { return FText::FromString(Story); }) ]
                + SVerticalBox::Slot().AutoHeight().Padding(8)
                [ SNew(STextBlock).Text_Lambda([this] { return FText::FromString(FString::Printf(
                    TEXT("Age %d   Health %d   Knowledge %d   Money %lld"), Age, Health, Knowledge, Money)); }) ]
                + SVerticalBox::Slot().AutoHeight().Padding(8)
                [ SAssignNew(NameBox, SEditableTextBox).HintText(FText::FromString(TEXT("Your name")))
                    .Visibility_Lambda([this] { return bAlive ? EVisibility::Collapsed : EVisibility::Visible; }) ]
                + SVerticalBox::Slot().AutoHeight().Padding(4)
                [ Button([] { return FString(TEXT("Be born as a boy")); }, NotBorn, [this] { Born("Male"); }) ]
                + SVerticalBox::Slot().AutoHeight().Padding(4)
                [ Button([] { return FString(TEXT("Be born as a girl")); }, NotBorn, [this] { Born("Female"); }) ]
                + SVerticalBox::Slot().AutoHeight().Padding(4)
                [ Button([] { return FString(TEXT("Live one more year")); }, Living, [this] { NextYear(); }) ]
                + SVerticalBox::Slot().AutoHeight().Padding(4)
                [ Button([this] { return OptionA; }, Choosing, [this] { Choose(true); }) ]
                + SVerticalBox::Slot().AutoHeight().Padding(4)
                [ Button([this] { return OptionB; }, Choosing, [this] { Choose(false); }) ]
            ]
        ]
    ];
}

void SVWLifeScreen::Born(FName Gender)
{
    if (!Life.IsValid()) return;
    FVWNewLifeRequest Request;
    const FString Name = NameBox->GetText().ToString().TrimStartAndEnd();
    if (!Name.IsEmpty()) Request.CharacterName = Name;
    Request.GenderPresentation = Gender;

    FVWLifeProfile Profile;
    if (!Life->CreateNewLife(Request, Profile)) return;

    static const TCHAR* Homes[] = { TEXT("an extremely poor"), TEXT("a poor"),
        TEXT("a middle class"), TEXT("a rich"), TEXT("a very rich") };
    Money = Profile.StartingFunds;
    Health = 100; Knowledge = 0; Age = 0;
    bAlive = true; bChoosing = false; bStudied = false;
    Story = FString::Printf(TEXT("Day 1. %s is born into %s home."),
        *Profile.CharacterName, Homes[static_cast<int32>(Profile.HouseholdTier)]);
}

void SVWLifeScreen::NextYear()
{
    if (!Life.IsValid() || !Life->AdvanceLifeByDays(365)) return;
    ++Age;
    bChoosing = true;
    if (Age > 50) Health -= FMath::RandRange(0, 4);

    if (Age < 5)       { Story = TEXT("You are learning to walk and you fall.");
                         OptionA = TEXT("Get up and try again"); OptionB = TEXT("Cry for help"); }
    else if (Age < 18) { Story = TEXT("School exams are coming.");
                         OptionA = TEXT("Study hard"); OptionB = TEXT("Play with friends"); }
    else if (Age < 60) { Story = TEXT("A new year of adult life. What matters most?");
                         OptionA = TEXT("Work extra hours"); OptionB = TEXT("Look after your health"); }
    else               { Story = TEXT("Your body is slowing down.");
                         OptionA = TEXT("Keep working"); OptionB = TEXT("Rest with family"); }

    if (Health <= 0) { bAlive = false; Story = FString::Printf(TEXT("Your life ended at %d."), Age); }
}

void SVWLifeScreen::Choose(bool bFirst)
{
    bChoosing = false;
    if (Age < 5)       { Health -= bFirst ? 2 : 0; Knowledge += bFirst ? 2 : 1; }
    else if (Age < 18) { Knowledge += bFirst ? 5 : 1; Health = FMath::Min(100, Health + (bFirst ? 0 : 2)); bStudied |= bFirst; }
    else if (bFirst)   { Money += 1000 + Knowledge * (bStudied ? 200 : 50); Health -= 3; }
    else               { Health = FMath::Min(100, Health + 5); }
    Story = TEXT("Your choice will shape what comes next.");
    if (Health <= 0) { bAlive = false; Story = FString::Printf(TEXT("Your life ended at %d."), Age); }
}
