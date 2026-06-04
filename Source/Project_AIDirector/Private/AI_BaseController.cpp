// Fill out your copyright notice in the Description page of Project Settings.

#include "AI_BaseController.h"

#include "Navigation/CrowdFollowingComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "AI_BaseNPC.h"
#include "Enum.h"
#include "AIInfo_DataAsset.h"
#include "Perception/AIPerceptionComponent.h"
#include "BrainComponent.h"
#include "AlertComponent.h"
#include "AwarenessComponent.h"
#include "GameplayTagsManager.h"
#include "Perception/AISense_Sight.h"
#include "Perception/AISenseConfig_Sight.h"
#include "Perception/AISense_Hearing.h"
#include "Perception/AISenseConfig_Hearing.h"
#include "Perception/AISense_Touch.h"
#include "Perception/AISenseConfig_Touch.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "AI_Director.h"


AAI_BaseController::AAI_BaseController(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer.SetDefaultSubobjectClass<UCrowdFollowingComponent>(TEXT("PathFollowingComponent")))
{
	Cast<UCrowdFollowingComponent>(GetPathFollowingComponent())->SetCrowdAvoidanceQuality(ECrowdAvoidanceQuality::High);

	AIPerceptionComponent = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("AIPerceptionComponent"));
	AlertComponent = CreateDefaultSubobject<UAlertComponent>(TEXT("AlertComponent"));
	AwarenessComponent = CreateDefaultSubobject<UAwarenessComponent>(TEXT("AwarenessComponent"));

	SetGenericTeamId(FGenericTeamId(1));
}


void AAI_BaseController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	NPCRef = Cast<AAI_BaseNPC>(InPawn);
	


	SightSetupInfo();
	HearingSetupInfo();
	GetAwarenessComponent()->SetupAwareness();
	GetAlertComponent()->SetupAlert();
	UpdateCurrentStatusTag(E_AITag::UNAWARE);


	SetupAIDirector();

	AIPerceptionComponent->OnTargetPerceptionUpdated.AddDynamic(this, &AAI_BaseController::ActorPerceivedUpdate);
}





void AAI_BaseController::ActorPerceivedUpdate(AActor* UpdatedActor, FAIStimulus Stimulus)
{
	if (!BrainComponent || !BrainComponent->IsRunning() || !IsValid(UpdatedActor))
	{
		return;
	}

	E_AISense CurrentSenseUsed = E_AISense::NONE;

	if (Stimulus.Type == UAISense::GetSenseID<UAISense_Sight>())
	{
		CurrentSenseUsed = E_AISense::SIGHT;

		E_AISightCone CurrentTypeOfCone = E_AISightCone::NONE;

		if (Stimulus.WasSuccessfullySensed())
		{
			CurrentTypeOfCone = GetCurrentTypeOfCone(UpdatedActor);
			UE_LOG(LogTemp, Warning, TEXT("Cone Used: %s"), *UEnum::GetValueAsString(CurrentTypeOfCone).RightChop(UEnum::GetValueAsString(CurrentTypeOfCone).Find(TEXT("::")) + 2));

			if(CurrentTypeOfCone != E_AISightCone::NOTSEEN)
			{ 
				Blackboard->SetValueAsObject(KeyNameTargetActor, UpdatedActor);
 
				UpdateDisturbanceLocation(UpdatedActor);
 

				if (GetAwarenessComponent()->GetCanUpdateAwareness())
				{
					GetAwarenessComponent()->UpdateAwarenessValueFromSense(CurrentSenseUsed, false, CurrentTypeOfCone);
	 
				}

				else if (GetAlertComponent()->GetCanUpdateAlert())
				{
					GetAlertComponent()->UpdateAlertValueFromSense(CurrentSenseUsed, CurrentTypeOfCone);
				}

				if (CheckCurrentStatusTag(E_AITag::HUNTING))
				{
					UpdateCurrentStatusTag(E_AITag::ALERTED);
				}
			}
		}

		if (HasLoseSight)
		{
			ClearLoseSightTimer();
		}

		if(CurrentTypeOfCone == E_AISightCone::NONE || CurrentTypeOfCone == E_AISightCone::NOTSEEN)
		{	
			if (!HasLoseSight)
			{
				HasLoseSight = true;
				GetWorld()->GetTimerManager().SetTimer(LoseSightTimeHandle, this, &AAI_BaseController::OnLoseSightTimeFinished, GetNPCRef()->GetAAInfo_DataAsset()->LoseSightTimer, false);
			}
		}

	}

	else if (Stimulus.Type == UAISense::GetSenseID<UAISense_Hearing>())
	{
		CurrentSenseUsed = E_AISense::HEARING;

		if (Stimulus.WasSuccessfullySensed())
		{
			

			if (Stimulus.Tag == "Walk" && ((GetNPCRef()->GetActorLocation() - Stimulus.StimulusLocation).Size() <= GetNPCRef()->GetAAInfo_DataAsset()->WalkHearingRange)
				|| Stimulus.Tag == "Run"
				|| Stimulus.Tag == "Whistle")
			{

				if (GetAwarenessComponent()->GetCanUpdateAwareness())
				{
					GetAwarenessComponent()->UpdateAwarenessValueFromSense(CurrentSenseUsed, (Stimulus.Tag == "Whistle" ? true : false));
				}

				UpdateDisturbanceLocation(UpdatedActor);
 

			}
		}
	}

	else if (Stimulus.Type == UAISense::GetSenseID<UAISense_Touch>())
	{
		CurrentSenseUsed = E_AISense::TOUCH;


 

		if (Stimulus.WasSuccessfullySensed())
		{
			Blackboard->SetValueAsBool(KeyNameHasTouchedTarget, true);
			UpdateDisturbanceLocation(UpdatedActor);

			if (GetAwarenessComponent()->GetCanUpdateAwareness())
			{
				GetAwarenessComponent()->UpdateAwarenessValueFromSense(CurrentSenseUsed);
			}

			if (GetAlertComponent()->GetCanUpdateAlert())
			{
				GetAlertComponent()->UpdateAlertValueFromSense(CurrentSenseUsed);
			}
		}

		else
		{
			Blackboard->SetValueAsBool(KeyNameHasTouchedTarget, false);
		}

	}
}



