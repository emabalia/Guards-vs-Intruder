// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "AIDirector_DataAsset.generated.h"

UCLASS()
class PROJECT_AIDIRECTOR_API UAIDirector_DataAsset : public UDataAsset
{
	GENERATED_BODY()


public:


	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "AI Director", meta = (ClampMin = "0", UIMin = "0"))
	float UpdateAIDirectorFrequency = 5.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "AI Director", meta = (ClampMin = "0", UIMin = "0"))
	float CloseNPCThreshold = 700.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Tension Meter", meta = (ClampMin = "0", UIMin = "0"))
	float ResetMovingTime = 1.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Tension Meter")
	int32 TensionIncreaseValue = 2;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Tension Meter", meta = (ClampMin = "0", UIMin = "0", ClampMax = "100", UIMax = "100"))
	int32 TensionDecayValue = 1;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Tension Meter", meta = (ClampMin = "0", UIMin = "0"))
	float UpdateTensionFrequency = 1.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Tension Meter", meta = (ClampMin = "0", UIMin = "0", ClampMax = "100", UIMax = "100"))
	int32 MaxTensionValue = 100;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Tension Meter", meta = (ClampMin = "0", UIMin = "0", ClampMax = "100", UIMax = "100"))
	int32 MinTensionThreshold = 30;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Tension Meter", meta = (ClampMin = "0", UIMin = "0", ClampMax = "100", UIMax = "100"))
	int32 MaxTensionThreshold = 60;


};