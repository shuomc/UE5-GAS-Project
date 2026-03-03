// Copyright SiJunyu

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UObject/ObjectRename.h"
#include "MyUserWidget.generated.h"

/**
 * 
 */
UCLASS()
class CPPTEST_API UMyUserWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable)
	void SetWidgetController(UObject* InWidgetController);
	
	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<UObject> WidgetController;
	
	UFUNCTION(BlueprintCallable, Category = "UI")
	void SetValue(float InPercent);

protected:
	
	UPROPERTY(BlueprintReadWrite, Category = "UI")
	TObjectPtr<UMaterialInstanceDynamic> DynamicMaterial;
	
	UFUNCTION(BlueprintImplementableEvent)
	void WidgetControllerSet();
};
