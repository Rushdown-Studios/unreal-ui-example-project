// Fill out your copyright notice in the Description page of Project Settings.

#include "ExCharacter.h"

#include "ExHUD.h"

#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"

#include "EnhancedInputComponent.h"
#include "InputAction.h"
#include "InputActionValue.h"

void AExCharacter::AddAmmo(int32 AmmoDelta)
{
	const int32 NewAmmoCount = AmmoCount + AmmoDelta;
	AmmoCount = FMath::Clamp(NewAmmoCount, 0, std::numeric_limits<int32>::max());
	OnAmmoUpdated.Broadcast(AmmoCount);
}

int32 AExCharacter::GetAmmo() const
{
	return AmmoCount;
}

AExCharacter::FOnAmmoUpdated& AExCharacter::GetAmmoUpdatedDelegate()
{
	return OnAmmoUpdated;
}

AExCharacter::AExCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	SpringArmComponent = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArmComponent->SetupAttachment(GetRootComponent());

	CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	CameraComponent->SetupAttachment(SpringArmComponent);
}

void AExCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	check(EnhancedInputComponent != nullptr);

	EnhancedInputComponent->BindAction(MoveAction.LoadSynchronous()
		, ETriggerEvent::Triggered
		, this
		, &ThisClass::OnMoveInput);

	EnhancedInputComponent->BindAction(LookAction.LoadSynchronous()
		, ETriggerEvent::Triggered
		, this
		, &ThisClass::OnLookInput);

	EnhancedInputComponent->BindAction(OpenScoreboardAction.LoadSynchronous()
		, ETriggerEvent::Triggered
		, this
		, &ThisClass::OnScoreboardOpenInputTriggered);

	EnhancedInputComponent->BindAction(OpenScoreboardAction.LoadSynchronous()
		, ETriggerEvent::Completed
		, this
		, &ThisClass::OnScoreboardOpenInputCompleted);
}

void AExCharacter::OnMoveInput(const FInputActionValue& InputValue)
{
	const FVector2D MoveIntent = InputValue.Get<FVector2D>();
	const FVector2D ClampedMoveIntent = MoveIntent.GetClampedToMaxSize(1.0f);

	AddMovementInput(GetActorForwardVector(), MoveIntent.Y);
	AddMovementInput(GetActorRightVector(), MoveIntent.X);
}

void AExCharacter::OnLookInput(const FInputActionValue& InputValue)
{
	const FVector2D LookIntent = InputValue.Get<FVector2D>();

	AddControllerYawInput(LookIntent.X);
	AddControllerPitchInput(LookIntent.Y);
}

void AExCharacter::OnScoreboardOpenInputTriggered(const FInputActionValue& InputValue)
{
	APlayerController* PC = GetController<APlayerController>();
	check(PC != nullptr);

	AExHUD* ExHUD = PC->GetHUD<AExHUD>();
	check(ExHUD != nullptr);

	ExHUD->SetScoreboardState(true);
}

void AExCharacter::OnScoreboardOpenInputCompleted(const FInputActionValue& InputValue)
{
	APlayerController* PC = GetController<APlayerController>();
	check(PC != nullptr);

	AExHUD* ExHUD = PC->GetHUD<AExHUD>();
	check(ExHUD != nullptr);

	ExHUD->SetScoreboardState(false);
}
