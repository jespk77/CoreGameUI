#include "CoreMenuWidget.h"

void UCorePauseMenuWidget::OnVisibilityChange(const ESlateVisibility visible) {
	GetOwningPlayer()->SetPause(visible == ESlateVisibility::Visible);
}

void UCorePauseMenuWidget::NativeOnInitialized() {
	Super::NativeOnInitialized();
	OnVisibilityChanged.AddDynamic(this, &UCorePauseMenuWidget::OnVisibilityChange);
}

void UCorePauseMenuWidget::NativeDestruct() {
	OnVisibilityChanged.RemoveDynamic(this, &UCorePauseMenuWidget::OnVisibilityChange);
}

UCorePauseMenuWidget::UCorePauseMenuWidget(const FObjectInitializer& initializer) : Super(initializer) {
	ZOrder = 2;
}

void UCorePauseMenuWidget::OpenMenu() {
	SetVisibility(ESlateVisibility::Visible);
}

void UCorePauseMenuWidget::CloseMenu() {
	SetVisibility(ESlateVisibility::Hidden);
}

void UCorePauseMenuWidget::ExitGame(bool force) {
	GetOwningPlayer()->ConsoleCommand(force ? "quit force" : "quit");
}
