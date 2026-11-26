#include "ToggleableButton.h"
#include "Components/ButtonSlot.h"

void SToggleableButton::SetSelected(const bool selected) {
	if (selected != IsSelected()) {
		isSelected = selected;
		SetAppearPressed(isSelected);
	}
}

///////////////////////////////////////////////////////////////////////////////////////////////////

TSharedRef<SWidget> UToggleableButton::RebuildWidget() {
	PRAGMA_DISABLE_DEPRECATION_WARNINGS
	MyButton = SNew(SToggleableButton)
		.OnClicked(BIND_UOBJECT_DELEGATE(FOnClicked, HandleClicked))
		.OnPressed(BIND_UOBJECT_DELEGATE(FSimpleDelegate, SlateHandlePressed))
		.OnReleased(BIND_UOBJECT_DELEGATE(FSimpleDelegate, SlateHandleReleased))
		.OnHovered_UObject(this, &ThisClass::SlateHandleHovered)
		.OnUnhovered_UObject(this, &ThisClass::SlateHandleUnhovered)
		.OnReceivedFocus_UObject(this, &ThisClass::SlateHandleOnReceivedFocus)
		.OnLostFocus_UObject(this, &ThisClass::SlateHandleOnLostFocus)
		.OnSlateButtonDragDetected(BIND_UOBJECT_DELEGATE(FOnDragDetected, SlateHandleDragDetected))
		.OnSlateButtonDragEnter(BIND_UOBJECT_DELEGATE(FOnDragEnter, SlateHandleDragEnter))
		.OnSlateButtonDragLeave(BIND_UOBJECT_DELEGATE(FOnDragLeave, SlateHandleDragLeave))
		.OnSlateButtonDragOver(BIND_UOBJECT_DELEGATE(FOnDragOver, SlateHandleDragOver))
		.OnSlateButtonDrop(BIND_UOBJECT_DELEGATE(FOnDrop, SlateHandleDrop))
		.ButtonStyle(&WidgetStyle)
		.ClickMethod(ClickMethod).TouchMethod(TouchMethod).PressMethod(PressMethod)
		.IsFocusable(IsFocusable).AllowDragDrop(bAllowDragDrop);
	PRAGMA_ENABLE_DEPRECATION_WARNINGS
	if (GetChildrenCount() > 0) Cast<UButtonSlot>(GetContentSlot())->BuildSlot(MyButton.ToSharedRef());

	return MyButton.ToSharedRef();
}

FReply UToggleableButton::HandleClicked() {
	if (SButton* button = MyButton.Get()) static_cast<SToggleableButton*>(button)->ToggleSelected();
	return SlateHandleClicked();
}
