// Fill out your copyright notice in the Description page of Project Settings.

#include "ExHUDViewModel.h"

#include "ExScoreViewModel.h"
#include "ExCharacter.h"

void UExHUDViewModel::SetAmmo(int32 InAmmo)
{
	UE_MVVM_SET_PROPERTY_VALUE(Ammo, InAmmo);
}

const int32& UExHUDViewModel::GetAmmo() const
{
	return Ammo;
}

const TArray<UExScoreViewModel*>& UExHUDViewModel::GetScores() const
{
	return Scores;
}

void UExHUDViewModel::SetShowScoreboard(bool bInShowScoreboard)
{
	UE_MVVM_SET_PROPERTY_VALUE(bShowScoreboard, bInShowScoreboard);
}

const bool& UExHUDViewModel::GetShowScoreboard() const
{
	return bShowScoreboard;
}

UExScoreViewModel* UExHUDViewModel::GetOrAddScore(int32 PlayerId)
{
	UExScoreViewModel** FoundScore = Scores.FindByPredicate([&PlayerId](const UExScoreViewModel* Score) {
		return Score->GetId() == PlayerId;
	});
	if (FoundScore != nullptr)
	{
		return *FoundScore;
	}

	UExScoreViewModel* NewScore = NewObject<UExScoreViewModel>(this);
	NewScore->SetId(PlayerId);

	Scores.Add(NewScore);
	UE_MVVM_BROADCAST_FIELD_VALUE_CHANGED(Scores);

	return NewScore;
}
