#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Voxels/VoxelChunkBuild.h"
#include "VoxelWorldManager.generated.h"

class AVoxelChunkActor;
class UMaterialInterface;
class UVoxelCatalog;

/** Streams a bounded grid around player zero, independent of this Actor's transform. */
UCLASS()
class UNREALMINECRAFT_API AVoxelWorldManager : public AActor
{
	GENERATED_BODY()

public:
	/** Select the default voxel catalog and schedule streaming updates before physics. */
	AVoxelWorldManager();

	/** Clear streamed chunks and session edits, then center preview streaming on the supplied camera. */
	void SetMenuPreview(AActor* Camera);
	/** Reset streaming for the supplied seed and restore world-space edits against its generated terrain. */
	void StartWorld(int32 Seed, const TMap<FIntVector, uint8>& WorldEdits);
	/** Copy the session's voxel overrides into world coordinates for a checkpoint. */
	void ExportEdits(TMap<FIntVector, uint8>& OutEdits) const { EditStore.Export(OutEdits); }
	/** Check that streamed columns under the saved player capsule have voxel data and cooked collision wherever needed. */
	bool IsRestoreAreaReady(FVector Location, double CapsuleRadius) const;
	/** Check whether gameplay streaming has loaded chunks and finished all queued builds and updates. */
	bool IsInitialGridReady() const;
	/** Look up the catalog's natural solid block type at world voxel height Z. */
	uint8 SolidAtHeight(int64 Z) const { return CatalogData->SolidAtHeight(Z); }
	/** Trace through the expected ground surface to confirm the spawn point has usable terrain collision. */
	bool HasSurfaceCollision(const FVector& Surface) const;
	/** Game-thread counters. Pending includes queued, generating and awaiting-upload chunks, not remeshes. */
	void GetWorldStatistics(int32& Loaded, int64& Pending, int64& Modified) const;
	/** Adjust both radii by 10% (rounded to whole chunks, minimum step one). */
	void AdjustStreamingRadii(bool bIncrease);

	/** Game-thread access in voxel units. False means the requested chunk is unavailable. */
	bool GetWorldVoxel(FIntVector WorldVoxel, uint8& OutType) const;
	/** The lowest voxel row is an unbreakable floor, including for negative layer ranges. */
	bool IsBottomVoxel(FIntVector WorldVoxel) const;
	/** Apply an edit to a loaded voxel, record its difference from generated terrain and schedule affected meshes for rebuilding. */
	bool SetWorldVoxel(FIntVector WorldVoxel, uint8 Type);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Voxel")
	int32 WorldSeed = 12345;

	/** Inclusive square load radius in X/Y around the player's chunk. Configure before Play. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Voxel", meta = (ClampMin = "0", UIMin = "0"))
	int32 HorizontalRadius = 2;

	/** Retain chunks within this square radius; must exceed HorizontalRadius. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Voxel", meta = (ClampMin = "1", UIMin = "1"))
	int32 UnloadRadius = 3;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Voxel", meta = (ClampMin = "1", UIMin = "1"))
	int32 MaxChunksPerFrame = 2;

	/** Running jobs and completed meshes waiting for upload share this limit. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Voxel", meta = (ClampMin = "1"))
	int32 MaxConcurrentTasks = 4;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Voxel", meta = (ClampMin = "1"))
	int32 MaxMeshUploadsPerFrame = 1;

	/** Schedule a mesh from the loaded chunk's current voxels. Game thread only. */
	UFUNCTION(BlueprintCallable, Category = "Voxel")
	bool MarkChunkDirty(FIntVector Coordinate);

	/** Inclusive vertical layer range. Negative layers are supported. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Voxel")
	int32 MinVerticalLayer = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Voxel")
	int32 MaxVerticalLayer = 1;

	/** Shared vertex-color material assigned before each chunk generates its mesh. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Voxel")
	TObjectPtr<UMaterialInterface> VoxelMaterial;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Voxel")
	TObjectPtr<UVoxelCatalog> Catalog;

protected:
	/** Build the worker catalog snapshot and disable streaming if the catalog or streaming settings are invalid. */
	virtual void BeginPlay() override;
	/** Track the player or preview camera, apply ready meshes and launch queued builds within the configured budgets. */
	virtual void Tick(float DeltaSeconds) override;
	/** Stop streaming updates and release the manager's chunks and pending work. */
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	TSharedPtr<const FVoxelCatalogSnapshot> CatalogData;
	/** Drop build handles and queues and destroy streamed chunk actors when leaving or replacing a world. */
	void ClearStreamedWorld();
	TWeakObjectPtr<AActor> PreviewCamera;
	bool bPreview = false;
	FVoxelEditStore EditStore;
	/** After a boundary occupancy change, rebuild neighbors with an affected solid face and invalidate stale initial builds. */
	void InvalidateNeighbors(FIntVector Chunk, FIntVector EditedLocal);
	/** Unload distant chunks, mark obsolete builds and queue missing or dirty chunks in distance order. */
	void UpdateStreaming(const FIntVector& PlayerChunk);
	/** Return the existing chunk actor or spawn and register one at the chunk's world origin. */
	AVoxelChunkActor* SpawnChunk(const FIntVector& Coordinate);
	/** Discard stale results and apply ready meshes nearest first within the per-frame upload budget. */
	void UploadCompletedBuilds();
	// PendingLoads -> Builds (running or ready) -> SpawnedChunks. A remesh keeps its Actor.
	struct FBuildRequest
	{
		FVoxelChunkBuild::FTask Task;
		TWeakObjectPtr<AVoxelChunkActor> Source;
		uint64 Revision = 0;
		bool bRemesh = false;
		bool bObsolete = false;
	};
	TMap<FIntVector, FBuildRequest> Builds;
	TSet<FIntVector> DirtyChunks;
	/** Test whether a chunk lies inside the inclusive square around the current streaming center in X and Y. */
	bool IsWithinHorizontalRadius(const FIntVector& Coordinate, int32 Radius) const;

	TArray<FIntVector> PendingLoads;
	int32 NextPendingLoad = 0;
	FIntVector StreamingCenter = FIntVector::ZeroValue;
	bool bHasStreamingCenter = false;
	bool bNeedsStreamingUpdate = false;

	/** Remove the destroyed actor from streaming state and request a fresh streaming update. */
	UFUNCTION()
	void HandleChunkDestroyed(AActor* DestroyedActor);

	/** Only chunks owned by this manager; never serialized into the level. */
	UPROPERTY(Transient)
	TMap<FIntVector, AVoxelChunkActor*> SpawnedChunks;
};
