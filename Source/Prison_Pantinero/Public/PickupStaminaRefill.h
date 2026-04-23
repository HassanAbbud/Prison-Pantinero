// PickupStaminaRefill.h
#pragma once

#include "CoreMinimal.h"
#include "PickupBase.h"
#include "PickupStaminaRefill.generated.h"

UCLASS()
class PRISON_PANTINERO_API APickupStaminaRefill : public APickupBase
{
	GENERATED_BODY()
public:
	APickupStaminaRefill()
	{
		PickupType = EPickupType::StaminaRefill;
		PickupName = TEXT("Stamina Refill");
	}
};