void AAI_BaseController::OnLoseSightTimeFinished()
{
	if (HasLoseSight)
	{
		if (CheckCurrentStatusTag(E_AITag::ALERTED))
		{
			UpdateCurrentStatusTag(E_AITag::HUNTING);
		}

		UpdateDisturbanceLocation(Cast<AActor>(Blackboard->GetValueAsObject(KeyNameTargetActor))); 

 		Blackboard->ClearValue(KeyNameTargetActor);
	}
}

void AAI_BaseController::ClearLoseSightTimer()
{
	if (HasLoseSight)
	{
		HasLoseSight = false;
		GetWorld()->GetTimerManager().ClearTimer(LoseSightTimeHandle);
	}

}

void AAI_BaseController::SetupAIDirector()
{
	AIDirectorRef = Cast<AAI_Director>(UGameplayStatics::GetActorOfClass(GetWorld(), AAI_Director::StaticClass()));

	if (IsValid(AIDirectorRef))
	{
		AIDirectorRef->AddNPCToAIDirectorList(NPCRef);
	}
	
}


void AAI_BaseController::UpdateCurrentStatusTag(E_AITag NewTag)
{
	switch (NewTag)
	{
		case E_AITag::UNAWARE:
		{
			CurrentStatusTag = UGameplayTagsManager::Get().RequestGameplayTag(TEXT("AIStatus.Unaware"));

			break;
		}

		case E_AITag::SUSPICIOUS:
		{
			CurrentStatusTag = UGameplayTagsManager::Get().RequestGameplayTag(TEXT("AIStatus.Suspicious"));

			break;
		}

		case E_AITag::ALERTED:
		{
			CurrentStatusTag = UGameplayTagsManager::Get().RequestGameplayTag(TEXT("AIStatus.Alerted"));

			break;
		}

		case E_AITag::HUNTING:
		{
			CurrentStatusTag = UGameplayTagsManager::Get().RequestGameplayTag(TEXT("AIStatus.Hunting"));

			break;
		}

	}
}


