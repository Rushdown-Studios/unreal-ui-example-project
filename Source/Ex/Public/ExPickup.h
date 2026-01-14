// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ExPickup.generated.h"

UENUM(BlueprintType)
enum class EExPickupType : uint8
{
	Score = 0,
	Ammo,
};

class UBoxComponent;
class UStaticMeshComponent;

UCLASS()
class EX_API AExPickup : public AActor
{
	GENERATED_BODY()

private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Component", meta=(AllowPrivateAccess = true))
	TObjectPtr<UBoxComponent> BoxComponent{};

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Component", meta=(AllowPrivateAccess = true))
	TObjectPtr<UStaticMeshComponent> StaticMeshComponent{};

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pickup")
	EExPickupType PickupType{};

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Pickup")
	FVector PickupTopPosition{};

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Pickup")
	FVector PickupBottomPosition{};

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Pickup")
	bool bPickupActive{ true };

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Pickup")
	FVector ActiveTargetLocation{};

public:
	AExPickup();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaSeconds) override;

private:
	UFUNCTION()
	void OnPickupOverlap(UPrimitiveComponent* OverlappedComponent
		, AActor* OtherActor
		, UPrimitiveComponent* OtherComp
		, int32 OtherBodyIndex
		, bool bFromSweep
		, const FHitResult& SweepResult);

private:
	FTimerHandle PickupResetTimerHandle{};

	void ResetPickup();

};
