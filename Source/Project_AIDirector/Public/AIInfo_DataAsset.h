// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "AIInfo_DataAsset.generated.h"

/**
 * 
 */
UCLASS()
class PROJECT_AIDIRECTOR_API UAIInfo_DataAsset : public UDataAsset
{
	GENERATED_BODY()

public:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement")
	float WalkSpeed = 200.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement")
	float RunSpeed = 450.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement")
	float RotationSpeed = 3.f;




	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Awareness | Setup")
	float MaxAwarenessValue = 100.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Awareness | Setup")
	float AwarenessDecreaseValue = 1.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Awareness | Sight")
	float AwarenessIncreaseOnSight = 10.f;


	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Awareness | Sight")
	float AwarenessIncreaseOnSight_Narrow = 20.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Awareness | Sight")
	float AwarenessIncreaseOnSight_Wide = 10.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Awareness | Sight")
	float AwarenessIncreaseOnSight_Peripheral = 5.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Awareness | Sight")
	float AwarenessIncreaseOnSight_Backward = 2.f;


	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Awareness | Hearing")
	float AwarenessIncreaseOnHearing = 5.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Awareness | Setup")
	float AwarenessDecreaseTime = 1.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Awareness | Setup")
	float AwarenessPauseTime = 2.f;




	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Alert | Setup")
	float MaxAlertValue = 100.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Alert | Setup")
	float AlertDecreaseValue = 1.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Alert | Sight")
	float AlertIncreaseOnSight = 1.f;


	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Alert | Sight")
	float AlertIncreaseOnSight_Narrow = 2.5f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Alert | Sight")
	float AlertIncreaseOnSight_Wide = 1.25f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Alert | Sight")
	float AlertIncreaseOnSight_Peripheral = 0.5f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Alert | Sight")
	float AlertIncreaseOnSight_Backward = 0.25f;


	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Alert | Setup")
	float AlertDecreaseTime = 0.5f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Alert | Setup")
	float AlertPauseTime = 1.f;



	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Perception | Sight")
	float SightRadius = 700.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Perception | Sight")
	float LoseSightRadius = 800.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Perception | Sight")
	float LoseSightTimer = 1.f;



	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Perception | Sight")
	float PeripheralVisionAngleDegree = 100.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Perception | Sight")
	float SightPeripheralHalfAngleDegree_Narrow = 20.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Perception | Sight")
	float SightRadius_Wide = 600.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Perception | Sight")
	float SightPeripheralHalfAngleDegree_Wide = 55.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Perception | Sight")
	float SightRadius_Peripheral= 250.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Perception | Sight")
	float SightPeripheralHalfAngleDegree_Peripheral = 90.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Perception | Sight")
	float SightRadius_Backward = 150.f;



	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Perception | Hearing")
	float RunHearingRange = 750.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Perception | Hearing")
	float WalkHearingRange = 250.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BT | Disturbance")
	float DisturbanceCooldownTimer = 2.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BT | Investigate")
	float InvestigateTimer = 15.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BT | Investigate_Elite")
	float InvestigateElite_Distance = 1500.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BT | Hunting")
	float HuntingTimer = 30.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BT | Alert")
	float AlertElite_Distance = 2000.f;


};
