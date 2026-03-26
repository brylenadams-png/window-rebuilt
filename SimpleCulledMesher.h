#pragma once


#include <vector>
#include "PipeLine.h"
#include "VertexBuffer.h"
#include "Chunk.h"



class SimpleCulledMesher {

public:
	SimpleCulledMesher() 
	{
	
	};

    int CHUNK_SIZE = 16;

    // Draw a single cube at (x, y, z) if type != 0, culling faces next to non-empty blocks
    void DrawCube(short* Chunk, int x, int y, int z, int cx, int cy, int cz, short type)
    {
        

		auto IsEmpty = [&](int nx, int ny, int nz) {
			// Check bounds
			 // Above chunk is empty
            return Chunk[x + y * CHUNK_SIZE + z * CHUNK_SIZE * CHUNK_SIZE] == 1;
            };

        auto DrawFace = [&](float x0, float y0, float z0,
            float x1, float y1, float z1,
            float x2, float y2, float z2,
            float x3, float y3, float z3) {
                // CCW triangles
                AddVertex(x0 + cx * 16, y0 + cy * 16, z0 + cz * 16, type);
                AddVertex(x2 + cx * 16, y2 + cy * 16, z2 + cz * 16, type);
                AddVertex(x1 + cx * 16, y1 + cy * 16, z1 + cz * 16, type);
                // Triangle 2 (reversed winding)
                AddVertex(x2 + cx * 16, y2 + cy * 16, z2 + cz * 16, type);
                AddVertex(x0 + cx * 16, y0 + cy * 16, z0 + cz * 16, type);
                AddVertex(x3 + cx * 16, y3 + cy * 16, z3 + cz * 16, type);
            };

        // UP
        if (IsEmpty(x, y + 1, z))
            DrawFace(x, y + 1, z, x + 1, y + 1, z, x + 1, y + 1, z + 1, x, y + 1, z + 1);

        // DOWN (y-)
        if (IsEmpty(x, y - 1, z))
            DrawFace(x, y, z, x, y, z + 1, x + 1, y, z + 1, x + 1, y, z);

        // LEFT (x-)
        if (IsEmpty(x - 1, y, z))
            DrawFace(x, y, z, x, y + 1, z, x, y + 1, z + 1, x, y, z + 1);

        // RIGHT (x+)
        if (IsEmpty(x + 1, y, z))
            DrawFace(x + 1, y, z, x + 1, y, z + 1, x + 1, y + 1, z + 1, x + 1, y + 1, z);

        // FRONT (z-)
        if (IsEmpty(x, y, z - 1))
            DrawFace(x, y, z, x + 1, y, z, x + 1, y + 1, z, x, y + 1, z);

        // BACK (z+)
        if (IsEmpty(x, y, z + 1))
            DrawFace(x, y, z + 1, x, y + 1, z + 1, x + 1, y + 1, z + 1, x + 1, y, z + 1);

    }


	void ChunkToMesh(short* Chunk, int cx, int cy, int cz, int csz) {
        int CHUNK_SIZE = 16;
        for (int x = 0; x < CHUNK_SIZE; ++x) {
            for (int y = 0; y < CHUNK_SIZE; ++y) {
                for (int z = 0; z < CHUNK_SIZE; ++z) {
					DrawCube(Chunk,  x,  y,  z,  cx, cy, cz, Chunk[x + y * CHUNK_SIZE + z * CHUNK_SIZE * CHUNK_SIZE]);
                }
            }
        }
	}



	void AddVertex(float x, float y, float z, float type)

	{
		// Convert coords to floats if needed
		Vertex v = { float(x), float(y), float(z), float(type) };

		// Search for it in 'vertices'
		auto it = std::find_if(Vertices.begin(), Vertices.end(),
			[&](const Vertex& existing) {
				return existing.x == v.x && existing.y == v.y && existing.z == v.z && existing.type == v.type;
			});

		if (it != Vertices.end()) {
			// Vertex exists — use its index
			Indices.push_back(static_cast<unsigned short>(std::distance(Vertices.begin(), it)));
		}
		else {
			// Add new vertex and index
			Vertices.push_back(v);
			Indices.push_back(static_cast<unsigned short>(Vertices.size() - 1));
		}
	}

	std::vector <Vertex> Vertices;
	std::vector <unsigned short> Indices ;

private:
	

	
};
