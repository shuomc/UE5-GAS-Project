// Copyright SiJunyu


#include "Public/Character/PlayerCharacter.h"

#include "AbilitySystemComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Player/MyPlayerController.h"
#include "Player/MyPlayerState.h"
#include "UI/HUD/MyHUD.h"

APlayerCharacter::APlayerCharacter()
{
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f,400.f,0.0f);
	GetCharacterMovement()->bConstrainToPlane = true;
	GetCharacterMovement()->SetPlaneConstraintNormal(FVector(0.0f, 0.0f, 1.0f));
	GetCharacterMovement()->bSnapToPlaneAtStart = true;
	
	bUseControllerRotationPitch = false;
	bUseControllerRotationRoll = false;
	bUseControllerRotationYaw = false;
}

void APlayerCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	
	//~ Init ability actor for server
	InitAbilityActorInfo();
}

void APlayerCharacter::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();
	
	//~ Init ability actor for client
	InitAbilityActorInfo();
}

void APlayerCharacter::InitAbilityActorInfo()
{
	AMyPlayerState* MyPlayerState = GetPlayerState<AMyPlayerState>();
	if(MyPlayerState)
	{
		MyPlayerState->GetAbilitySystemComponent()->InitAbilityActorInfo(MyPlayerState,this);
		AbilitySystemComponent = MyPlayerState->GetAbilitySystemComponent();
		AttributeSet = MyPlayerState->GetAttributeSet();
		
		AMyPlayerController* MyPlayerController = Cast<AMyPlayerController>(GetController());
		if(MyPlayerController)
		{
			AMyHUD* MyHUD = Cast<AMyHUD>(MyPlayerController->GetHUD());
			if(MyHUD)
			{
				MyHUD->InitOverlay(MyPlayerController, MyPlayerState, AbilitySystemComponent, AttributeSet);
			}
		}
	}
}
