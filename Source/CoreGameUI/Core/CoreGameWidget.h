#pragma once

#include "Blueprint/UserWidget.h"
#include "CoreGameWidget.generated.h"

UCLASS(Abstract)
class COREGAMEUI_API UCoreGameWidget : public UUserWidget {
	GENERATED_BODY()

public:
	UPROPERTY(Category = "Widget Properties", EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = 0, Delta = 1))
	int32 ZOrder = 1;

	template <typename OwnerType, typename WidgetClass>
	static WidgetClass* ShowWidget(OwnerType* widgetOwner, TSubclassOf<WidgetClass> widgetClass = WidgetClass::StaticClass(), const FName widgetName = NAME_None) {
		static_assert(!TIsAbstract<WidgetClass>::Value, "Widget class cannot be Abstract");
		static_assert(TIsDerivedFrom<WidgetClass, UCoreGameWidget>::IsDerived, "Widget class must be a CoreGameWidget");

		UClass* widgetClassPtr = widgetClass.Get();
		if (!ensureAlways(widgetClassPtr)) return nullptr;
		WidgetClass* widget = CreateWidget<WidgetClass>(widgetOwner, widgetClassPtr, widgetName);
		if (ensureAlways(widget)) widget->Show();
		return widget;
	}

	template <typename WidgetClass>
	WidgetClass* ShowWidget(TSubclassOf<WidgetClass> widgetClass = WidgetClass::StaticClass(), const FName widgetName = NAME_None) {
		return ShowWidget<ThisClass, WidgetClass>(this, widgetClass, widgetName);
	}

	UFUNCTION(Category = "Widget Control", BlueprintCallable, meta = (DeterminesOutputType = "widgetClass"))
	static UCoreGameWidget* ShowWidget(APlayerController* widgetOwner, TSubclassOf<UCoreGameWidget> widgetClass, const FName widgetName = NAME_None) {
		return ShowWidget<APlayerController, UCoreGameWidget>(widgetOwner, widgetClass, widgetName);
	}

	UFUNCTION(Category = "Widget Control", BlueprintCallable)
	virtual void Show();

	UFUNCTION(Category = "Widget Control", BlueprintCallable)
	virtual void Hide();
};
