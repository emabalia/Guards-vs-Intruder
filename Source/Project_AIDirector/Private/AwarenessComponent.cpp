// Fill out your copyright notice in the Description page of Project Settings.

#include "AwarenessComponent.h"

#include "AlertComponent.h"
#include "AI_BaseController.h"
#include "AI_BaseNPC.h"
#include "AIInfo_DataAsset.h"


// Sets default values for this component's properties
UAwarenessComponent::UAwarenessComponent()
	: Super()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;
	bAutoActivate = true;
	bWantsInitializeComponent = true;
}

void UAwarenessComponent::InitializeComponent()
{
	Super::InitializeComponent();

	AICRef = Cast<AAI_BaseController>(GetOwner());
	
	
}


float UAwarenessComponent::GetCorrectSightAwareness(E_AISightCone SightConeType)
{

	switch (SightConeType)
	{

		case E_AISightCone::NARROW:
		{
			return AwarenessIncreaseOnSight_Narrow;
		}


		case E_AISightCone::WIDE:
		{
			return AwarenessIncreaseOnSight_Wide;
		}

		case E_AISightCone::PERIPHERAL:
		{
			return AwarenessIncreaseOnSight_Peripheral;
		}

		case E_AISightCone::BACKWARD:
		{
			return AwarenessIncreaseOnSight_Backward;
		}
		default:
		{
			return 0.f;
		}
	}
	
}

// Called when the game starts
void UAwarenessComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UAwarenessComponent::SetupAwareness()
{
	if (IsValid(AICRef) && IsValid(AICRef->GetNPCRef()))
	{
		MaxAwarenessValue = AICRef->GetNPCRef()->GetAAInfo_DataAsset()->MaxAwarenessValue;
		AwarenessDecreaseValue = AICRef->GetNPCRef()->GetAAInfo_DataAsset()->AwarenessDecreaseValue;
		AwarenessIncreaseOnSight = AICRef->GetNPCRef()->GetAAInfo_DataAsset()->AwarenessIncreaseOnSight;
		AwarenessIncreaseOnHearing = AICRef->GetNPCRef()->GetAAInfo_DataAsset()->AwarenessIncreaseOnHearing;
		AwarenessDecreaseTime = AICRef->GetNPCRef()->GetAAInfo_DataAsset()->AwarenessDecreaseTime;
		AwarenessPauseTime = AICRef->GetNPCRef()->GetAAInfo_DataAsset()->AwarenessPauseTime;
		AwarenessIncreaseOnSight_Narrow = AICRef->GetNPCRef()->GetAAInfo_DataAsset()->AwarenessIncreaseOnSight_Narrow;
		AwarenessIncreaseOnSight_Peripheral = AICRef->GetNPCRef()->GetAAInfo_DataAsset()->AwarenessIncreaseOnSight_Peripheral;
		AwarenessIncreaseOnSight_Wide = AICRef->GetNPCRef()->GetAAInfo_DataAsset()->AwarenessIncreaseOnSight_Wide;
		AwarenessIncreaseOnSight_Backward = AICRef->GetNPCRef()->GetAAInfo_DataAsset()->AwarenessIncreaseOnSight_Backward;


		//Start Awareness
		CurrentAwarenessValue = 0.f;
		SetCanUpdateAwareness(true);

	}
}


void UAwarenessComponent::StopAwarenessUpdate()
{
	SetCanUpdateAwareness(false);
	GetWorld()->GetTimerManager().ClearTimer(PauseTimeHandle);
	GetWorld()->GetTimerManager().ClearTimer(DecreaseTimeHandle);
}


void UAwarenessComponent::ResetAwareness()
{
	CurrentAwarenessValue = 0;
	SetCanUpdateAwareness(true);
	AICRef->UpdateCurrentStatusTag(E_AITag::UNAWARE);

}


void UAwarenessComponent::OnPauseFinished()
{
	GetWorld()->GetTimerManager().ClearTimer(PauseTimeHandle);

	if (!GetIsDecreasing())
	{
		SetIsDecreasing(true);
		OnDecreaseAwarenessValue();
		GetWorld()->GetTimerManager().SetTimer(DecreaseTimeHandle, this, &UAwarenessComponent::OnDecreaseAwarenessValue, AwarenessDecreaseTime, true);
	}
}

void UAwarenessComponent::OnDecreaseAwarenessValue()
{
	if (GetIsDecreasing())
	{
		UpdateAwarenessValue(-AwarenessDecreaseValue);

		if (CurrentAwarenessValue <= 0)
		{
			SetIsDecreasing(false);
			GetWorld()->GetTimerManager().ClearTimer(DecreaseTimeHandle);
		}
	}
}


void UAwarenessComponent::UpdateAwarenessValue(float AwarenessDelta)
{
	if (IsValid(AICRef) && GetCanUpdateAwareness()) 
	{
		if (AwarenessDelta > 0)
		{

			SetIsDecreasing(false);
			GetWorld()->GetTimerManager().ClearTimer(DecreaseTimeHandle);

			if (PauseTimeHandle.IsValid())
			{
				GetWorld()->GetTimerManager().ClearTimer(PauseTimeHandle);
			}

			GetWorld()->GetTimerManager().SetTimer(PauseTimeHandle, this, &UAwarenessComponent::OnPauseFinished, AwarenessPauseTime, false);
		}

		CurrentAwarenessValue = FMath::Clamp(CurrentAwarenessValue + AwarenessDelta, 0.f, MaxAwarenessValue); 
		//UE_LOG(LogTemp, Warning, TEXT("Awareness value: %f"), CurrentAwarenessValue);

		if (CurrentAwarenessValue >= MaxAwarenessValue) 
		{
			CurrentAwarenessValue = MaxAwarenessValue;
			StopAwarenessUpdate();

			if (IsValid(AICRef->GetAlertComponent()))
			{
				AICRef->GetAlertComponent()->SetCanUpdateAlert(true); // start alert mode
				
			}
			AICRef->UpdateCurrentStatusTag(E_AITag::SUSPICIOUS); 
		}

	}

}


void UAwarenessComponent::UpdateAwarenessValueFromSense(E_AISense InputSense, bool IsFromWhistle, E_AISightCone CurrentTypeOfCone)
{
	switch (InputSense)
	{
		case E_AISense::SIGHT:
		{
			UpdateAwarenessValue(GetCorrectSightAwareness(CurrentTypeOfCone));
			
			break;
		}

		case E_AISense::HEARING:
		{
			UpdateAwarenessValue(IsFromWhistle ? MaxAwarenessValue : AwarenessIncreaseOnHearing);

			break;
		}

		case E_AISense::TOUCH:
		{
			UpdateAwarenessValue(MaxAwarenessValue);

			break;
		}

	}
}

