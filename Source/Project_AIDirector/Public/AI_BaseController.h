// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "Enum.h"
#include "Perception/AIPerceptionComponent.h"
#include "GameplayTagContainer.h"
#include "AI_BaseController.generated.h"


//class UAIPerceptionComponent;
class UAlertComponent;
class UAwarenessComponent;
class AAI_Director;

UCLASS(BlueprintType)
class PROJECT_AIDIRECTOR_API AAI_BaseController : public AAIController
{
	GENERATED_BODY()
	
public:

	AAI_BaseController(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	UFUNCTION(BlueprintPure, Category = "NPC")
	AAI_BaseNPC* GetNPCRef() { return NPCRef; }

	UFUNCTION(BlueprintPure, Category = "AlertComponent")
	UAlertComponent* GetAlertComponent() const { return AlertComponent; }

	UFUNCTION(BlueprintPure, Category = "AwarenessComponent")
	UAwarenessComponent* GetAwarenessComponent() const { return AwarenessComponent; }

	UFUNCTION(BlueprintPure, Category = "AI Status")
	FGameplayTag GetCurrentStatusTag() const { return CurrentStatusTag; }

	UFUNCTION()
	void ActorPerceivedUpdate(AActor* UpdatedActor, FAIStimulus Stimulus);

	UFUNCTION(BlueprintCallable, Category = "AI Status")
	void UpdateCurrentStatusTag(E_AITag NewTag);

	UFUNCTION(BlueprintPure, Category = "AI Status")
	bool CheckCurrentStatusTag(E_AITag TagToCheck);

	void SightSetupInfo();
	void HearingSetupInfo();


	UFUNCTION(BlueprintCallable, Category = "Perception | Sight")
	E_AISightCone GetCurrentTypeOfCone(AActor* UpdatedActor);


	/******* TEAM ID ******/
	ETeamAttitude::Type GetTeamAttitudeTowards(const AActor& Other) const override;

	/******* BB_KEYS ******/

	FName KeyNameHasTouchedTarget = "HasTouchedTarget";
	FName KeyNameTargetActor = "TargetActor";
	FName KeyNameDisturbanceLocation = "DisturbanceLocation";

	void UpdateDisturbanceLocation(AActor* DisturbanceActor);
	void ClearDisturbanceCooldown();

	UFUNCTION(BlueprintCallable, Category = "BT")
	void ClearTargetKey();
	UFUNCTION(BlueprintCallable, Category = "BT")
	void ClearDisturbanceKey();

	void SetupAIDirector(); 

	UFUNCTION(BlueprintPure, Category = "AIDirector")
	AAI_Director* GetAIDirector() const { return AIDirectorRef; }


	//Link Regular with Elite 
	UFUNCTION(BlueprintCallable, Category = "Link NPC")
	void LinkEliteWithRegular(AAI_BaseNPC* EliteRef, AAI_BaseNPC* RegularRef);

	void LinkEliteToRegular(AAI_BaseNPC* EliteRef) { LinkedEliteNPC = EliteRef; }

	UFUNCTION(BlueprintCallable, Category = "Link NPC")
	void UpdateBehaviorOnLinkedNPC (AAI_BaseNPC* RegularRef);

	UFUNCTION(BlueprintCallable, Category = "Link NPC")
	void UpdateBehaviorOnAllLinkedNPC();

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Link NPC")
	AAI_BaseNPC* GetLinkedEliteNPC() { return LinkedEliteNPC; }
	
	void AddRegularToEliteLinkedList(AAI_BaseNPC* RegularRef) { LinkedRegularNPCs.AddUnique(RegularRef); }

	UFUNCTION(BlueprintCallable, Category = "Link NPC")
	TArray<AAI_BaseNPC*> GetLinkedRegularNPCs() { return LinkedRegularNPCs; }

	
	//Unlink Regular from Elite
	UFUNCTION(BlueprintCallable, Category = "Link NPC")
	void UnlinkEliteFromRegular(AAI_BaseNPC* RegularRef);
	
	void RemoveRegularFromEliteList(AAI_BaseNPC* RegularRef) { LinkedRegularNPCs.Remove(RegularRef); }

	UFUNCTION(BlueprintCallable, BlueprintImplementableEvent, Category = "Waypoint")
	void ResetStartingWaypoint();

protected:

	virtual void OnPossess(APawn* InPawn) override;

	AAI_BaseNPC* NPCRef;
	AAI_BaseNPC* LinkedEliteNPC;
	AAI_Director* AIDirectorRef;
	TArray<AAI_BaseNPC*> LinkedRegularNPCs;



	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	UAIPerceptionComponent* AIPerceptionComponent;

	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	UAlertComponent* AlertComponent;

	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	UAwarenessComponent* AwarenessComponent;

	FGameplayTag CurrentStatusTag;

	FTimerHandle LoseSightTimeHandle;


	FTimerHandle DisturbanceCooldownTimeHandle;
	bool IsDisturbanceCooldownActive = false;

	UFUNCTION()
	void OnLoseSightTimeFinished();

	bool HasLoseSight = false;

	void ClearLoseSightTimer();


};
