#pragma once

#include "CoreGameWidget.h"
#include "CoreMenuWidget.generated.h"

UCLASS(Abstract)
class COREGAMEUI_API UCoreMenuWidget : public UCoreGameWidget {
	GENERATED_BODY()

protected:
	UFUNCTION(Category = "Reduced Resource Override", BlueprintCallable)
	void SetReducedResourceOverride(const bool override) const;

public:
	UCoreMenuWidget(const FObjectInitializer& initializer = FObjectInitializer::Get());

	UPROPERTY(Category = "Reduced Resource Override", EditAnywhere, BlueprintReadWrite)
	bool DisableWorldRendering = false;
	UPROPERTY(Category = "Reduced Resource Override", EditAnywhere, BlueprintReadWrite)
	bool LowerFramerate = false;

	UFUNCTION(Category = "Common Controls", BlueprintCallable)
	virtual void ExitGame(const bool force = false);
};

///////////////////////////////////////////////////////////////////////////////////////////////////

UCLASS(Abstract)
class COREGAMEUI_API UCorePauseMenuWidget : public UCoreMenuWidget {
	GENERATED_BODY()

protected:
	UFUNCTION()
	virtual void OnVisibilityChange(const ESlateVisibility visible);

	virtual void NativeOnInitialized() override;
	virtual void NativeDestruct() override;

public:
	UFUNCTION(Category = "Common Controls", BlueprintCallable)
	virtual bool IsOpen() const { return IsVisible(); }

	UFUNCTION(Category = "Common Controls", BlueprintCallable)
	virtual void OpenMenu();
	UFUNCTION(Category = "Common Controls", BlueprintCallable)
	virtual void CloseMenu();
};
