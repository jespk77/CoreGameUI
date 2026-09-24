#pragma once

#include "CoreGameWidget.h"
#include "CoreMenuWidget.generated.h"

UCLASS(Abstract)
class COREGAMEUI_API UCorePauseMenuWidget : public UCoreGameWidget {
	GENERATED_BODY()

protected:
	UFUNCTION()
	virtual void OnVisibilityChange(const ESlateVisibility visible);

	virtual void NativeOnInitialized() override;
	virtual void NativeDestruct() override;

public:
	UCorePauseMenuWidget(const FObjectInitializer& initializer = FObjectInitializer::Get());

	UFUNCTION(Category = "Common Controls", BlueprintCallable)
	virtual bool IsOpen() const { return IsVisible(); }
	UFUNCTION(Category = "Common Controls", BlueprintCallable)
	virtual void OpenMenu();
	UFUNCTION(Category = "Common Controls", BlueprintCallable)
	virtual void CloseMenu();
	UFUNCTION(Category = "Common Controls", BlueprintCallable)
	virtual void ExitGame(bool force = false);
};
