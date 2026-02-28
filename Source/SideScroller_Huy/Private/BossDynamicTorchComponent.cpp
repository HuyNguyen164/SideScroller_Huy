// Fill out your copyright notice in the Description page of Project Settings.


#include "BossDynamicTorchComponent.h"
#include "Components/LocalLightComponent.h"
#include "Components/LightComponent.h"

// Sets default values for this component's properties
UBossDynamicTorchComponent::UBossDynamicTorchComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UBossDynamicTorchComponent::BeginPlay()
{
	Super::BeginPlay();

	if (const AActor* Owner = GetOwner())
	{
		HuDungLightComponent = Owner->FindComponentByClass<ULightComponent>();
		UE_LOG(LogTemp, Warning, TEXT("Tim thay LightComponent tren Actor: %s"), *Owner->GetName());
	}
	
	if (!HuDungLightComponent)
	{
		UE_LOG(LogTemp, Warning, TEXT("Khong tim thay LightComponent tren Actor: %s"), *GetOwner()->GetName());
	}
}


// Called every frame
void UBossDynamicTorchComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UBossDynamicTorchComponent::DieuChinhDen(float CuongDoMoi, FLinearColor MauMoi, float FalloffMoi)
{
	if (HuDungLightComponent)
	{
		HuDungLightComponent->SetIntensity(CuongDoMoi);
		HuDungLightComponent->SetLightColor(MauMoi);
		
		// Cast tu LightComponent xuong LocalLightComponent va dieu chinh AttenuationRadius
		if (ULocalLightComponent* LocalLight = Cast<ULocalLightComponent>(HuDungLightComponent))
		{
			LocalLight->SetAttenuationRadius(FalloffMoi); 
		}
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Khong the dieu chinh den: LightComponent khong tim thay!"));
	}
}

