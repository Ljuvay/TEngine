#ifndef TERRAIN_H
#define TERRAIN_H

#include <unordered_map>

#include "cTypes.h"
#include "common.h"
#include "util/Noise/noise.h"

inline constexpr int DEFAULT_TERRAIN_SIZE = 1000;
inline constexpr int DEFAULT_CHUNK_DIVISIONS = 10;

inline constexpr int DEFAULT_CHUNK_RESOLUTION = 10;

namespace World
{
	namespace
	{
		using chunkCache = std::unordered_map<glm::vec2, chunk>;
		using noisePasses = std::unordered_map<std::string, TerrainSettings>

		struct TerrainSettings
		{
			int ChunkDivisions = DEFAULT_CHUNK_DIVISIONS;
			int TerrainSizeX = DEFAULT_TERRAIN_SIZE;
			int TerrainSizeY = DEFAULT_TERRAIN_SIZE;
		};

		struct ChunkSettings
		{
			int ChunkResolution = DEFAULT_CHUNK_RESOLUTION;
		};
	}

	struct Chunk
	{
		std::shared_ptr<Model> cModel;
		glm::vec2 cPos;

		Chunk() = default;
		~Chunk() { destroy(); }

		Chunk(const Chunk&) = delete;
		Chunk& operator=(const Chunk&) = delete;

		Chunk(Chunk&& c) noexcept
			: cModel(std::move(c.cModel)),
			cPos(c.cPos)
		{
			c.cPos = glm::vec2(0.0);
		}
		Chunk& operator=(Chunk&& c) noexcept
		{
			if (this != &c) {
				destroy();
				cPos = c.cPos;
			}
			return *this;
		}

		void destroy()
		{
			this->cModel.reset();
		}
	};

	class Terrain
	{
	public:
		Terrain() = default;
		~Terrain() { destroy(); }

		void generate() 
		{
		
		}

		void modify()
		{

		}

		void destroy()
		{
			for (auto& c : m_Chunks)
			{
				c.destroy();
			}
		}

	private:
		void generateChunks()
		{

		}

		chunkCache m_Chunks;
	}
}

#endif // !TERRAIN_H
