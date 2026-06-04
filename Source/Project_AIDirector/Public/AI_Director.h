// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"


#include "AI_Director.generated.h"

class UAIDirector_DataAsset;
class AAI_BaseNPC;
class AAI_BaseController;
class UTensionMeterComponent;


UCLASS()
class PROJECT_AIDIRECTOR_API AAI_Director : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AAI_Director();


	UFUNCTION(BlueprintPure, Category = "Data Assets")
	UAIDirector_DataAsset* GetAIDiretorDataAsset() const { return AIDirector_DataAsset; }

	UFUNCTION(BlueprintPure, Category = "AI Director")
	TArray<AAI_BaseNPC*> GetNPCList() const { return NPCList; }

	UFUNCTION(BlueprintCallable, Category = "AI Director")
	void AddNPCToAIDirectorList(AAI_BaseNPC* NewNPC) { NPCList.AddUnique(NewNPC); }

	UFUNCTION(BlueprintPure, Category = "Tension Meter")
	UTensionMeterComponent* GetTensionComponent() const { return TensonMeterComponent; }


	UFUNCTION(BlueprintCallable, Category = "Tension Meter")
	bool GetIsNPCMovingAwayFromPlayer() const { return IsNPCMovingAwayFromPlayer; }

	UFUNCTION(BlueprintCallable, Category = "Tension Meter")
	void SetIsNPCMovingAwayFromPlayer(bool IsMoving) { IsNPCMovingAwayFromPlayer = IsMoving; }

	UFUNCTION(BlueprintCallable, Category = "Tension Meter")
	bool GetIsNPCMovingCloseToPlayer() const { return IsNPCMovingCloseToPlayer; }

	UFUNCTION(BlueprintCallable, Category = "Tension Meter")
	void SetIsNPCMovingCloseToPlayer(bool IsMoving) { IsNPCMovingCloseToPlayer = IsMoving; }

	UFUNCTION(BlueprintCallable, Category = "Tension Meter")
	void ResetMovingValue();

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Tension Meter")
	void MoveNPCAwayFromPlayer();

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Tension Meter")
	void MoveNPCCloseToPlayer();

	void SetupAIDirector();

	void StartUpdateDirector();

	int32 GetCloseNPCs();

	void UpdateAIDirectorInfo();


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	TArray<AAI_BaseNPC*> NPCList;

	UPROPERTY(EditDefaultsOnly, Category = "Data Asset")
	UAIDirector_DataAsset* AIDirector_DataAsset;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Tension Meter")
	float ResetTimeValue = 5.f;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "Tension Meter")
	TObjectPtr<UTensionMeterComponent> TensonMeterComponent = nullptr;

	FTimerHandle UpdateDirectorTimerHandle;

	float UpdateAIDirectorFrequency;
	float CloseNPCThreshold;
	bool IsNPCMovingAwayFromPlayer = false;
	bool IsNPCMovingCloseToPlayer = false;


	ACharacter* PlayerRef;
private:

	


};
