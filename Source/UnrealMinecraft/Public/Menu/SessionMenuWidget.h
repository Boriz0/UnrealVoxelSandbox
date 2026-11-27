#pragma once

#include "Blueprint/UserWidget.h"
#include "UnrealMinecraftPlayerController.h"
#include "SessionMenuWidget.generated.h"

class UButton;
class UEditableTextBox;
class UTextBlock;
class UWidgetSwitcher;

/** Presentation for the first-person controller's session API. Pages follow the designer switcher order. */
UCLASS(Abstract)
class UNREALMINECRAFT_API USessionMenuWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	/** Populate the title and build credits and style the seed field in the designer and at runtime. */
	virtual void NativePreConstruct() override;
	/** Bind buttons and session events, then display the owning controller's current state. */
	virtual void NativeConstruct() override;
	/** Unsubscribe from controller events when the widget leaves the screen. */
	virtual void NativeDestruct() override;
	/** Handle Escape before child widgets so it can dismiss a dialog or resume paused play. */
	virtual FReply NativeOnPreviewKeyDown(const FGeometry& Geometry, const FKeyEvent& Key) override;

private:
	UPROPERTY(meta=(BindWidget)) TObjectPtr<UTextBlock> Title;
	UPROPERTY(meta=(BindWidget)) TObjectPtr<UWidgetSwitcher> Pages;
	UPROPERTY(meta=(BindWidget)) TObjectPtr<UButton> ContinueButton;
	UPROPERTY(meta=(BindWidget)) TObjectPtr<UButton> NewButton;
	UPROPERTY(meta=(BindWidget)) TObjectPtr<UButton> ExitButton;
	UPROPERTY(meta=(BindWidget)) TObjectPtr<UButton> RepositoryButton;
	UPROPERTY(meta=(BindWidget)) TObjectPtr<UTextBlock> RepositoryCredit;
	UPROPERTY(meta=(BindWidget)) TObjectPtr<UButton> ConfirmButton;
	UPROPERTY(meta=(BindWidget)) TObjectPtr<UButton> BackButton;
	UPROPERTY(meta=(BindWidget)) TObjectPtr<UButton> RandomButton;
	UPROPERTY(meta=(BindWidget)) TObjectPtr<UButton> StartButton;
	UPROPERTY(meta=(BindWidget)) TObjectPtr<UButton> CancelButton;
	UPROPERTY(meta=(BindWidget)) TObjectPtr<UEditableTextBox> SeedBox;
	UPROPERTY(meta=(BindWidget)) TObjectPtr<UTextBlock> ContinueLabel;
	UPROPERTY(meta=(BindWidget)) TObjectPtr<UTextBlock> LoadingLabel;
	UPROPERTY(meta=(BindWidget)) TObjectPtr<UTextBlock> Warning;
	UPROPERTY(meta=(BindWidget)) TObjectPtr<UTextBlock> Status;

	/** Return the owning player as the controller that manages this session. */
	AUnrealMinecraftPlayerController* Controller() const;
	/** Update the active page, focus and Continue button when the session state changes. */
	UFUNCTION() void Refresh(EVoxelSessionState State);
	/** Display the session error, hiding the status text when the message is empty. */
	UFUNCTION() void ShowError(FText Message);
	/** Display the controller's latest progress message on the loading page. */
	UFUNCTION() void ShowLoading(FText Message);
	/** Ask the controller to load a checkpoint from the main menu or resume paused play. */
	UFUNCTION() void ContinueClicked();
	/** Open seed entry, asking for confirmation first if a save or paused session would be replaced. */
	UFUNCTION() void NewClicked();
	/** Request an exit that saves an active session before quitting. */
	UFUNCTION() void ExitClicked();
	/** Open the project's GitHub repository in the default browser. */
	UFUNCTION() void OpenRepository();
	/** Open the seed page with an empty, focused input field. */
	UFUNCTION() void SeedPage();
	/** Dismiss the current dialog and restore the page for the current session state. */
	UFUNCTION() void Cancel();
	/** Fill the input with a generated seed and clear any previous validation error. */
	UFUNCTION() void Randomize();
	/** Validate the entered seed and start a world, generating a seed if the field is empty. */
	UFUNCTION() void Start();
};
