// Copyright SiJunyu


#include "Player/MyPlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "Interaction/EnemyInterface.h"

AMyPlayerController::AMyPlayerController()
{
	bReplicates = true;
}

void AMyPlayerController::PlayerTick(float DeltaTime)
{
	Super::PlayerTick(DeltaTime);
	this->CursorTrace();
}

void AMyPlayerController::CursorTrace()
{
	FHitResult CursorHit;
	GetHitResultUnderCursor(ECC_Visibility,false,CursorHit);
	if (!CursorHit.bBlockingHit)
	{
		return;
	}
	
	// Update frame
	LastActor = ThisActor;
	ThisActor = Cast<IEnemyInterface>(CursorHit.GetActor());
	
	if (LastActor == nullptr)
	{
		if (ThisActor != nullptr)
		{
			ThisActor->HighlightActor();
		}
	}
	else
	{
		if (ThisActor == nullptr)
		{
			LastActor->UnHighlightActor();
		}
		else
		{
			if (LastActor != ThisActor)
			{
				LastActor->UnHighlightActor();
				ThisActor->HighlightActor();
			}
		}
	}
}

void AMyPlayerController::BeginPlay()
{
	Super::BeginPlay();
	
	check(PlayerContext);
	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	if (Subsystem)
	{
		Subsystem->AddMappingContext(PlayerContext,0);
	}
	
	bShowMouseCursor = true;
	DefaultMouseCursor = EMouseCursor::Default;
	
	FInputModeGameAndUI InputModeData;
	InputModeData.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	InputModeData.SetHideCursorDuringCapture(false);
	SetInputMode(InputModeData);
}

void AMyPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	
	UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(InputComponent);
	
	//Move
	EnhancedInputComponent->BindAction(MoveAction,ETriggerEvent::Triggered,this,&AMyPlayerController::Move);
	//Zoom
	EnhancedInputComponent->BindAction(ZoomAction, ETriggerEvent::Triggered, this, &AMyPlayerController::Zoom);
}

void AMyPlayerController::Move(const FInputActionValue& InputActionValue)
{
	const FVector2D InputAxisVector = InputActionValue.Get<FVector2D>();
	const FRotator Rotation = GetControlRotation();
	const FRotator YawRotation(0.f,Rotation.Yaw,0.f);
	
	const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
	
	if (GEngine)
	{
		FString DebugMsg = FString::Printf(TEXT("Move Input - X: %f, Y: %f"), InputAxisVector.X, InputAxisVector.Y);
		// 参数说明：Key: -1 (不覆盖旧消息), Duration: 0.f (只显示一帧), Color: 绿色, Message: 字符串
		GEngine->AddOnScreenDebugMessage(-1, 0.f, FColor::Green, DebugMsg);
	}
	
	if (APawn* ControlledPawn = GetPawn<APawn>())
	{
		ControlledPawn->AddMovementInput(ForwardDirection,InputAxisVector.Y);
		ControlledPawn->AddMovementInput(RightDirection,InputAxisVector.X);
	}
}

void AMyPlayerController::Zoom(const FInputActionValue& InputActionValue)
{
	// 获取滚轮输入值（向前滚动为正，向后为负）
	const float ZoomValue = InputActionValue.Get<float>();
	
	if (GEngine) 
	{
		GEngine->AddOnScreenDebugMessage(-1, 0.f, FColor::Yellow, FString::Printf(TEXT("Zoom Value: %f"), ZoomValue));
	}

	if (APawn* ControlledPawn = GetPawn<APawn>())
	{
		// 尝试从 Pawn 中获取 SpringArmComponent
		USpringArmComponent* SpringArm = ControlledPawn->FindComponentByClass<USpringArmComponent>();
        
		if (SpringArm)
		{
			// 计算新的长度：旧长度 - (输入 * 速度)
			// 减法是因为滚轮向上(正)通常代表“拉近”
			float NewArmLength = SpringArm->TargetArmLength - (ZoomValue * ZoomSpeed);
            
			// 限制缩放范围
			SpringArm->TargetArmLength = FMath::Clamp(NewArmLength, MinTargetArmLength, MaxTargetArmLength);
		}
	}
}