E_AISightCone AAI_BaseController::GetCurrentTypeOfCone(AActor* UpdatedActor)
{
	if (IsValid(UpdatedActor))
	{
		float CurrentDistance = (GetNPCRef()->GetActorLocation() - UpdatedActor->GetActorLocation()).Length();

		float DotProduct = FVector::DotProduct(GetNPCRef()->GetActorForwardVector(), (UpdatedActor->GetActorLocation() - GetNPCRef()->GetActorLocation()).GetSafeNormal());
		
		float AngleTowardTarget = UKismetMathLibrary::DegAcos(DotProduct);

		UE_LOG(LogTemp, Warning, TEXT("Dot Product: %f"), DotProduct);

		if (DotProduct >= 0)
		{
			if (AngleTowardTarget <= GetNPCRef()->GetAAInfo_DataAsset()->SightPeripheralHalfAngleDegree_Narrow)
			{
				return E_AISightCone::NARROW;
			} 

			else if (CurrentDistance <= GetNPCRef()->GetAAInfo_DataAsset()->SightRadius_Wide && AngleTowardTarget <= GetNPCRef()->GetAAInfo_DataAsset()->SightPeripheralHalfAngleDegree_Wide)
			{
				return E_AISightCone::WIDE;
			}

			else if (CurrentDistance <= GetNPCRef()->GetAAInfo_DataAsset()->SightRadius_Peripheral && AngleTowardTarget <= GetNPCRef()->GetAAInfo_DataAsset()->SightPeripheralHalfAngleDegree_Peripheral)
			{
				return E_AISightCone::PERIPHERAL;
			}
		}
		else
		{
			if (CurrentDistance <= GetNPCRef()->GetAAInfo_DataAsset()->SightRadius_Backward) 
			{
				return E_AISightCone::BACKWARD;
			}
		}

	}

	return E_AISightCone::NOTSEEN;
}


bool AAI_BaseController::CheckCurrentStatusTag(E_AITag TagToCheck)
{
	switch (TagToCheck)
	{
		case E_AITag::UNAWARE:
			{
				return GetCurrentStatusTag().MatchesTagExact(UGameplayTagsManager::Get().RequestGameplayTag(TEXT("AIStatus.Unaware")));
			}

		case E_AITag::SUSPICIOUS:
			{
				return GetCurrentStatusTag().MatchesTagExact(UGameplayTagsManager::Get().RequestGameplayTag(TEXT("AIStatus.Suspicious")));
			}
		
		case E_AITag::ALERTED:
			{
				return GetCurrentStatusTag().MatchesTagExact(UGameplayTagsManager::Get().RequestGameplayTag(TEXT("AIStatus.Alerted")));
			}

		case E_AITag::HUNTING:
		{
			return GetCurrentStatusTag().MatchesTagExact(UGameplayTagsManager::Get().RequestGameplayTag(TEXT("AIStatus.Hunting")));
		}
		
	}

	return false;

}



void AAI_BaseController::SightSetupInfo()
{
	if (this == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("Controller == nullptr"));
		return;
	}

	FAISenseID Id = UAISense::GetSenseID(UAISense_Sight::StaticClass());

	if (!Id.IsValid())
	{
		UE_LOG(LogTemp, Error, TEXT("Wrong Sense ID"));
		return;
	}

	auto Perception = GetAIPerceptionComponent();
	if (Perception == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("Perception == nullptr"));
		return;
	}

	auto Config = Perception->GetSenseConfig(Id);
	if (Config == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("Config == nullptr"));
		return;
	}

	auto ConfigSight = Cast<UAISenseConfig_Sight>(Config);

	ConfigSight->SightRadius = GetNPCRef()->GetAAInfo_DataAsset()->SightRadius;
	ConfigSight->LoseSightRadius = GetNPCRef()->GetAAInfo_DataAsset()->LoseSightRadius;
	ConfigSight->PeripheralVisionAngleDegrees = GetNPCRef()->GetAAInfo_DataAsset()->PeripheralVisionAngleDegree;

	Perception->RequestStimuliListenerUpdate();


}

void AAI_BaseController::HearingSetupInfo()
{
	if (this == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("Controller == nullptr"));
		return;
	}

	FAISenseID Id = UAISense::GetSenseID(UAISense_Hearing::StaticClass());
	if (!Id.IsValid())
	{
		UE_LOG(LogTemp, Error, TEXT("Wrong Sense ID"));
		return;
	}

	auto Perception = GetAIPerceptionComponent();
	if (Perception == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("Perception == nullptr"));
		return;
	}

	auto Config = Perception->GetSenseConfig(Id);
	if (Config == nullptr)
	{
		UE_LOG(LogTemp, Error, TEXT("Config == nullptr"));
		return;
	}

	auto ConfigSight = Cast<UAISenseConfig_Hearing>(Config);

	ConfigSight->HearingRange = GetNPCRef()->GetAAInfo_DataAsset()->RunHearingRange;

	Perception->RequestStimuliListenerUpdate();
}




/******* TEAM ID ******/

