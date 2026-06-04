// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Enum.h"
#include "GameFramework/Character.h"
#include "AI_BaseNPC.generated.h"

class UAIInfo_DataAsset;
class AAI_BaseController;
class ATargetPoint;


UCLASS()
class PROJECT_AIDIRECTOR_API AAI_BaseNPC : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AAI_BaseNPC();

	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintPure, Category = "AIC")
	AAI_BaseController* GetAICRef() const { return AICRef; }

	UFUNCTION(BlueprintPure, Category = "AI Type")
	E_AIType GetAIType() const { return AIType; }

	UFUNCTION(BlueprintCallable, Category = "Speed")
	void ChangeSpeedType(E_AISpeedType NewSpeed);

	UFUNCTION(BlueprintPure, Category = "Data Asset")
	UAIInfo_DataAsset* GetAAInfo_DataAsset() const { return AAInfo_DataAsset; }


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	AAI_BaseController* AICRef;

	UPROPERTY(EditDefaultsOnly, Category = "AI Type")
	E_AIType AIType;

	
	E_AISpeedType CurrentSpeedType;

	UPROPERTY(EditDefaultsOnly, Category = "Data Asset")
	UAIInfo_DataAsset* AAInfo_DataAsset;


	// Waypoint Declarations
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Waypoint")
	ATargetPoint* StartPoint;

	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, meta=(EditConditionsHides, EditCondition = "AIType == E_AIType::ELITE") ,Category = "Waypoint")
	ATargetPoint* PreventPassageWaypoint;

	UPROPERTY(BlueprintReadWrite, Category = "Waypoint")
	ATargetPoint* CurrentWaypoint;

	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, meta = (EditConditionsHides, EditCondition = "AIType == E_AIType::ELITE"), Category = "Waypoint")
	TArray <ATargetPoint*> AuxiliaryWaypoint;

};
