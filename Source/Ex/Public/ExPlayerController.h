#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "ExPlayerController.generated.h"

class UInputMappingContext;

UCLASS()
class EX_API AExPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TSoftObjectPtr<UInputMappingContext> InputMappingContext{};

public:
	virtual void ReceivedPlayer() override;

};
