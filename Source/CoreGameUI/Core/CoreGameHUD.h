#pragma once

#include "GameFramework/HUD.h"
#include "CoreGameHUD.generated.h"

UCLASS()
class COREGAMEUI_API ACoreGameHUD : public AHUD {
	GENERATED_BODY()

public:
	virtual void BeginPlay() override;

	UPROPERTY(Category = "Widget Types", EditAnywhere, BlueprintReadWrite)
	TSoftClassPtr<class UCorePauseMenuWidget> PauseMenuWidgetClass;
	UPROPERTY(Category = "References", BlueprintReadOnly)
	TObjectPtr<class UCorePauseMenuWidget> PauseMenuWidget;

	UPROPERTY(Category = "Widget Types", EditAnywhere, BlueprintReadWrite)
	TArray<TSoftClassPtr<class UCoreGameWidget>> MainGameWidgetClasses;
	UPROPERTY(Category = "References", BlueprintReadOnly)
	TArray<TObjectPtr<class UCoreGameWidget>> MainGameWidgets;

	UFUNCTION(BlueprintCallable)
	virtual inline bool IsPauseMenuVisible() const;
	UFUNCTION(BlueprintCallable)
	virtual inline void TogglePauseMenuVisible() { SetPauseMenuVisible(!IsPauseMenuVisible()); }
	UFUNCTION(BlueprintCallable)
	virtual void SetPauseMenuVisible(bool visible);
};
