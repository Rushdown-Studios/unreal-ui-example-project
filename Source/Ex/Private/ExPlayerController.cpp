// Fill out your copyright notice in the Description page of Project Settings.

#include "ExPlayerController.h"

#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"

void AExPlayerController::ReceivedPlayer()
{
	ULocalPlayer* LocalPlayer = GetLocalPlayer();
	if (LocalPlayer == nullptr)
	{
		return;
	}

	UEnhancedInputLocalPlayerSubsystem* EnhancedInputSubsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
	if (EnhancedInputSubsystem != nullptr)
	{
		EnhancedInputSubsystem->AddMappingContext(InputMappingContext.LoadSynchronous(), 0);
	}
}
