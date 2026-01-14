#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "ExDebugToolsSubsystem.generated.h"

class FExDebugToolsInputProcessor;

UCLASS()
class UExDebugToolsSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

protected:
	void Tick(float DeltaSeconds);

private:
	friend FExDebugToolsInputProcessor;
	TSharedPtr<FExDebugToolsInputProcessor> InputProcessor{};

	bool bShowDebugTools { false };

	int32 LastPlayerCount{};
	int32 SelectedPlayerIndex{};

};