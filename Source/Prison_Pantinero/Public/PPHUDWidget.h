// PPHUDWidget.h
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PPHUDWidget.generated.h"

UCLASS()
class PRISON_PANTINERO_API UPPHUDWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	// ── Bound to WBP text blocks ──
	UPROPERTY(BlueprintReadOnly, Category = "HUD")
	float DisplayTimeRemaining = 0.0f;

	UPROPERTY(BlueprintReadOnly, Category = "HUD")
	int32 DisplayCountdown = 0;

	UPROPERTY(BlueprintReadOnly, Category = "HUD")
	int32 DisplayPrisonersEscaped = 0;

	UPROPERTY(BlueprintReadOnly, Category = "HUD")
	int32 DisplayWardenScore = 0;

	UPROPERTY(BlueprintReadOnly, Category = "HUD")
	int32 DisplayMyScore = 0;

	UPROPERTY(BlueprintReadOnly, Category = "HUD")
	FString DisplayRoundState = TEXT("Waiting...");

	UPROPERTY(BlueprintReadOnly, Category = "HUD")
	float DisplayStamina = 100.0f;

	UPROPERTY(BlueprintReadOnly, Category = "HUD")
	bool DisplayHasPickup = false;

	UPROPERTY(BlueprintReadOnly, Category = "HUD")
	FString DisplayPickupName = TEXT("");

	UPROPERTY(BlueprintReadOnly, Category = "HUD")
	bool DisplayCanPush = true;

	UPROPERTY(BlueprintReadOnly, Category = "HUD")
	FString DisplayResultMessage = TEXT("");
};
