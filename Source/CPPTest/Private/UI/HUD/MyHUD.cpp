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
	
	const FWidgetControllerParams WidgetControllerParams(PC, PS, ASC, AS);
	UOverlayWidgetController* WidgetController = GetOverlayWidgetController(WidgetControllerParams);
	
	OverlayWidget->SetWidgetController(WidgetController);
	
	Widget->AddToViewport();
}