ETeamAttitude::Type AAI_BaseController::GetTeamAttitudeTowards(const AActor& Other) const
{
	if (const APawn* OtherPawn = Cast<APawn>(&Other))
	{
		if (const IGenericTeamAgentInterface* TeamAgent = Cast<IGenericTeamAgentInterface>(OtherPawn->GetController()))
		{
			FGenericTeamId OtherTeamID = TeamAgent->GetGenericTeamId();
			if (OtherTeamID == 255)
			{
				return ETeamAttitude::Neutral;
			}
			else if (OtherTeamID == GetGenericTeamId())
			{
				return ETeamAttitude::Friendly;
			}
			else
			{
				return ETeamAttitude::Hostile;
			}
		}
		else
		{
			return ETeamAttitude::Hostile;
		}
	}

	return ETeamAttitude::Hostile;
}

void AAI_BaseController::UpdateDisturbanceLocation(AActor* DisturbanceActor)
{
	if (!IsValid(DisturbanceActor)) return;

	{
		if (!IsDisturbanceCooldownActive)
		{
			Blackboard->SetValueAsVector(KeyNameDisturbanceLocation, DisturbanceActor->GetActorLocation());

			IsDisturbanceCooldownActive = true;

			GetWorld()->GetTimerManager().SetTimer(DisturbanceCooldownTimeHandle, this, &AAI_BaseController::ClearDisturbanceCooldown, GetNPCRef()->GetAAInfo_DataAsset()->DisturbanceCooldownTimer, false);
		}

	}

}

void AAI_BaseController::ClearDisturbanceCooldown()
{
	GetWorld()->GetTimerManager().ClearTimer(DisturbanceCooldownTimeHandle);
	IsDisturbanceCooldownActive = false;
}

void AAI_BaseController::ClearTargetKey()
{
	Blackboard->ClearValue(KeyNameTargetActor);
}

void AAI_BaseController::ClearDisturbanceKey()
{
	Blackboard->ClearValue(KeyNameDisturbanceLocation);

}


void AAI_BaseController::LinkEliteWithRegular(AAI_BaseNPC* EliteRef, AAI_BaseNPC* RegularRef)
{
	if (!IsValid(EliteRef) || !IsValid(RegularRef))
	{
		return;
	}
		RegularRef->GetAICRef()->LinkEliteToRegular(EliteRef);
		EliteRef->GetAICRef()->AddRegularToEliteLinkedList(RegularRef);


}




 
void AAI_BaseController::UpdateBehaviorOnLinkedNPC(AAI_BaseNPC* RegularRef)
{
	if (IsValid(RegularRef))
	{
		RegularRef->GetAICRef()->GetAwarenessComponent()->UpdateAwarenessValue(GetAwarenessComponent()->GetCurrentAwarenessValue());
		RegularRef->GetAICRef()->GetAlertComponent()->UpdateAlertValue(GetAlertComponent()->GetCurrentAlertValue(),true);
		RegularRef->GetAICRef()->GetBlackboardComponent()->SetValueAsVector(KeyNameDisturbanceLocation, GetBlackboardComponent()->GetValueAsVector(KeyNameDisturbanceLocation));
	}
}

void AAI_BaseController::UpdateBehaviorOnAllLinkedNPC()
{
	for (AAI_BaseNPC* LiknedNPC : LinkedRegularNPCs)
	{
		LiknedNPC->GetAICRef()->GetAwarenessComponent()->UpdateAwarenessValue(GetAwarenessComponent()->GetCurrentAwarenessValue());
		LiknedNPC->GetAICRef()->GetAlertComponent()->UpdateAlertValue(GetAlertComponent()->GetCurrentAlertValue(), true);
		LiknedNPC->GetAICRef()->GetBlackboardComponent()->SetValueAsVector(KeyNameDisturbanceLocation, GetBlackboardComponent()->GetValueAsVector(KeyNameDisturbanceLocation));
	}
}


void AAI_BaseController::UnlinkEliteFromRegular(AAI_BaseNPC* RegularRef)
{
	if (!IsValid(RegularRef)) return;

	LinkedRegularNPCs.Remove(RegularRef);

	if (LinkedRegularNPCs.IsEmpty())
	{
		GetAlertComponent()->ResetAlert();
		RegularRef->GetAICRef()->LinkedEliteNPC->GetAICRef()->GetAlertComponent()->ResetAlert();
		ResetStartingWaypoint();
	}

	RegularRef->GetAICRef()->LinkedEliteNPC = NULL;


}



