#pragma once

#include "WorldObjectWidget.h"
#include "ObjectEditorWorldWidget.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnItemWidgetClicked, UObjectEditorWorldWidgetItemBase*, Widget, const FKey&, Button);

UCLASS(Abstract)
class COREGAMEUI_API UObjectEditorWorldWidgetItemBase : public UWorldObjectWidget {
	GENERATED_BODY()

protected:
	virtual FReply NativeOnMouseButtonDown(const FGeometry& geometry, const FPointerEvent& event) override;
	virtual FReply NativeOnMouseButtonUp(const FGeometry& geometry, const FPointerEvent& event) override;

public:
	UPROPERTY(Category = "Events", BlueprintAssignable)
	FOnItemWidgetClicked OnClicked;

	UFUNCTION(Category = "Widgets", BlueprintCallable)
	virtual void ProcessUpdate() { }
};

///////////////////////////////////////////////////////////////////////////////////////////////////

UCLASS(Abstract)
class COREGAMEUI_API UObjectEditorWorldWidgetBase : public UUserWidget {
	GENERATED_BODY()

protected:
	virtual void NativeDestruct() override;

	UPROPERTY(Category = "References", EditAnywhere, BlueprintReadOnly)
	TSubclassOf<UObjectEditorWorldWidgetItemBase> WidgetClass;
	UPROPERTY(Category = "References", BlueprintReadOnly)
	TArray<UObjectEditorWorldWidgetItemBase*> ConnectionWidgets;

	template<typename WidgetType>
	WidgetType* GetConnectionWidget(const int32 index) const {
		if (!ConnectionWidgets.IsValidIndex(index)) return nullptr;
		return Cast<WidgetType>(ConnectionWidgets[index]);
	}

	UFUNCTION(Category = "Widgets", BlueprintNativeEvent)
	void OnWorldButtonPressed(UObjectEditorWorldWidgetItemBase* widget, const FKey& button);
	virtual void OnWorldButtonPressed_Implementation(UObjectEditorWorldWidgetItemBase* widget, const FKey& button) { }

	virtual void FinishWidgetCreation(UObjectEditorWorldWidgetItemBase* widget);

	UFUNCTION(Category = "Widgets", BlueprintCallable)
	UObjectEditorWorldWidgetItemBase* CreateNewWidget() {
		return CreateNewWidget<UObjectEditorWorldWidgetItemBase>();
	}

	template<typename WidgetType = UObjectEditorWorldWidgetItemBase>
	FORCEINLINE WidgetType* CreateNewWidget() {
		if (WidgetClass && !ensureMsgf(WidgetClass->IsChildOf(WidgetType::StaticClass()),
			TEXT("Class '%s' is not compatible with expected type '%s'"), *WidgetClass->GetName(), *WidgetType::StaticClass()->GetName())) return nullptr;

		WidgetType* widget = CreateWidget<WidgetType>(this, WidgetClass);
		check(widget);
		FinishWidgetCreation(widget);
		return widget;
	}

	UFUNCTION(Category = "Widgets", BlueprintCallable)
	virtual void DestroyCreatedWidgets();

public:
	UFUNCTION(Category = "Widgets", BlueprintCallable)
	virtual void UpdateWidgets();

	UFUNCTION(Category = "Editor", BlueprintCallable)
	virtual void Reset();
};
