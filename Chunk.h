#pragma once
#include <array>
#include <optional>
#include "string"
#include <fstream>
#include <cstdint>
#include <vector>
#include "win.h"
#include <string>

/* 
one voxel = 2 bytes or 16 bits


bit 1 is this a nother chunk location and not a block type
bit 2 did all block data fit or is the data a key to a nother longer block location
bits 3-16 is block type or chunk location


*/

static const int CHUNK_SIZE = 16 * 16 * 16; // Assuming each voxel uses 2 bytes
static const int MAX_LOD_DEPTH = 3;


class HashTable {
public:
    unsigned short* HashMap;

    size_t MAX_HASHES;

    HashTable(size_t size = 100003)
        : MAX_HASHES(size)
    {
        HashMap = new unsigned short[MAX_HASHES] {};
    }

    ~HashTable() {
        delete[] HashMap;
    }
    void SetHash(long cx, long cy, long cz, int lvl, unsigned short Location) {
        HashMap[hash(cx, cy, cz, lvl)] = Location;
    }
    unsigned short GetHash(long cx, long cy, long cz, int lvl) const {
        return HashMap[hash(cx, cy, cz, lvl)];
    }

    size_t hash(long cx, long cy, long cz, int lvl) const {
        uint64_t h = (uint64_t)(
            ((uint64_t)cx * 73856093ULL) ^
            ((uint64_t)cy * 19349663ULL) ^
            ((uint64_t)cz * 83492791ULL) ^
            ((uint64_t)lvl * 2654435761ULL)
            );
        return h % MAX_HASHES;
    }
};

class chunkArray {

public:
    short GenerateVoxel(int x, int y, int z, int chunkX, int chunkY, int chunkZ, int lvl) {
        int size = 16 << lvl; // each deeper level = larger world size per chunk
        int worldX = chunkX * size + x;
        int worldY = chunkY * size + y;
        int worldZ = chunkZ * size + z;
      
        return (worldX + worldY + worldZ) % 2;
    }

    void Allocate(int NUMBERofCHUNKS)
    {

        
        ChunkStart = new short[CHUNK_SIZE * NUMBERofCHUNKS];
		MAX_CHUNKS = NUMBERofCHUNKS;
    };
    ~chunkArray() {
		delete[] ChunkStart;
    };
    void GenChunk(long cx, long cy, long cz, int lvl) {
        if (ChunkNumber >= MAX_CHUNKS) return;
        VoxelNumber = 0;
        for (int x = 0; x < 16; x++) {
            for (int y = 0; y < 16; y++) {
                for (int z = 0; z < 16; z++) {
					ChunkStart[ChunkNumber * CHUNK_SIZE + VoxelNumber] = GenerateVoxel(x, y, z, cx, cy, cz, lvl);
                    VoxelNumber++;
                }
            }
        }
        hashTable.SetHash(cx, cy, cz, lvl, ChunkNumber);
        ChunkNumber++;
    };
    short GetPosition(long cx, long cy, long cz, int lvl) {
		return hashTable.GetHash(cx, cy, cz, lvl);
    };
    short* GetPointer(long cx, long cy, long cz, int lvl) {
        unsigned short chunkIndex = hashTable.GetHash(cx, cy, cz, lvl);
        if (chunkIndex >= MAX_CHUNKS) return nullptr; // safety
        return ChunkStart + (chunkIndex * CHUNK_SIZE);
    };

    short* ChunkStart;
	int ChunkNumber = 0;
	int VoxelNumber = 0;
	HashTable hashTable = HashTable(100003);
    

	size_t MAX_CHUNKS;
};
