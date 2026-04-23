// WardenCharacter.h
#pragma once

#include "CoreMinimal.h"
#include "PPCharacterBase.h"
#include "InputActionValue.h"
#include "WardenCharacter.generated.h"

UCLASS()
class PRISON_PANTINERO_API AWardenCharacter : public APPCharacterBase
{
	GENERATED_BODY()

public:
	AWardenCharacter();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	// ── Camera ──
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	class USpringArmComponent* CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	class UCameraComponent* FollowCamera;

	// ── Guard Line Constraint ──
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GuardLine")
	float GuardLineY = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GuardLine")
	float GuardLineMinX = -1000.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GuardLine")
	float GuardLineMaxX = 1000.0f;

	// ── Push Mechanic ──
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Push")
	float PushRange = 250.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Push")
	float PushKnockbackDistance = 500.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Push")
	float PushCooldown = 1.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Push")
	bool bCanPush = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Push")
	float PushStaminaCost = 10.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Push")
	float PushHalfAngle = 60.0f;

	// ── Audio ──
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Audio")
	class USoundBase* PushSound;

	// ── Input Handlers ──
	void Move(const FInputActionValue& Value);
	void PushInput(const FInputActionValue& Value);
	void SprintStart(const FInputActionValue& Value);
	void SprintStop(const FInputActionValue& Value);
	void UsePickupInput(const FInputActionValue& Value);

	// ── RPCs ──
	UFUNCTION(Server, Reliable)
	void Server_Push();

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_PushEffect(FVector PushOrigin);

	// ── Input Actions (assign in Blueprint) ──
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	class UInputMappingContext* WardenMappingContext;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	class UInputAction* IA_Move;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	class UInputAction* IA_Push;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	class UInputAction* IA_Sprint;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	class UInputAction* IA_UsePickup;

private:
	FTimerHandle PushCooldownTimer;
	void ResetPushCooldown();
	void ConstrainToGuardLine();
};
