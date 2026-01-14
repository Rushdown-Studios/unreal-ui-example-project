// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MVVMViewModelBase.h"
#include "ExHUDViewModel.generated.h"

class UExScoreViewModel;

UCLASS()
class EX_API UExHUDViewModel : public UMVVMViewModelBase
{
	GENERATED_BODY()

public:
	UFUNCTION()
	void SetAmmo(int32 InAmmo);

	UFUNCTION()
	const int32& GetAmmo() const;

	UFUNCTION()
	const TArray<UExScoreViewModel*>& GetScores() const;

	UFUNCTION()
	void SetShowScoreboard(bool bInShowScoreboard);

	UFUNCTION()
	const bool& GetShowScoreboard() const;

	UFUNCTION()
	UExScoreViewModel* GetOrAddScore(int32 PlayerId);

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Setter, Getter, FieldNotify, Category = "HUD")
	int32 Ammo{};

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Getter, FieldNotify, Category = "HUD")
	TArray<UExScoreViewModel*> Scores{};

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Setter="SetShowScoreboard", Getter="GetShowScoreboard", FieldNotify, Category = "HUD")
	bool bShowScoreboard{ false };

};
