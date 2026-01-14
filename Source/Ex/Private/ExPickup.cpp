// Fill out your copyright notice in the Description page of Project Settings.

#include "ExPickup.h"

#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"

#include "GameFramework/PlayerState.h"
#include "Kismet/GameplayStatics.h"

#include "ExCharacter.h"

AExPickup::AExPickup()
{
	PrimaryActorTick.bCanEverTick = true;

	BoxComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("Box"));
	SetRootComponent(BoxComponent);

	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMeshComponent->SetupAttachment(BoxComponent);
}

void AExPickup::BeginPlay()
{
	Super::BeginPlay();

	BoxComponent->OnComponentBeginOverlap.AddDynamic(this, &ThisClass::OnPickupOverlap);

	const FVector BoxExtents = BoxComponent->GetScaledBoxExtent();
	const float BoxHeight = BoxExtents.Z * 2.0f;

	PickupTopPosition = GetActorLocation() + (GetActorUpVector() * BoxHeight * 0.1f);
	PickupBottomPosition = GetActorLocation() - (GetActorUpVector() * BoxHeight * 0.1f);

	SetActorLocation(PickupBottomPosition);
	ActiveTargetLocation = PickupTopPosition;
}

void AExPickup::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	const FVector CurrentLocation = GetActorLocation();
	const FVector NewLocation = FMath::VInterpConstantTo(CurrentLocation, ActiveTargetLocation, DeltaTime, 10.0f);
	SetActorLocation(NewLocation);

	if (NewLocation.Equals(ActiveTargetLocation))
	{
		if (ActiveTargetLocation.Equals(PickupTopPosition))
		{
			ActiveTargetLocation = PickupBottomPosition;
		}
		else
		{
			ActiveTargetLocation = PickupTopPosition;
		}
	}
}

void AExPickup::OnPickupOverlap(UPrimitiveComponent* OverlappedComponent
	, AActor* OtherActor
	, UPrimitiveComponent* OtherComp
	, int32 OtherBodyIndex
	, bool bFromSweep
	, const FHitResult& SweepResult)
{
	if (!bPickupActive)
	{
		return;
	}

	AExCharacter* ExCharacter = Cast<AExCharacter>(OtherActor);
	if (ExCharacter == nullptr)
	{
		return;
	}

	if (PickupType == EExPickupType::Ammo)
	{
		ExCharacter->AddAmmo(10);
	}
	else
	{
		APlayerController* PC = ExCharacter->GetController<APlayerController>();
		if (PC != nullptr)
		{
			ULocalPlayer* LP = PC->GetLocalPlayer();
			if (LP != nullptr)
			{
				FUniqueNetIdRepl UniqueId = LP->GetPreferredUniqueNetId();
				APlayerState* PlayerState = UGameplayStatics::GetPlayerStateFromUniqueNetId(GetWorld(), UniqueId);
				if (PlayerState != nullptr)
				{
					const int32 CurrentScore = PlayerState->GetScore();
					PlayerState->SetScore(CurrentScore + 1);
				}
			}
		}
	}

	bPickupActive = false;
	StaticMeshComponent->SetVisibility(false);

	GetWorldTimerManager().SetTimer(PickupResetTimerHandle, this, &ThisClass::ResetPickup, 5.0f);
}

void AExPickup::ResetPickup()
{
	bPickupActive = true;

	StaticMeshComponent->SetVisibility(true);

	SetActorLocation(PickupBottomPosition);
	ActiveTargetLocation = PickupTopPosition;
}
