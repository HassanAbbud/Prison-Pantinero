// PrisonPatinteroPlayerController.cpp
#include "PrisonPatinteroPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"

APrisonPatinteroPlayerController::APrisonPatinteroPlayerController()
{
}

void APrisonPatinteroPlayerController::BeginPlay()
{
	Super::BeginPlay();

	// Add the input mapping context
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
		ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		if (DefaultMappingContext)
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}
}

void APrisonPatinteroPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	// Input bindings are handled in the character classes via Enhanced Input
}
