// PrisonPatinteroPlayerController.h
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "PrisonPatinteroPlayerController.generated.h"

UCLASS()
class PRISON_PANTINERO_API APrisonPatinteroPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	APrisonPatinteroPlayerController();

	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

	// ── Input Actions (set in Blueprint or DefaultInput.ini) ──
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	class UInputMappingContext* DefaultMappingContext;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	class UInputAction* MoveAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	class UInputAction* PushAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	class UInputAction* SprintAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	class UInputAction* UsePickupAction;
};
