#pragma once

#include "GameFramework/HUD.h"
#include "CoreGameHUD.generated.h"

UCLASS()
class COREGAMEUI_API ACoreGameHUD : public AHUD {
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;

public:
	UPROPERTY(Category = "Widget Types", EditAnywhere, BlueprintReadWrite)
	TSoftClassPtr<class UCorePauseMenuWidget> PauseMenuWidgetClass;
	UPROPERTY(Category = "References", BlueprintReadOnly)
	TObjectPtr<class UCorePauseMenuWidget> PauseMenuWidget;

	UPROPERTY(Category = "Widget Types", EditAnywhere, BlueprintReadWrite)
	TArray<TSoftClassPtr<class UCoreGameWidget>> MainGameWidgetClasses;
	UPROPERTY(Category = "References", BlueprintReadOnly)
	TArray<TObjectPtr<class UCoreGameWidget>> MainGameWidgets;

	UFUNCTION(Category = "HUD Utilities", BlueprintCallable)
	virtual inline bool IsPauseMenuVisible() const;
	UFUNCTION(Category = "HUD Utilities", BlueprintCallable)
	virtual void TogglePauseMenuVisible() { SetPauseMenuVisible(!IsPauseMenuVisible()); }

	UFUNCTION(Category = "HUD Utilities", BlueprintCallable)
	virtual void SetPauseMenuVisible(const bool visible);
};
