// PPCharacterBase.cpp
#include "PPCharacterBase.h"
#include "PickupBase.h"
#include "Net/UnrealNetwork.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "TimerManager.h"

APPCharacterBase::APPCharacterBase()
{
	PrimaryActorTick.bCanEverTick = true;
	bReplicates = true;

	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}

void APPCharacterBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (HasAuthority())
	{
		UpdateStamina(DeltaTime);
		UpdateMovementSpeed();
	}
}

void APPCharacterBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

void APPCharacterBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(APPCharacterBase, Stamina);
	DOREPLIFETIME(APPCharacterBase, bIsSprinting);
	DOREPLIFETIME(APPCharacterBase, HeldPickupClass);
	DOREPLIFETIME(APPCharacterBase, bHasPickup);
	DOREPLIFETIME(APPCharacterBase, Score);
	DOREPLIFETIME(APPCharacterBase, bHasSpeedBoost);
	DOREPLIFETIME(APPCharacterBase, bHasPushShield);
	DOREPLIFETIME(APPCharacterBase, bHasScoreMultiplier);
}

void APPCharacterBase::UpdateStamina(float DeltaTime)
{
	if (bIsSprinting && Stamina > 0.0f)
	{
		Stamina = FMath::Max(0.0f, Stamina - StaminaDrainRate * DeltaTime);
		if (Stamina <= 0.0f)
		{
			bIsSprinting = false;
		}
	}
	else if (!bIsSprinting && Stamina < MaxStamina)
	{
		Stamina = FMath::Min(MaxStamina, Stamina + StaminaRegenRate * DeltaTime);
	}
}

void APPCharacterBase::UpdateMovementSpeed()
{
	float TargetSpeed = bIsSprinting ? SprintSpeed : WalkSpeed;

	if (bHasSpeedBoost)
	{
		TargetSpeed *= SpeedBoostMultiplier;
	}

	GetCharacterMovement()->MaxWalkSpeed = TargetSpeed;
}

void APPCharacterBase::StartSprint()
{
	if (Stamina > 0.0f)
	{
		bIsSprinting = true;
	}
}

void APPCharacterBase::StopSprint()
{
	bIsSprinting = false;
}

void APPCharacterBase::CollectPickup(TSubclassOf<APickupBase> PickupClass)
{
	if (HasAuthority())
	{
		HeldPickupClass = PickupClass;
		bHasPickup = true;
		AddScore(10); // Pickup collected points
	}
}

void APPCharacterBase::Server_UsePickup_Implementation()
{
	if (!bHasPickup || !HeldPickupClass) return;

	Multicast_ApplyPickupEffect(HeldPickupClass);

	HeldPickupClass = nullptr;
	bHasPickup = false;
}

void APPCharacterBase::Multicast_ApplyPickupEffect_Implementation(TSubclassOf<APickupBase> PickupClass)
{
	if (!PickupClass) return;

	APickupBase* DefaultPickup = PickupClass->GetDefaultObject<APickupBase>();
	if (!DefaultPickup) return;

	switch (DefaultPickup->PickupType)
	{
	case EPickupType::SpeedBoost:
		bHasSpeedBoost = true;
		if (HasAuthority())
		{
			GetWorldTimerManager().SetTimer(SpeedBoostTimerHandle, this,
				&APPCharacterBase::ClearSpeedBoost, 5.0f, false);
		}
		break;

	case EPickupType::PushShield:
		bHasPushShield = true;
		break;

	case EPickupType::StaminaRefill:
		Stamina = MaxStamina;
		break;

	case EPickupType::ScoreMultiplier:
		bHasScoreMultiplier = true;
		if (HasAuthority())
		{
			GetWorldTimerManager().SetTimer(ScoreMultiplierTimerHandle, this,
				&APPCharacterBase::ClearScoreMultiplier, 10.0f, false);
		}
		break;
	}
}

void APPCharacterBase::AddScore(int32 Points)
{
	if (HasAuthority())
	{
		int32 FinalPoints = bHasScoreMultiplier ? Points * 2 : Points;
		Score += FinalPoints;
	}
}

void APPCharacterBase::ClearSpeedBoost()
{
	bHasSpeedBoost = false;
}

void APPCharacterBase::ClearScoreMultiplier()
{
	bHasScoreMultiplier = false;
}
