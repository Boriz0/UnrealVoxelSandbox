#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Voxels/VoxelChunkData.h"
#include "VoxelChunkActor.generated.h"

class UMaterialInterface;
class UVoxelCatalog;
class UProceduralMeshComponent;

/** A single world-aligned chunk. ChunkCoordinate determines its world transform. */
UCLASS()
class UNREALMINECRAFT_API AVoxelChunkActor : public AActor
{
	GENERATED_BODY()

public:
	/** Create the procedural mesh and configure it for blocking collision with asynchronous cooking during play. */
	AVoxelChunkActor();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Voxel")
	int32 WorldSeed = 12345;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Voxel")
	FIntVector ChunkCoordinate = FIntVector::ZeroValue;

	/** Assign an opaque surface material with Vertex Color RGB connected to Base Color. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Voxel")
	TObjectPtr<UMaterialInterface> VoxelMaterial;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Voxel")
	TObjectPtr<UVoxelCatalog> Catalog;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Voxel")
	TObjectPtr<UProceduralMeshComponent> ProceduralMesh;

	/** Regenerate a standalone chunk from its seed or request a managed remesh. Callable from Details on the game thread. */
	UFUNCTION(BlueprintCallable, CallInEditor, Category = "Voxel")
	void GenerateChunk();

	/** Return the game-thread voxel data, or nullptr before generation completes. The view lasts until regeneration or unload. */
	const FVoxelChunkData* GetChunkData() const { return ChunkData.GetPtrOrNull(); }

protected:
	/** Start generation for a standalone chunk. The streaming manager schedules builds for chunks it owns. */
	virtual void BeginPlay() override;

	/** Invalidate outstanding standalone builds so their results cannot be applied after play ends. */
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	friend class AVoxelWorldManager;
	friend class FVoxelMaterialSectionsTest;
	/** Adopt newly generated voxels and update or clear changed mesh sections and their collision on the game thread. */
	void ApplyBuild(struct FVoxelChunkBuild& Build);
	TArray<TArray<uint32>> AppliedFaces;
	uint64 Revision = 0;
	TOptional<FVoxelChunkData> ChunkData;
};
