// Copyright SiJunyu

#pragma once

#include "CoreMinimal.h"
#include "InputActionValue.h"
#include "GameFramework/PlayerController.h"
#include "MyPlayerController.generated.h"

/**
 * 
 */
class UInputMappingContext;
class UInputAction;
class USpringArmComponent;
class IEnemyInterface;
struct FInputActionValue;

UCLASS()
class CPPTEST_API AMyPlayerController : public APlayerController
{
	GENERATED_BODY()
public:
	AMyPlayerController();
	virtual void PlayerTick( float DeltaTime ) override;
	
protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;
private:
	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputMappingContext> PlayerContext;
	
	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputAction> MoveAction;
	
	void Move(const FInputActionValue& InputActionValue);
	
	//Camera Zoom
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* ZoomAction;
	// 缩放参数
	UPROPERTY(EditAnywhere, Category = "Camera")
	float ZoomSpeed = 100.f;
	UPROPERTY(EditAnywhere, Category = "Camera")
	float MinTargetArmLength = 300.f;
	UPROPERTY(EditAnywhere, Category = "Camera")
	float MaxTargetArmLength = 1500.f;
	void Zoom(const FInputActionValue& InputActionValue);
	
	//CursorTrace
	void CursorTrace();
	IEnemyInterface* LastActor;
	IEnemyInterface* ThisActor;
};
