// Fill out your copyright notice in the Description page of Project Settings.

#include "AlertComponent.h"

#include "AwarenessComponent.h"
#include "AI_BaseController.h"
#include "AI_BaseNPC.h"
#include "AIInfo_DataAsset.h"

// Sets default values for this component's properties
UAlertComponent::UAlertComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;
	bAutoActivate = true;
	bWantsInitializeComponent = true;

	
}

void UAlertComponent::InitializeComponent()
{
	Super::InitializeComponent();

	AICRef = Cast<AAI_BaseController>(GetOwner());
	
}



float UAlertComponent::GetCorrectSightAlert(E_AISightCone SightConeType)
{
	switch (SightConeType)
	{

		case E_AISightCone::NARROW:
		{
			return AlertIncreaseOnSight_Narrow;
		}

		case E_AISightCone::WIDE:
		{
			return AlertIncreaseOnSight_Wide;
		}

		case E_AISightCone::PERIPHERAL:
		{
			return AlertIncreaseOnSight_Peripheral;
		}

		case E_AISightCone::BACKWARD:
		{
			return AlertIncreaseOnSight_Backward;
		}

		default:
		{
			return 0.f;
		}
	}
}


	// Called when the game starts
void UAlertComponent::BeginPlay()
{
	Super::BeginPlay();
}


void UAlertComponent::SetupAlert()
{
	if (IsValid(AICRef) && IsValid(AICRef->GetNPCRef()))
	{

		MaxAlertValue = AICRef->GetNPCRef()->GetAAInfo_DataAsset()->MaxAlertValue;
		AlertDecreaseValue = AICRef->GetNPCRef()->GetAAInfo_DataAsset()->AlertDecreaseValue;
		AlertPauseTime = AICRef->GetNPCRef()->GetAAInfo_DataAsset()->AlertPauseTime;
		AlertDecreaseTime = AICRef->GetNPCRef()->GetAAInfo_DataAsset()->AlertDecreaseTime;
		AlertIncreaseOnSight = AICRef->GetNPCRef()->GetAAInfo_DataAsset()->AlertIncreaseOnSight;
		AlertIncreaseOnSight_Narrow = AICRef->GetNPCRef()->GetAAInfo_DataAsset()->AlertIncreaseOnSight_Narrow;
		AlertIncreaseOnSight_Peripheral = AICRef->GetNPCRef()->GetAAInfo_DataAsset()->AlertIncreaseOnSight_Peripheral;
		AlertIncreaseOnSight_Wide = AICRef->GetNPCRef()->GetAAInfo_DataAsset()->AlertIncreaseOnSight_Wide;
		AlertIncreaseOnSight_Backward = AICRef->GetNPCRef()->GetAAInfo_DataAsset()->AlertIncreaseOnSight_Backward;






		SetCanUpdateAlert(false);
	}	CurrentAlertValue = 0;
}


void UAlertComponent::StopAlertUpdate()
{
	
	GetWorld()->GetTimerManager().ClearTimer(PauseTimeHandle);
	GetWorld()->GetTimerManager().ClearTimer(DecreaseTimeHandle);
	SetCanUpdateAlert(false);
}


void UAlertComponent::ResetAlert(bool ResetAwareness)
{
	CurrentAlertValue = 0.f;
	SetCanUpdateAlert(false);


	if (AICRef->CheckCurrentStatusTag(E_AITag::ALERTED)|| AICRef->CheckCurrentStatusTag(E_AITag::HUNTING))
	{
		AICRef->UpdateCurrentStatusTag(E_AITag::SUSPICIOUS);
	}
	
	
	if (ResetAwareness)
	{
		AICRef->GetAwarenessComponent()->ResetAwareness();
	}

}


void UAlertComponent::OnPauseFinished()
{
	GetWorld()->GetTimerManager().ClearTimer(PauseTimeHandle);

	if (!GetIsDecreasing())
	{
		SetIsDecreasing(true);
		OnDecreaseAlertValue();
		GetWorld()->GetTimerManager().SetTimer(DecreaseTimeHandle, this, &UAlertComponent::OnDecreaseAlertValue, AlertDecreaseTime, true);
	}
}


void UAlertComponent::OnDecreaseAlertValue()
{
	if (GetIsDecreasing())
	{
		UpdateAlertValue(-AlertDecreaseValue);

		if (CurrentAlertValue <= 0)
		{
			SetIsDecreasing(false);
			GetWorld()->GetTimerManager().ClearTimer(DecreaseTimeHandle);
		}
	}
}


void UAlertComponent::UpdateAlertValue(float AlertDelta, bool bIsFromTouching)
{
	if (IsValid(AICRef) && GetCanUpdateAlert())
	{
		if (AlertDelta > 0)
		{ 
			SetIsDecreasing(false);
			GetWorld()->GetTimerManager().ClearTimer(DecreaseTimeHandle);
		
			if (PauseTimeHandle.IsValid())
			{
				GetWorld()->GetTimerManager().ClearTimer(PauseTimeHandle);
			}

			GetWorld()->GetTimerManager().SetTimer(PauseTimeHandle, this, &UAlertComponent::OnPauseFinished, AlertPauseTime, false);
		}

		CurrentAlertValue = FMath::Clamp(CurrentAlertValue + AlertDelta, 0.f, MaxAlertValue);

		if (CurrentAlertValue >= MaxAlertValue)
		{
			CurrentAlertValue = MaxAlertValue;
			StopAlertUpdate();
			AICRef->UpdateCurrentStatusTag(bIsFromTouching ? E_AITag::HUNTING : E_AITag::ALERTED);

		}
	}

}


void UAlertComponent::UpdateAlertValueFromSense(E_AISense InputSense, E_AISightCone CurrentTypeOfCone)
{
	switch (InputSense)
	{
		case E_AISense::SIGHT:
		{
			UpdateAlertValue(GetCorrectSightAlert(CurrentTypeOfCone));

			break;
		}

		case E_AISense::HEARING:
		{
			break;
		}

		case E_AISense::TOUCH:
		{
			UpdateAlertValue(MaxAlertValue, true);

			break;

		}

	}
}
