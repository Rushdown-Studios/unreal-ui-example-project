// Fill out your copyright notice in the Description page of Project Settings.

#include "ExHUD.h"

#include "Blueprint/UserWidget.h"
#include "View/MVVMView.h"

#include "ExCharacter.h"
#include "ExHUDViewModel.h"
#include "ExScoreViewModel.h"

#include "GameFramework/GameStateBase.h"
#include "GameFramework/PlayerState.h"

void AExHUD::BeginPlay()
{
	Super::BeginPlay();

	APlayerController* PlayerController = GetOwningPlayerController();
	check(PlayerController != nullptr);

	OnPossessedPawnChanged(nullptr, PlayerController->GetPawn());

	PlayerController->OnPossessedPawnChanged.AddDynamic(this, &ThisClass::OnPossessedPawnChanged);

	HUDWidget = CreateWidget<UUserWidget>(PlayerController, HUDWidgetClass);
	HUDWidget->AddToPlayerScreen();

	UMVVMView* MVVMView = HUDWidget->GetExtension<UMVVMView>();
	check(MVVMView != nullptr);

	HUDViewModel = NewObject<UExHUDViewModel>(this);
	MVVMView->SetViewModelByClass(HUDViewModel);
}

void AExHUD::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	HUDWidget->RemoveFromParent();
	HUDWidget = nullptr;

	Super::EndPlay(EndPlayReason);
}

void AExHUD::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	UWorld* World = GetWorld();
	check(World != nullptr);

	AGameStateBase* GameState = GetWorld()->GetGameState();
	check(GameState != nullptr);

	for (APlayerState* PlayerState : GameState->PlayerArray)
	{
		UExScoreViewModel* PlayerScoreVM = HUDViewModel->GetOrAddScore(PlayerState->GetPlayerId());
		check(PlayerScoreVM != nullptr);

		PlayerScoreVM->SetName(PlayerState->GetPlayerName());
		PlayerScoreVM->SetScore(PlayerState->GetScore());
	}
}

void AExHUD::SetScoreboardState(bool bShowState)
{
	HUDViewModel->SetShowScoreboard(bShowState);
}

void AExHUD::OnPossessedPawnChanged(APawn* OldPawn, APawn* NewPawn)
{
	AExCharacter* OldExCharacter = Cast<AExCharacter>(OldPawn);
	if (OldExCharacter != nullptr)
	{
		OldExCharacter->GetAmmoUpdatedDelegate().RemoveAll(this);
	}

	AExCharacter* NewExCharacter = Cast<AExCharacter>(NewPawn);
	if (NewExCharacter != nullptr)
	{
		NewExCharacter->GetAmmoUpdatedDelegate().AddDynamic(this, &ThisClass::OnAmmoUpdated);
	}
}

void AExHUD::OnAmmoUpdated(int32 NewAmmoCount)
{
	HUDViewModel->SetAmmo(NewAmmoCount);
}
