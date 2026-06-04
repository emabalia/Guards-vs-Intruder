// Fill out your copyright notice in the Description page of Project Settings.

#include "AI_Director.h"

#include "TensionMeterComponent.h"
#include "AI_BaseController.h"
#include "AIDirector_DataAsset.h"
#include "Kismet/GameplayStatics.h"
#include "AI_BaseNPC.h"
#include "GameFramework/Character.h"
#include "NavigationSystem.h"
#include "NavigationPath.h"


// Sets default values
AAI_Director::AAI_Director()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	TensonMeterComponent = CreateDefaultSubobject<UTensionMeterComponent>(TEXT("TensionMeterComponent"));
}

// Called when the game starts or when spawned
void AAI_Director::BeginPlay()
{
	SetupAIDirector();
	PlayerRef = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
	Super::BeginPlay();

	

}


void AAI_Director::SetupAIDirector()
{
	if (AIDirector_DataAsset)
	{
		UpdateAIDirectorFrequency = AIDirector_DataAsset->UpdateAIDirectorFrequency;
		CloseNPCThreshold = AIDirector_DataAsset->CloseNPCThreshold;
	}
}


 



void AAI_Director::StartUpdateDirector()
{
	GetWorld()->GetTimerManager().SetTimer(UpdateDirectorTimerHandle, this, &AAI_Director::UpdateAIDirectorInfo, UpdateAIDirectorFrequency, true);
}




int32 AAI_Director::GetCloseNPCs()
{
	int32 CurrentCloseNPC = 0;
	TArray<AAI_BaseNPC*> FirstFilteredNPCList;

	if (IsValid(PlayerRef))
	{ 
		if (!NPCList.IsEmpty())
		{
			for (AAI_BaseNPC* NPC : NPCList)
			{
 				double DistanceSquaredFromPlayer = (PlayerRef->GetActorLocation() - NPC->GetActorLocation()).SizeSquared();
				if (DistanceSquaredFromPlayer <= (CloseNPCThreshold * CloseNPCThreshold))
				{
					FirstFilteredNPCList.AddUnique(NPC);
				}
			}

			if (!FirstFilteredNPCList.IsEmpty())
			{
				if (GetWorld())
				{
					UNavigationSystemV1* NavSys = UNavigationSystemV1::GetCurrent(GetWorld());

					if (NavSys)
					{
						ANavigationData* NavData = NavSys->GetDefaultNavDataInstance(FNavigationSystem::DontCreate);

						if (NavData)
						{
							TArray<AAI_BaseNPC*> SecondFilteredNPCList;

							for (AAI_BaseNPC* NPC : FirstFilteredNPCList)
							{
								//const UNavigationQueryFilter* QueryFilter = nullptr;

								FPathFindingQuery Query(
									/* Query Owner    */  GetWorld(),
									/* NavData        */  *NavData,
									/* Start Location */  PlayerRef->GetActorLocation(),
									/* End Location   */  NPC->GetActorLocation(),
									/* Query Filter   */  nullptr
								);

								if (NavSys->TestPathSync(Query))
								{
									SecondFilteredNPCList.AddUnique(NPC);
								}
							}

							if (!SecondFilteredNPCList.IsEmpty())
							{
								for (AAI_BaseNPC* NPC : SecondFilteredNPCList)
								{

									UNavigationPath* ResultPath = NavSys->FindPathToLocationSynchronously(GetWorld(), PlayerRef->GetActorLocation(), NPC->GetActorLocation());

									if(!ResultPath || ResultPath->PathPoints.Num() < 2)
									{
										continue;
									}

									double PathLength = ResultPath->GetPathLength();
									if (PathLength <= CloseNPCThreshold)
									{
										CurrentCloseNPC++;
									}
								}
							}
						}
					}
				}
			}
		}

		UE_LOG(LogTemp, Warning, TEXT("CloseNPCNumber: %d"), CurrentCloseNPC);
	}
	
	return CurrentCloseNPC;
}

void AAI_Director::UpdateAIDirectorInfo()
{

	UE_LOG(LogTemp, Warning, TEXT("Tension Value: %f"), TensonMeterComponent->GetCurrentTensionValue());

	if (TensonMeterComponent->GetCurrentTensionValue() > TensonMeterComponent->GetMaxTensionThreshold())
	{
		MoveNPCAwayFromPlayer();
	}

	else  if (TensonMeterComponent->GetCurrentTensionValue() < TensonMeterComponent->GetMinTensionThreshold())
	{
		MoveNPCCloseToPlayer();
	}

	else
	{
		ResetMovingValue();
	}
}

void AAI_Director::MoveNPCAwayFromPlayer_Implementation()
{
	SetIsNPCMovingCloseToPlayer(false);

	if (!GetIsNPCMovingAwayFromPlayer())
	{
		SetIsNPCMovingAwayFromPlayer(true);
	}
}



void AAI_Director::MoveNPCCloseToPlayer_Implementation()
{
	SetIsNPCMovingAwayFromPlayer(false);

	if (!GetIsNPCMovingCloseToPlayer())
	{
		SetIsNPCMovingCloseToPlayer(true);

	}
}


void AAI_Director::ResetMovingValue()
{
	SetIsNPCMovingCloseToPlayer(false);
	SetIsNPCMovingAwayFromPlayer(false);
}