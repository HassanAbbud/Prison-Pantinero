// PickupSpeedBoost.h
#pragma once

#include "CoreMinimal.h"
#include "PickupBase.h"
#include "PickupSpeedBoost.generated.h"

UCLASS()
class PRISON_PANTINERO_API APickupSpeedBoost : public APickupBase
{
	GENERATED_BODY()
public:
	APickupSpeedBoost()
	{
		PickupType = EPickupType::SpeedBoost;
		PickupName = TEXT("Speed Boost");
	}
};
