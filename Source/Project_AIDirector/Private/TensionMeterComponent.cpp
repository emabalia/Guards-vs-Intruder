// Fill out your copyright notice in the Description page of Project Settings.

#include "TensionMeterComponent.h"

#include "AIDirector_DataAsset.h"
#include "AI_BaseNPC.h"
#include "AI_Director.h"
#include "AI_BaseController.h"

// Sets default values for this component's properties
UTensionMeterComponent::UTensionMeterComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;
	bAutoActivate = true;
	bWantsInitializeComponent = true;
}

void UTensionMeterComponent::InitializeComponent()
{
	AIDirectorRef = Cast<AAI_Director>(GetOwner());

	Super::InitializeComponent();

	

}


// Called when the game starts
void UTensionMeterComponent::BeginPlay()
{
	Super::BeginPlay();

	SetupTensionMeterComponent();
	StartTensionMeter();
}


void UTensionMeterComponent::SetupTensionMeterComponent()
{
	if (IsValid(AIDirectorRef) && AIDirectorRef->GetAIDiretorDataAsset())
	{
		TensionIncreaseValue = AIDirectorRef->GetAIDiretorDataAsset()->TensionIncreaseValue;
		TensionDecayValue = AIDirectorRef->GetAIDiretorDataAsset()->TensionDecayValue;
		MaxTensionValue = AIDirectorRef->GetAIDiretorDataAsset()->MaxTensionValue;
		MinTensionThreshold = AIDirectorRef->GetAIDiretorDataAsset()->MinTensionThreshold;
		MaxTensionThreshold = AIDirectorRef->GetAIDiretorDataAsset()->MaxTensionThreshold;
		UpdateTensionFrequency = AIDirectorRef->GetAIDiretorDataAsset()->UpdateTensionFrequency;
	}
}


void UTensionMeterComponent::StartTensionMeter()
{
	if (IsValid(AIDirectorRef))
	{
		GetWorld()->GetTimerManager().SetTimer(UpdateTensionTimerHandle, this, &UTensionMeterComponent::UpdateTension, UpdateTensionFrequency, true);
	
		AIDirectorRef->StartUpdateDirector();
	}

}


void UTensionMeterComponent::UpdateTensionValue(int32 TensionValue)
{
	CurrentTensionValue = FMath::Clamp(CurrentTensionValue + TensionValue, 0, MaxTensionValue);
}

void UTensionMeterComponent::UpdateTension()
{
	if (IsValid(AIDirectorRef))
	{
		int32 CloseNPCs = AIDirectorRef->GetCloseNPCs();
		int32 NewTensionValue = (CloseNPCs > 0 ? (CloseNPCs * TensionIncreaseValue) : -TensionDecayValue);
 
		UpdateTensionValue(NewTensionValue);

	}

	else
	{
		GetWorld()->GetTimerManager().ClearTimer(UpdateTensionTimerHandle);
	}
}
