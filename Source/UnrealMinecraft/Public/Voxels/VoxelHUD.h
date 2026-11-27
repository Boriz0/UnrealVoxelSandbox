#pragma once

#include "GameFramework/HUD.h"
#include "VoxelHUD.generated.h"

class SVoxelFace;
class UWidgetComponent;

UCLASS()
class AVoxelHUD : public AHUD
{
	GENERATED_BODY()

public:
	/** Create the world-space widget that draws the target face and mining cracks without affecting collision. */
	AVoxelHUD();
	/** Make the face widget tick after the HUD so it paints the current frame's mining progress. */
	virtual void PostInitializeComponents() override;
	/** Update the targeted face, mining cracks and blocked-placement indicator from the player's aim. */
	virtual void Tick(float DeltaSeconds) override;
	/** Draw world statistics and, during gameplay, the crosshair, controls and inventory hotbar. */
	virtual void DrawHUD() override;

private:
	/** Show chunk counts, edited voxel count and streaming radii for the preview or active world. */
	void DrawWorldStatistics();
	/** Position the control guide around the hotbar and include available development shortcuts. */
	void DrawControls(float HotbarLeft, float HotbarTop);
	UPROPERTY()
	TObjectPtr<UWidgetComponent> FaceWidget;
	TSharedPtr<SVoxelFace> FaceDrawing;
	bool bActive = false;
	bool bPlacementBlocked = false;
};
