#pragma once

#include "model.h"

#define FLOAT_SIZE_BYTES  4   
#define TRIANGLE_VERTICES_DATA_STRIDE_BYTES  32 
#define TRIANGLE_VERTICES_DATA_POS_OFFSET  0  
#define TRIANGLE_VERTICES_DATA_NOR_OFFSET  3 
#define TRIANGLE_VERTICES_DATA_UV_OFFSET  6 

#define MSA3DFILEV_1 12818
#define ANMFILEV_1 12819


class modelCache
{
public:
	modelCache();

	std::string mFileName;
	model* mdl;
	bool mDirty;
};

class modelLoader 
{

public:

	// model chunks
	enum {
			MainChunk				= 0,
			MeshStartChunk			= 1,	
			MeshIDChunk				= 2,	
			MeshNameChunk			= 3,	
			WorldMatrixChunk		= 4,	
			VertexArrayChunk		= 5,	
			IndexArrayChunk			= 6,	
			TextureNameChunk		= 7,	
			MeshEndChunk			= 8,	
			ModelInfoStartChunk		= 9,	
			ModelInfoEndChunk		= 10,
			BoneArrayChunk			= 11,
			UseSkinChunk			= 12,
			AnimationSetChunk		= 13,
			IndexedMeshChunk		= 14,
			ModelNameChunk			= 15,
			TwoSidedChunk			= 16,
			TransparentChunk		= 17,
			PhysicalDefinitionChunk	= 18,
			BoundingBoxChunk		= 19,
			BoundingSphereChunk		= 20,
			MeshReferenceIDChunk	= 21,
			UseTangentSpaceChunk	= 22,
			TangentArrayChunk		= 23

		};
		// animation chunks
		enum {
			AnimationMainChunk			= 0,		
			TransformCountChunk			= 1,	
			FrameCountChunk				= 2,	
			TransformMatrixArrayChunk	= 3,	
			SkinnedAnimationChunk		= 4	
		};
	
	
	static model* load(const char* fileName);

	static void save(model* mdl, const char* fileName);
	
	static animationSet* loadAnimation(const char* fileName);
	
	static void clearModelCache();

	static void removeFromCache(model* mdl);
	
private:

	static model* loadModel(const char* fileName);
	
	static mesh* loadMesh(const char* fileName);

	static void saveModel(model* mdl, FILE* file);

	static void saveMesh(mesh* msh, FILE* file);

	static void saveVertices(mesh* msh, FILE* file);

	static void saveIndices(mesh* msh, FILE* file);
		
	static void saveAnimation(const char* fileName, animationSet* animSet);

	static modelCache* getModelCache(const char* fileName);

	
	
};
