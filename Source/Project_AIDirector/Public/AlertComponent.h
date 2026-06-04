// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Enum.h"
#include "AI_BaseController.h"
#include "AlertComponent.generated.h"


class AAI_BaseController;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class PROJECT_AIDIRECTOR_API UAlertComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
 
	UAlertComponent();

	virtual void InitializeComponent() override;

	UFUNCTION(BlueprintCallable, Category = "Alert")
	void UpdateAlertValue(float AlertDelta, bool bIsFromTouching = false);

	UFUNCTION(BlueprintCallable, Category = "Alert")
	void UpdateAlertValueFromSense(E_AISense InputSense, E_AISightCone CurrentTypeOfCone = E_AISightCone::NONE);

	bool SetCanUpdateAlert(bool NewStatus) { return bCanUpdateAlert = NewStatus; }
	bool GetCanUpdateAlert() const { return bCanUpdateAlert; }

	bool SetIsDecreasing(bool NewStatus) { return bIsDecreasing = NewStatus; }
	bool GetIsDecreasing() const { return bIsDecreasing; }

	void OnPauseFinished();
	void OnDecreaseAlertValue();

	void SetupAlert();
	void StopAlertUpdate();

	UFUNCTION(BlueprintCallable, Category = "Alert")
	void ResetAlert(bool ResetAwareness = true);



	UFUNCTION(BlueprintPure, Category = "Alert")
	float GetCurrentAlertValue() const { return CurrentAlertValue; }

	UFUNCTION(BlueprintPure, Category = "Alert")
	float GetMaxAlertValue() const { return MaxAlertValue; }

	float GetCorrectSightAlert(E_AISightCone SightConeType);


protected:
 
	virtual void BeginPlay() override;

	AAI_BaseController* AICRef;

	FTimerHandle PauseTimeHandle;
	FTimerHandle DecreaseTimeHandle;

private:

	float CurrentAlertValue;
	float MaxAlertValue;
	float AlertDecreaseValue;
	float AlertPauseTime;
	float AlertDecreaseTime;
	float AlertIncreaseOnSight;

	float AlertIncreaseOnSight_Narrow;
	float AlertIncreaseOnSight_Wide;
	float AlertIncreaseOnSight_Peripheral;
	float AlertIncreaseOnSight_Backward;

	
	bool bCanUpdateAlert;
	bool bIsDecreasing;
};
