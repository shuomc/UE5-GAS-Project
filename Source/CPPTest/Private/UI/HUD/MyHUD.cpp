// Copyright SiJunyu


#include "UI/HUD/MyHUD.h"
#include "UI/Widget/MyUserWidget.h"
#include "Blueprint/UserWidget.h"

UOverlayWidgetController* AMyHUD::GetOverlayWidgetController(const FWidgetControllerParams& WCPramas)
{
	 if (OverlayWidgetController == nullptr)
	 {   
	 	OverlayWidgetController = NewObject<UOverlayWidgetController>(this, OverlayWidgetControllerClass);
	 	OverlayWidgetController->SetWidgetControllerParams(WCPramas);
	 	// BindCallbacks to broadcast value change to show on widget
	 	OverlayWidgetController->BindCallbacksToDependencies();
	 	
	 	return OverlayWidgetController;
	 }
	return OverlayWidgetController;
}

void AMyHUD::InitOverlay(APlayerController* PC, APlayerState* PS, UAbilitySystemComponent* ASC, UAttributeSet* AS)
{
	checkf(OverlayWidgetClass, TEXT("OverlayWidgetClass uninitialized, please fill out BP_MyHUD"));
	checkf(OverlayWidgetControllerClass, TEXT("OverlayWidgetController uninitialized, please fill out BP_MyHUD"));
	
	UUserWidget* Widget = CreateWidget<UUserWidget>(GetWorld(), OverlayWidgetClass);
	OverlayWidget = Cast<UMyUserWidget>(Widget);
	
	// Get WidgetController
	const FWidgetControllerParams WidgetControllerParams(PC, PS, ASC, AS);
	UOverlayWidgetController* WidgetController = GetOverlayWidgetController(WidgetControllerParams);
	
	// Bind WidgetController
	OverlayWidget->SetWidgetController(WidgetController);
	
	// Broadcast
	WidgetController->BroadcastInitialValues();
	
	Widget->AddToViewport();
}

