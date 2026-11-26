#include "CoreMenuWidget.h"

void UCoreMenuWidget::SetReducedResourceOverride(const bool override) const {
	if (const UWorld* world = GetWorld()) world->GetGameViewport()->bDisableWorldRendering = override && DisableWorldRendering;
	if (APlayerController* player = GetOwningPlayer()) player->ConsoleCommand(FString::Format(TEXT("t.MaxFPS"), {override ? 10 : 0}));
}

UCoreMenuWidget::UCoreMenuWidget(const FObjectInitializer& initializer) : Super(initializer) {
	ZOrder = 2;
}

void UCoreMenuWidget::ExitGame(const bool force) {
	if (APlayerController* player = GetOwningPlayer()) player->ConsoleCommand(force ? "quit force" : "quit");
}

///////////////////////////////////////////////////////////////////////////////////////////////////

void UCorePauseMenuWidget::OnVisibilityChange(const ESlateVisibility visible) {
	GetOwningPlayer()->SetPause(visible == ESlateVisibility::Visible);
}

void UCorePauseMenuWidget::NativeOnInitialized() {
	Super::NativeOnInitialized();
	OnVisibilityChanged.AddDynamic(this, &UCorePauseMenuWidget::OnVisibilityChange);
}

void UCorePauseMenuWidget::NativeDestruct() {
	Super::NativeDestruct();
	OnVisibilityChanged.RemoveDynamic(this, &UCorePauseMenuWidget::OnVisibilityChange);
}

void UCorePauseMenuWidget::OpenMenu() {
	SetVisibility(ESlateVisibility::Visible);
}

void UCorePauseMenuWidget::CloseMenu() {
	SetVisibility(ESlateVisibility::Hidden);
}
