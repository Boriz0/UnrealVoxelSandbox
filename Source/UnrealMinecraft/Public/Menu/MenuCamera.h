#pragma once

#include "Camera/CameraActor.h"
#include "MenuCamera.generated.h"

UCLASS()
class UNREALMINECRAFT_API AMenuCamera : public ACameraActor
{
	GENERATED_BODY()

public:
	/** Enable ticking to rotate the menu preview camera. */
	AMenuCamera();
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Menu Camera", meta=(Units="cm", ClampMin="0"))
	float CameraHeight = 2500.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Menu Camera", meta=(ClampMin="-89", ClampMax="0"))
	float CameraPitch = -20.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Menu Camera", meta=(Units="deg/s"))
	float RotationSpeed = 6.f;

protected:
	/** Raise the camera by CameraHeight and apply the preview pitch while keeping its starting yaw. */
	virtual void BeginPlay() override;
	/** Pan the preview at RotationSpeed degrees per second while holding the configured pitch. */
	virtual void Tick(float DeltaSeconds) override;
};
