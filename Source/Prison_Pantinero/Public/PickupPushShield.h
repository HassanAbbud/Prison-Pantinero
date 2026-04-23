// PickupPushShield.h
#pragma once

#include "CoreMinimal.h"
#include "PickupBase.h"
#include "PickupPushShield.generated.h"

UCLASS()
class PRISON_PANTINERO_API APickupPushShield : public APickupBase
{
	GENERATED_BODY()
public:
	APickupPushShield()
	{
		PickupType = EPickupType::PushShield;
		PickupName = TEXT("Push Shield");
	}
};
