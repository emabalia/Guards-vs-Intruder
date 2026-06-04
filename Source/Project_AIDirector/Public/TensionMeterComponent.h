// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"

#include "TensionMeterComponent.generated.h"

class AAI_Director;
class AAI_BaseController;

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class PROJECT_AIDIRECTOR_API UTensionMeterComponent : public UActorComponent
{
	GENERATED_BODY()

public:
 
	UTensionMeterComponent();

	virtual void InitializeComponent() override;

	void StartTensionMeter();
	void SetupTensionMeterComponent();

	UFUNCTION(BlueprintCallable, Category = "Tension Meter")
	void UpdateTensionValue(int32 TensionValue);

	UFUNCTION(BlueprintCallable, Category = "Tension Meter")
	void UpdateTension();

	UFUNCTION(BlueprintPure, Category = "Tension Meter")
	float GetCurrentTensionValue() const { return CurrentTensionValue; }

	UFUNCTION(BlueprintPure, Category = "Tension Meter")
	int32 GetMinTensionThreshold() const { return MinTensionThreshold; }
	
	UFUNCTION(BlueprintPure, Category = "Tension Meter")
	int32 GetMaxTensionThreshold() const { return MaxTensionThreshold; }

protected:
 
	virtual void BeginPlay() override;

	AAI_Director* AIDirectorRef;

	FTimerHandle UpdateTensionTimerHandle;

	int32 CurrentTensionValue;
	int32 TensionIncreaseValue;
	int32 TensionDecayValue;
	int32 MaxTensionValue;

	int32 MinTensionThreshold;
	int32 MaxTensionThreshold;

	float UpdateTensionFrequency;

private:

 

};
