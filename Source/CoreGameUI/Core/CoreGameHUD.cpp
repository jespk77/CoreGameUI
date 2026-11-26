#include "CoreGameHUD.h"
#include "CoreGameWidget.h"
#include "CoreMenuWidget.h"

void ACoreGameHUD::BeginPlay() {
	Super::BeginPlay();

	for (const TSoftClassPtr<UCoreGameWidget>& widgetClass : MainGameWidgetClasses) {
		if (UCoreGameWidget* widget = UCoreGameWidget::ShowWidget(GetOwningPlayerController(), widgetClass.LoadSynchronous()))
			MainGameWidgets.Add(widget);
	}

	if (!PauseMenuWidgetClass.IsNull())
		PauseMenuWidget = UCoreGameWidget::ShowWidget<APlayerController, UCorePauseMenuWidget>(GetOwningPlayerController(), PauseMenuWidgetClass.LoadSynchronous(), "PauseMenuWidget");
}

inline bool ACoreGameHUD::IsPauseMenuVisible() const {
	return PauseMenuWidget && PauseMenuWidget->IsOpen();
}

void ACoreGameHUD::SetPauseMenuVisible(const bool visible) {
	if (!PauseMenuWidget) return;

	if (visible) PauseMenuWidget->OpenMenu();
	else PauseMenuWidget->CloseMenu();
}
