// PickupScoreMultiplier.h
#pragma once

#include "CoreMinimal.h"
#include "PickupBase.h"
#include "PickupScoreMultiplier.generated.h"

UCLASS()
class PRISON_PANTINERO_API APickupScoreMultiplier : public APickupBase
{
	GENERATED_BODY()
public:
	APickupScoreMultiplier()
	{
		PickupType = EPickupType::ScoreMultiplier;
		PickupName = TEXT("Score Multiplier");
	}
};
