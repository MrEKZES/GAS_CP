// Copyright Epic Games, Inc. All Rights Reserved.


#include "GAS_KTPlayerController.h"

#include "AbilitySystemComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "InputMappingContext.h"
#include "GAS_KTCameraManager.h"
#include "Blueprint/UserWidget.h"
#include "GAS_KT.h"
#include "PlayerStateBase.h"
#include "Widgets/Input/SVirtualJoystick.h"

UAbilitySystemComponent* AGAS_KTPlayerController::GetAbilitySystemComponent() const
{
	APlayerStateBase* PlayerStateBase = GetPlayerState<APlayerStateBase>();
	if (IsValid(PlayerStateBase))
	{
		return PlayerStateBase->AbilitySystemComponent;
	}
	return nullptr;
}

void AGAS_KTPlayerController::OnPocess(APawn* aPawn)
{
	Super::OnPossess(aPawn);
	
	UAbilitySystemComponent* AbilitySystemComponent = GetAbilitySystemComponent();
	if (IsValid(AbilitySystemComponent))
	{
		AbilitySystemComponent->SetAvatarActor(aPawn);
		AbilitySystemComponent->RefreshAbilityActorInfo();
	}
}

AGAS_KTPlayerController::AGAS_KTPlayerController()
{
	// set the player camera manager class
	PlayerCameraManagerClass = AGAS_KTCameraManager::StaticClass();
}

void AGAS_KTPlayerController::BeginPlay()
{
	Super::BeginPlay();

	
	// only spawn touch controls on local player controllers
	if (ShouldUseTouchControls() && IsLocalPlayerController())
	{
		// spawn the mobile controls widget
		MobileControlsWidget = CreateWidget<UUserWidget>(this, MobileControlsWidgetClass);

		if (MobileControlsWidget)
		{
			// add the controls to the player screen
			MobileControlsWidget->AddToPlayerScreen(0);

		} else {

			UE_LOG(LogGAS_KT, Error, TEXT("Could not spawn mobile controls widget."));

		}

	}
}

void AGAS_KTPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	// only add IMCs for local player controllers
	if (IsLocalPlayerController())
	{
		// Add Input Mapping Context
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			for (UInputMappingContext* CurrentContext : DefaultMappingContexts)
			{
				Subsystem->AddMappingContext(CurrentContext, 0);
			}

			// only add these IMCs if we're not using mobile touch input
			if (!ShouldUseTouchControls())
			{
				for (UInputMappingContext* CurrentContext : MobileExcludedMappingContexts)
				{
					Subsystem->AddMappingContext(CurrentContext, 0);
				}
			}
		}
	}
	
}

bool AGAS_KTPlayerController::ShouldUseTouchControls() const
{
	// are we on a mobile platform? Should we force touch?
	return SVirtualJoystick::ShouldDisplayTouchInterface() || bForceTouchControls;
}
