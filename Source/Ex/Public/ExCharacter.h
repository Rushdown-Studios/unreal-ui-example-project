// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "ExCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputAction;
struct FInputActionValue;

UCLASS()
class EX_API AExCharacter : public ACharacter
{
	GENERATED_BODY()

private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Component", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<USpringArmComponent> SpringArmComponent{};

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Component", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UCameraComponent> CameraComponent{};

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TSoftObjectPtr<UInputAction> MoveAction{};

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TSoftObjectPtr<UInputAction> LookAction{};

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TSoftObjectPtr<UInputAction> OpenScoreboardAction{};

protected:
	UPROPERTY(VisibleAnywhere, Transient, BlueprintReadOnly, Category = "Ammo")
	int32 AmmoCount{};

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAmmoUpdated, int32, NewAmmoCount);
	
	UPROPERTY(VisibleAnywhere, Transient, BlueprintReadOnly, Category = "Ammo")
	FOnAmmoUpdated OnAmmoUpdated{};

public:
	UFUNCTION()
	void AddAmmo(int32 AmmoDelta);

	UFUNCTION()
	int32 GetAmmo() const;

	UFUNCTION()
	FOnAmmoUpdated& GetAmmoUpdatedDelegate();

public:
	AExCharacter();

public:
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

private:
	void OnMoveInput(const FInputActionValue& InputValue);
	void OnLookInput(const FInputActionValue& InputValue);
	void OnScoreboardOpenInputTriggered(const FInputActionValue& InputValue);
	void OnScoreboardOpenInputCompleted(const FInputActionValue& InputValue);

};
