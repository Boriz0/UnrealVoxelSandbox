#pragma once

#include "Voxels/VoxelChunkData.h"

using FVoxelOverrides = TMap<FIntVector, uint8>;

/** Game-thread session overrides, indexed first by chunk, then by local voxel. */
struct FVoxelEditStore
{
	/** Store the edited type, removing the override if it matches the generated terrain again. */
	void Record(FIntVector Chunk, FIntVector Local, uint8 Type, uint8 Generated)
	{
		if (Type != Generated)
		{
			FVoxelOverrides& Overrides = Chunks.FindOrAdd(Chunk);
			if (!Overrides.Contains(Local))
			{
				++ModifiedVoxelCount;
			}
			Overrides.Add(Local, Type);
		}
		else if (FVoxelOverrides* Overrides = Chunks.Find(Chunk))
		{
			ModifiedVoxelCount -= Overrides->Remove(Local);
			if (Overrides->IsEmpty())
			{
				Chunks.Remove(Chunk);
			}
		}
	}

	/** Copy a chunk's local overrides for a worker build. */
	FVoxelOverrides Snapshot(FIntVector Chunk) const { return Chunks.FindRef(Chunk); }
	/** Count distinct overridden voxels across loaded and unloaded chunks. */
	int64 NumModifiedVoxels() const { return ModifiedVoxelCount; }

	/** Replace WorldEdits with all overrides in absolute voxel coordinates for checkpoint saving. */
	void Export(TMap<FIntVector, uint8>& WorldEdits) const
	{
		WorldEdits.Reset();
		for (const auto& Chunk : Chunks)
		{
			for (const auto& Edit : Chunk.Value)
			{
				WorldEdits.Add(Chunk.Key * FVoxelChunkData::ChunkSize + Edit.Key, Edit.Value);
			}
		}
	}

	/** Copy only the edits on the specified local axis layer to reconstruct a neighboring chunk's border. */
	FVoxelOverrides SnapshotFace(FIntVector Chunk, int32 Axis, int32 Layer) const
	{
		FVoxelOverrides Result;
		if (const FVoxelOverrides* Edits = Chunks.Find(Chunk))
		{
			for (const auto& Edit : *Edits)
			{
				if (Edit.Key[Axis] == Layer)
				{
					Result.Add(Edit.Key, Edit.Value);
				}
			}
		}
		return Result;
	}

private:
	int64 ModifiedVoxelCount = 0;
	TMap<FIntVector, FVoxelOverrides> Chunks;
};
