// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MVVMViewModelBase.h"
#include "ExScoreViewModel.generated.h"

UCLASS()
class EX_API UExScoreViewModel : public UMVVMViewModelBase
{
	GENERATED_BODY()

public:
	UFUNCTION()
	void SetId(int32 InId);

	UFUNCTION()
	const int32& GetId() const;

	UFUNCTION()
	void SetAvatar(UTexture2D* InAvatar);

	UFUNCTION()
	const UTexture2D* GetAvatar() const;

	UFUNCTION()
	void SetName(FString InName);

	UFUNCTION()
	const FString& GetName() const;

	UFUNCTION()
	void SetScore(int32 InScore);

	UFUNCTION()
	const int32& GetScore() const;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Setter, Getter, FieldNotify, Category = "HUD")
	int32 Id{};

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Setter, Getter, FieldNotify, Category = "HUD")
	UTexture2D* Avatar{};

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Setter, Getter, FieldNotify, Category = "HUD")
	FString Name{};

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Setter, Getter, FieldNotify, Category = "HUD")
	int32 Score{};

};
