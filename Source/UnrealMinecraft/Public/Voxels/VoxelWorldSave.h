#pragma once

#include "GameFramework/SaveGame.h"
#include "Voxels/VoxelInventory.h"
#include "VoxelWorldSave.generated.h"

/** A checkpoint of the procedural world. Positions in Edits are absolute voxel coordinates. */
UCLASS()
class UVoxelWorldSave : public USaveGame
{
	GENERATED_BODY()

public:
	// Zero defaults ensure Unreal serializes the actual versions even with delta serialization.
	UPROPERTY() int32 FormatVersion = 0;
	UPROPERTY() int32 GeneratorVersion = 0;
	UPROPERTY() int64 Generation = 0;
	UPROPERTY() int32 Seed = 0;
	UPROPERTY() bool bNoclip = false;
	UPROPERTY() FTransform PlayerTransform;
	UPROPERTY() FRotator ViewRotation = FRotator::ZeroRotator;
	UPROPERTY() TMap<FIntVector, uint8> Edits;
	UPROPERTY() FVoxelInventory Inventory;

	/** Check whether either checkpoint slot exists, including an unreadable or incompatible save. */
	static bool Exists();
	/** Return the newest compatible checkpoint with a valid checksum. If requested, report its slot or INDEX_NONE when none loads. */
	static UVoxelWorldSave* LoadLatest(int32* OutSlot = nullptr);
	/** Write the next checkpoint to the alternate slot and verify its bytes by reading them back. */
	bool Commit();
private:
	/** Check save and generator versions, checkpoint sequence, player transform, view rotation and inventory. */
	bool IsCompatible() const;
};
