#pragma once

#include "Widgets/Input/SButton.h"

class COREGAMEUI_API SToggleableButton : public SButton {
	//SLATE_DECLARE_WIDGET_API(SToggleableButton, SButton, COREGAMEUI_API);
	typedef SButton Super;

protected:
	bool isSelected = false;

public:
	bool IsSelected() const { return isSelected; }
	void SetSelected(const bool selected);
	void ToggleSelected() { SetSelected(!IsSelected()); }
};

///////////////////////////////////////////////////////////////////////////////////////////////////

#include "Components/Button.h"
#include "ToggleableButton.generated.h"

/**
 * The toggleable button is a regular button except when it is clicked it remains in a pressed state until clicked again
 *
 * * Single Child
 * * Clickable
 */
UCLASS()
class COREGAMEUI_API UToggleableButton : public UButton {
	GENERATED_BODY()

protected:
	virtual TSharedRef<SWidget> RebuildWidget() override;
	virtual FReply HandleClicked();
};
