#include "ExDebugToolsSubsystem.h"

#include "Framework/Application/SlateApplication.h"
#include "Framework/Application/IInputProcessor.h"

#include "SlateIM.h"
#include "Styling/SlateTypes.h"
#include "Widgets/Text/STextBlock.h"

#include "GameFramework/GameState.h"
#include "GameFramework/PlayerState.h"

#include "ExCharacter.h"

DEFINE_LOG_CATEGORY_STATIC(LogExDebugToolsSubsystem, Log, All);

class FExDebugToolsInputProcessor : public IInputProcessor
{
public:
	FExDebugToolsInputProcessor(UExDebugToolsSubsystem* InDebugToolsSubsystem);

	virtual void Tick(const float DeltaTime, FSlateApplication& SlateApp, TSharedRef<ICursor> Cursor) override;
	virtual bool HandleKeyDownEvent(FSlateApplication& SlateApp, const FKeyEvent& InKeyEvent) override;

	virtual const TCHAR* GetDebugName() const override;

private:
	UExDebugToolsSubsystem* DebugToolsSubsystem{};

};

FExDebugToolsInputProcessor::FExDebugToolsInputProcessor(UExDebugToolsSubsystem* InDebugToolsSubsystem)
	: DebugToolsSubsystem(InDebugToolsSubsystem)
{
}

void FExDebugToolsInputProcessor::Tick(const float DeltaTime, FSlateApplication& SlateApp, TSharedRef<ICursor> Cursor)
{
}

bool FExDebugToolsInputProcessor::HandleKeyDownEvent(FSlateApplication& SlateApp, const FKeyEvent& InKeyEvent)
{
	const FModifierKeysState& ModifierKeyState = InKeyEvent.GetModifierKeys();
	const FKey& Key = InKeyEvent.GetKey();
	if (ModifierKeyState.IsControlDown() && ModifierKeyState.IsShiftDown() && Key == EKeys::Q)
	{
		DebugToolsSubsystem->bShowDebugTools = !DebugToolsSubsystem->bShowDebugTools;
		return true;
	}

	return false;
}

const TCHAR* FExDebugToolsInputProcessor::GetDebugName() const
{
	return TEXT("ExDebugToolsInputProcessor");
}

void UExDebugToolsSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	UE_LOG(LogExDebugToolsSubsystem, Log, TEXT("Initialize()"));

	FSlateApplication& SlateApp = FSlateApplication::Get();
	SlateApp.OnPreTick().AddUObject(this, &ThisClass::Tick);

	InputProcessor = MakeShared<FExDebugToolsInputProcessor>(this);
	SlateApp.RegisterInputPreProcessor(InputProcessor);
}

void UExDebugToolsSubsystem::Deinitialize()
{
	FSlateApplication& SlateApp = FSlateApplication::Get();
	SlateApp.OnPreTick().RemoveAll(this);

	SlateApp.UnregisterInputPreProcessor(InputProcessor);
	InputProcessor.Reset();

	Super::Deinitialize();
}

void UExDebugToolsSubsystem::Tick(float DeltaSeconds)
{
	UGameInstance* GameInstance = GetGameInstance();
	check(GameInstance != nullptr);

	APlayerController* PC = GameInstance->GetFirstLocalPlayerController();
	if (PC != nullptr)
	{
		PC->SetShowMouseCursor(bShowDebugTools);
	}

	if (!bShowDebugTools)
	{
		return;
	}

	if (SlateIM::BeginViewportRoot(TEXT("ExDebugToolsViewport"), GameInstance->GetGameViewportClient()))
	{
		SlateIM::BeginBorder(TEXT("ToolPanel.GroupBorder"));
		{
			UWorld* World = GameInstance->GetWorld();

			AGameStateBase* GameState{};
			if (World != nullptr)
			{
				GameState = World->GetGameState();
			}

			TArray<APlayerState*> PlayerStates{};
			if (GameState != nullptr)
			{
				PlayerStates = GameState->PlayerArray;
			}

			TArray<FString> PlayerStrings{};
			PlayerStrings.Reserve(PlayerStates.Num() + 1);

			PlayerStrings.Add(TEXT("None"));
			for (const APlayerState* PlayerState : PlayerStates)
			{
				PlayerStrings.Add(PlayerState->GetPlayerName());
			}

			SlateIM::HAlign(HAlign_Fill);
			SlateIM::VAlign(VAlign_Top);

			const bool bShouldRefreshPlayerCombo = PlayerStates.Num() != LastPlayerCount;
			SlateIM::ComboBox(PlayerStrings, SelectedPlayerIndex, bShouldRefreshPlayerCombo);

			LastPlayerCount = PlayerStates.Num();

			APlayerState* SelectedPlayer = SelectedPlayerIndex > 0
				? PlayerStates[SelectedPlayerIndex - 1]
				: nullptr;

			if (SelectedPlayer == nullptr)
			{
				SlateIM::BeginDisabledState();
			}

			SlateIM::HAlign(HAlign_Fill);
			SlateIM::VAlign(VAlign_Top);
			if (SlateIM::Button(TEXT("Add Ammo")))
			{
				AExCharacter* ExCharacter = SelectedPlayer->GetPawn<AExCharacter>();
				if (ExCharacter != nullptr)
				{
					ExCharacter->AddAmmo(1);
				}
			}

			SlateIM::HAlign(HAlign_Fill);
			SlateIM::VAlign(VAlign_Top);
			if (SlateIM::Button(TEXT("Add Score")))
			{
				const int32 CurrentScore = SelectedPlayer->GetScore();
				SelectedPlayer->SetScore(CurrentScore + 1);
			}

			if (SelectedPlayer == nullptr)
			{
				SlateIM::EndDisabledState();
			}
		}
		SlateIM::EndBorder();
	}
	SlateIM::EndRoot();
}
