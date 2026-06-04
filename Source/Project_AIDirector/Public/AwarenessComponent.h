// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Enum.h"

#include "AwarenessComponent.generated.h"

class UAlertComponent;
class AAI_BaseController;


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class PROJECT_AIDIRECTOR_API UAwarenessComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
 
	UAwarenessComponent();

	virtual void InitializeComponent() override;

	UFUNCTION(BlueprintCallable, Category = "Awareness")
	void UpdateAwarenessValue(float AwarenessDelta);

	UFUNCTION(BlueprintCallable, Category = "Awareness")
	void UpdateAwarenessValueFromSense(E_AISense InputSense, bool IsFromWhistle = false, E_AISightCone CurrentTypeOfCone = E_AISightCone::NONE);

	bool GetCanUpdateAwareness() const { return bCanUpdateAwareness; }
	void SetCanUpdateAwareness(bool NewStatus) { bCanUpdateAwareness = NewStatus; }

	bool GetIsDecreasing() const { return bIsDecreasing; }
	bool SetIsDecreasing(bool NewStatus) { return bIsDecreasing = NewStatus; }

	void OnPauseFinished();
	void OnDecreaseAwarenessValue();

	
	void SetupAwareness();
	void StopAwarenessUpdate();

	UFUNCTION(BlueprintCallable, Category = "Awareness")
	void ResetAwareness();


	UFUNCTION(BlueprintPure, Category = "Awareness")
	float GetCurrentAwarenessValue() const { return CurrentAwarenessValue; }

	UFUNCTION(BlueprintPure, Category = "Awareness")
	float GetMaxAwarenessValue() const { return MaxAwarenessValue; }

	float GetCorrectSightAwareness(E_AISightCone SightConeType);


protected:
 
	virtual void BeginPlay() override;

	AAI_BaseController* AICRef;
	

	FTimerHandle PauseTimeHandle;
	FTimerHandle DecreaseTimeHandle;


private:

	float CurrentAwarenessValue;
	float MaxAwarenessValue;
	float AwarenessDecreaseValue;
	float AwarenessIncreaseOnSight;
	float AwarenessIncreaseOnHearing;
	float AwarenessDecreaseTime;
	float AwarenessPauseTime;


	float AwarenessIncreaseOnSight_Narrow;
	float AwarenessIncreaseOnSight_Wide;
	float AwarenessIncreaseOnSight_Peripheral;
	float AwarenessIncreaseOnSight_Backward;
	 
	bool bIsDecreasing;
	bool bCanUpdateAwareness;

};


