// Fill out your copyright notice in the Description page of Project Settings.

#include "ExScoreViewModel.h"

void UExScoreViewModel::SetId(int32 InId)
{
	UE_MVVM_SET_PROPERTY_VALUE(Id, InId);
}

const int32& UExScoreViewModel::GetId() const
{
	return Id;
}

void UExScoreViewModel::SetAvatar(UTexture2D* InAvatar)
{
	UE_MVVM_SET_PROPERTY_VALUE(Avatar, InAvatar);
}

const UTexture2D* UExScoreViewModel::GetAvatar() const
{
	return Avatar;
}

void UExScoreViewModel::SetName(FString InName)
{
	UE_MVVM_SET_PROPERTY_VALUE(Name, InName);
}

const FString& UExScoreViewModel::GetName() const
{
	return Name;
}

void UExScoreViewModel::SetScore(int32 InScore)
{
	UE_MVVM_SET_PROPERTY_VALUE(Score, InScore);
}

const int32& UExScoreViewModel::GetScore() const
{
	return Score;
}
