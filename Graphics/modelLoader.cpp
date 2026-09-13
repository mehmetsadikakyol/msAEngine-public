#include "modelLoader.h"
#include "../Util/fileManager.h"

//#define AUTO_LOAD_ANIMATIONS 1

//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
char* getFileNameForModelLoader(const char* fileName)
{

	int strlength = strlen(fileName);

	int lastSlashIndex = 0;
	for (int i = 0; i < strlength; i ++)
	{
		if ( fileName[i] == '\\' || fileName[i] == '/')
		{
			lastSlashIndex = i + 1;
		}
	}

	char* name = new char[strlength - lastSlashIndex + 1];

	for (int i = lastSlashIndex; i <= strlength; i ++)
	{
		name[i - lastSlashIndex] = fileName[i];
	}	


	return name;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
char* getFilePathForModelLoader(const char* fileName)
{


	int strlength = strlen(fileName);

	int lastSlashIndex = 0;
	for (int i = 0; i < strlength; i ++)
	{
		if ( fileName[i] == '\\' || fileName[i] == '/')
		{
			lastSlashIndex = i + 1;
		}
	}

	char* filePath = new char[lastSlashIndex + 1];

	for (int i = 0; i < lastSlashIndex; i ++)
	{
		filePath[i] = fileName[i];
	}
	filePath[lastSlashIndex] = fileName[strlength];

	return filePath;
}

std::vector<modelCache*> gModelCacheList;

//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
modelCache::modelCache()
{
	mDirty = true;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
modelCache* modelLoader::getModelCache(const char* fileName)
{
	for (int i = 0; i < gModelCacheList.size(); i++)
	{
		modelCache* mc = gModelCacheList[i];
		if(mc->mFileName.compare(fileName) == 0)
		{
			return mc;
		}
	}
	return NULL;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void modelLoader::clearModelCache()
{
	gModelCacheList.clear();
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void modelLoader::removeFromCache(model* mdl)
{
	for (int i = 0; i < gModelCacheList.size(); i++)
	{
		modelCache* mc = gModelCacheList[i];
		if(mc->mdl == mdl)
		{
			gModelCacheList.erase(gModelCacheList.begin() + i, gModelCacheList.begin() + i + 1);
			break;
		}
	}
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void modelLoader::save(model* mdl, const char* fileName)
{
	FILE* file = fopen(fileName, "wb");

	int header = MSA3DFILEV_1;

	fwrite(&header, sizeof(int), 1, file);

	// save the model
	saveModel(mdl, file);

	// write animations
	char* path = getFilePathForModelLoader(fileName);

	int num = mdl->getNumberOfAnimations();
	for (int j = 0;j < num;j ++)
	{
		animationSet* animSet = mdl->getAnimation(j);
		int strLength = strlen(animSet->mName.c_str());
		char* animName = new char[512];
		strcpy(animName, path);
		strcat(animName, "animations\\");
		strcat(animName, animSet->mName.c_str());
		saveAnimation(animName, animSet);

	}
	
	fclose(file);
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void modelLoader::saveModel(model* mdl, FILE* file)
{
	int chunk;

	//write model info
	chunk = ModelInfoStartChunk;
	fwrite(&chunk, sizeof(int), 1, file);



	//write model name
	chunk = ModelNameChunk;
	fwrite(&chunk, sizeof(int), 1, file);
	int strLength = strlen(mdl->mName.c_str());
	char* modelName = new char[strLength + 1];
	strcpy(modelName,  mdl->mName.c_str());
	fwrite(&strLength, sizeof(int), 1, file);
	fwrite(modelName, sizeof(char), strlen(modelName), file);


	//write world matrix
	chunk = WorldMatrixChunk;
	fwrite(&chunk, sizeof(int), 1, file);
	for (int l = 0; l < 16; l ++)
	{
		float val = mdl->mTransform.m[l];
		fwrite(&val, sizeof(float), 1, file);
	}

	// write animations
	chunk = AnimationSetChunk;
	fwrite(&chunk, sizeof(int), 1, file);
	int num = mdl->getNumberOfAnimations();
	fwrite(&num, sizeof(int), 1, file);
	for (int j = 0;j < num;j ++)
	{
		animationSet* animSet = mdl->getAnimation(j);

		
		char* animFile = new char[512];
		strcpy(animFile, "assets/animations/");	
		strcat(animFile, animSet->mName.c_str());

		int srtl = strlen(animFile);
		
		fwrite(&srtl, sizeof(int), 1, file);
		fwrite(animFile, sizeof(char), strlen(animFile), file);
	}



	for (unsigned int i = 0; i < mdl->mMeshList.size(); i ++)
	{
		mesh* msh = mdl->mMeshList[i];

		// save the current mesh
		saveMesh(msh, file);
	}


	// end of model info
	chunk = ModelInfoEndChunk;
	fwrite(&chunk, sizeof(int), 1, file);
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void modelLoader::saveMesh(mesh* msh, FILE* file)
{
	int chunk;
	int srtLength;
	bool use;

	//write mesh start
	chunk = MeshStartChunk;
	fwrite(&chunk, sizeof(int), 1, file);

	//write mesh name
	chunk = MeshNameChunk;
	fwrite(&chunk, sizeof(int), 1, file);
	srtLength = strlen(msh->mName.c_str());
	char* meshName = new char[srtLength + 1];
	strcpy(meshName,  msh->mName.c_str());
	fwrite(&srtLength, sizeof(int), 1, file);
	fwrite(meshName, sizeof(char), strlen(meshName), file);

	//write mesh ID
	chunk = MeshIDChunk;
	fwrite(&chunk, sizeof(int), 1, file);
	int ID = msh->getId();
	fwrite(&ID, sizeof(int), 1, file);

	chunk = MeshReferenceIDChunk;
	fwrite(&chunk, sizeof(int), 1, file);
	ID = msh->getReferenceId();
	fwrite(&ID, sizeof(int), 1, file);



	//write world matrix
	chunk = WorldMatrixChunk;
	fwrite(&chunk, sizeof(int), 1, file);
	for (int l = 0; l < 16; l ++)
	{
		float val = msh->mTransform.m[l];
		fwrite(&val, sizeof(float), 1, file);
	}


	//write indexed mesh use
	chunk = IndexedMeshChunk;
	fwrite(&chunk, sizeof(int), 1, file);
	use = msh->mIndexed;
	fwrite(&use, sizeof(bool), 1, file);


	//write skinned mesh
	chunk = UseSkinChunk;
	fwrite(&chunk, sizeof(int), 1, file);
	use = msh->mSkinned;
	fwrite(&use, sizeof(bool), 1, file);

	//write tangent space use 
	chunk = UseTangentSpaceChunk;
	fwrite(&chunk, sizeof(int), 1, file);
	use = msh->mUseTangentSpace;
	fwrite(&use, sizeof(bool), 1, file);

	//write two sided mesh 
	chunk = TwoSidedChunk;
	fwrite(&chunk, sizeof(int), 1, file);
	use = msh->mTwoSided;
	fwrite(&use, sizeof(bool), 1, file);


	//write two sided mesh 
	chunk = TransparentChunk;
	fwrite(&chunk, sizeof(int), 1, file);
	use = msh->mTransparent;
	fwrite(&use, sizeof(bool), 1, file);


	//write phy def
	chunk = PhysicalDefinitionChunk;
	fwrite(&chunk, sizeof(int), 1, file);
	int phy = msh->getPhysicalDefinition();
	fwrite(&phy, sizeof(int), 1, file);

	//write box
	chunk = BoundingBoxChunk;
	fwrite(&chunk, sizeof(int), 1, file);
	
	fwrite(&msh->mBoundingBox.mPosition.x, sizeof(float), 1, file);
	fwrite(&msh->mBoundingBox.mPosition.y, sizeof(float), 1, file);
	fwrite(&msh->mBoundingBox.mPosition.z, sizeof(float), 1, file);

	fwrite(&msh->mBoundingBox.mWidth, sizeof(float), 1, file);
	fwrite(&msh->mBoundingBox.mHeight, sizeof(float), 1, file);
	fwrite(&msh->mBoundingBox.mLength, sizeof(float), 1, file);

	//write sphere
	chunk = BoundingSphereChunk;
	fwrite(&chunk, sizeof(int), 1, file);

	fwrite(&msh->mBoundingSphere.mPosition.x, sizeof(float), 1, file);
	fwrite(&msh->mBoundingSphere.mPosition.y, sizeof(float), 1, file);
	fwrite(&msh->mBoundingSphere.mPosition.z, sizeof(float), 1, file);

	fwrite(&msh->mBoundingSphere.mRadius, sizeof(float), 1, file);
	

	// TODO : save same image only once

	if (1 == 1)
	{

		char* textureName = getFileNameForModelLoader(msh->getTextureName(0).c_str());

		char* imageFile = new char[512];
		strcpy(imageFile, "assets/textures/");	
		strcat(imageFile, textureName);

		chunk = TextureNameChunk;
		fwrite(&chunk, sizeof(int), 1, file);
		srtLength = strlen(imageFile);
		fwrite(&srtLength, sizeof(int), 1, file);
		fwrite(imageFile, sizeof(char), strlen(imageFile), file);


	}






	
	{
		saveVertices(msh, file);

		if(msh->mIndexed || msh->mIndices != NULL)
		{
			saveIndices(msh, file);
		}
	}



	//write mesh end
	chunk = MeshEndChunk;
	fwrite(&chunk, sizeof(int), 1, file);
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void modelLoader::saveIndices(mesh* msh, FILE* file)
{

	int numberOffaces = msh->getNumberOfFaces();
	GLushort* indices = msh->mIndices;

	int chunk = IndexArrayChunk;
	fwrite(&chunk, sizeof(int), 1, file);

	fwrite(&numberOffaces, sizeof(int), 1, file);

	fwrite(indices, sizeof(GLushort), numberOffaces * 3, file);
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void modelLoader::saveVertices(mesh* msh, FILE* file)
{
	int numberOfVertices = msh->getNumberOfVertices();
	GLfloat* vertices = msh->getVertices();

	int chunk = VertexArrayChunk;
	fwrite(&chunk, sizeof(int), 1, file);

	fwrite(&numberOfVertices, sizeof(int), 1, file);

	fwrite(vertices, sizeof(float), numberOfVertices * 8, file);



	if (msh->mSkinned)
	{
		int chunk = BoneArrayChunk;
		fwrite(&chunk, sizeof(int), 1, file);
		fwrite(&numberOfVertices, sizeof(int), 1, file);

		GLfloat* bonei = msh->getBoneIndices();
		GLfloat* bonew = msh->getBoneWeights();

		for (int i = 0; i < numberOfVertices ; i++ )
		{
			for (int j = 0; j < 4; j++)		
			{
				char c = bonei[i * 4 + j];
				fwrite(&c, sizeof(char), 1, file);
			}
			for (int j = 0; j < 4; j++)		
				fwrite(&bonew[i * 4 + j], sizeof(float), 1, file);

		}		
	}

	if (msh->mUseTangentSpace)
	{
		int chunk = TangentArrayChunk;
		fwrite(&chunk, sizeof(int), 1, file);
		fwrite(&numberOfVertices, sizeof(int), 1, file);	
		fwrite(msh->mTangents, sizeof(float), numberOfVertices * 6, file);
	}
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void modelLoader::saveAnimation(const char* fileName, animationSet* animSet)
{
	FILE* file;
	file = fopen(fileName, "wb");

	int chunk;
	int count;

	//write file header
	chunk = ANMFILEV_1;
	fwrite(&chunk, sizeof(int), 1, file);



	//write frameCount
	chunk = FrameCountChunk;
	fwrite(&chunk, sizeof(int), 1, file);
	count = animSet->getNumberOfFrames();
	fwrite(&count, sizeof(int), 1, file);


	//write boneCount
	chunk = TransformCountChunk;
	fwrite(&chunk, sizeof(int), 1, file);
	count = animSet->getNumberOfTransforms();
	fwrite(&count, sizeof(int), 1, file);

	//write bone matrix array
	chunk = TransformMatrixArrayChunk;
	fwrite(&chunk, sizeof(int), 1, file);

	for (int i = 0; i < animSet->getNumberOfFrames(); i ++)
	{
		for (int b = 0; b < animSet->getNumberOfTransforms(); b ++)
		{
			for (int l = 0; l < 16; l++)
			{
				int index = (i * animSet->getNumberOfTransforms() + b) * 16 + l;
				float val = animSet->getTransforms()[index];
				fwrite(&val, sizeof(float), 1, file);
			}
		}
	}





	chunk = SkinnedAnimationChunk;
	fwrite(&chunk, sizeof(int), 1, file);
	bool val = animSet->mSkinned;
	fwrite(&val, sizeof(bool), 1, file);


	fclose(file);
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
model* modelLoader::load(const char* fileName)  
{
	
	model* m = NULL;
		
	modelCache* mc = getModelCache(fileName);

	if (mc != NULL)
	{
		m = mc->mdl;
		//LOGE("model cached : %s", fileName );
	}
	else
	{
		if(fileManager::fileExists(fileName))
		{
			if(fileManager::FileOpen(fileName))
			{
				int header = fileManager::get32le();

				if (header != MSA3DFILEV_1)
				{
					LOGE("Corrupted model file  : %s", fileName );
					return NULL;
				}
				m = loadModel(fileName);

				mc = new modelCache();
				mc->mFileName = fileName;
				mc->mDirty = false;
				mc->mdl = m;
				gModelCacheList.push_back(mc);
				//LOGE("model loaded : %s", fileName );
			}
		}
		else
		{
			LOGE("Could not find model file : %s", fileName );
			return NULL;
		}
	}
	

	// give Ref mesh pointers
	for (int i = 0; i < m->getNumberOfMeshes(); i++)
	{
		if (m->getMesh(i)->getReferenceId() != -1)
		{
			m->getMesh(i)->setReferenceMesh(m->getMeshById(m->getMesh(i)->getReferenceId()));
			m->getMesh(i)->setNumberOfFaces(m->getMeshById(m->getMesh(i)->getReferenceId())->getNumberOfFaces());
			m->getMesh(i)->setNumberOfVertices(m->getMeshById(m->getMesh(i)->getReferenceId())->getNumberOfVertices());
		}
	}
	return m;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
model* modelLoader::loadModel(const char* fileName)
{


	std::vector<std::string> animationsToLoad;
	model* mod = new model();

	mod->setModelFileName(fileName);

	int chunk = fileManager::get32le();

	if (chunk != ModelInfoStartChunk)
	{
		return NULL;
	}

	while (chunk != ModelInfoEndChunk) //Loop to scan the whole file 
	{

		chunk = fileManager::get32le();

		switch (chunk)
		{

		case AnimationSetChunk:
			{
				int num = fileManager::get32le();

				for (int j = 0; j < num; j ++)
				{
					int size = fileManager::get32le();

					std::string name;
				

					for(int i = 0; i < size; i++)
					{
						char c = fileManager::get8();				
						name += c;						
					}
					
					animationsToLoad.push_back(name);
				
					
				}
				
			}
			break;



		case ModelNameChunk:	
			{
				int size = fileManager::get32le();

				std::string name;

				for(int i = 0; i < size; i++)
				{
					char c = fileManager::get8();						
					name += c;									
				}


				mod->mName = name;
			}
			break;
		case MeshStartChunk:
			{
				mesh* me = loadMesh(fileName);
				mod->addMesh(me);
			}

			break;




		case WorldMatrixChunk:	
			{
				matrix transform;
				for (int i = 0; i < 16; i ++)
				{
					float val = fileManager::getFloatle();
					transform.m[i] = val;
				}
				mod->mTransform = transform;
			}			
			break;
		};
	}

	fileManager::deleteFileBuffer();
	fileManager::setFile(NULL);
	
#ifdef	AUTO_LOAD_ANIMATIONS
	for (int i = 0; i < animationsToLoad.size(); i++)
	{
		
		animationSet* animSet = loadAnimation(animationsToLoad[i].c_str());
		mod->addAnimation(animSet);
		//model->setActiveAnimation(0);	
	}
	
#endif	
	
	return mod;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
animationSet* modelLoader::loadAnimation(const char* fileName)
{

	if(fileManager::fileExists(fileName))
	{
		if(fileManager::FileOpen(fileName))
		{
			int header = fileManager::get32le();

			if (header != ANMFILEV_1)
			{
				LOGE("Corrupted animation file  : %s", fileName );
				return NULL;
			}
		}
		else
		{
			LOGE("Could not open animation file : %s", fileName );
			return NULL;		
		}
	}
	else
	{
		LOGE("Could not find animation file : %s", fileName );
		return NULL;
	}



	animationSet* animSet = new animationSet();
	animSet->mName = fileName;

	float* transforms;
	int frCount;
	int trCount;
	bool val;

	while (!fileManager::isEof()) //Loop to scan the whole file 
	{
		int chunk;

		chunk = fileManager::get32le();

		switch (chunk)
		{

		case FrameCountChunk:
			frCount = fileManager::get32le();
			animSet->setNumberOfFrames(frCount);

			break;


		case TransformCountChunk:
			trCount = fileManager::get32le();
	
							
			animSet->setNumberOfTransforms(trCount);
			
			break;



		case SkinnedAnimationChunk:
			
				val = fileManager::getBool();				
				animSet->mSkinned = val;
			

			break;

		case TransformMatrixArrayChunk:

			transforms = new float[animSet->getNumberOfFrames() * animSet->getNumberOfTransforms() * 16];
			
			int offset = 0;
			
			for (int i = 0; i < animSet->getNumberOfFrames(); i ++)
			{
				for (int b = 0; b < animSet->getNumberOfTransforms() + offset; b ++)
				{
					for (int l = 0; l < 16; l++)
					{
						int index2 = b;
						int index = (i * animSet->getNumberOfTransforms() + index2) * 16 + l;
						
							
						float val = fileManager::getFloatle();
						transforms[index] = val;							
					}

				}
			}
			animSet->setTransforms(transforms);

			break;
		};

	};

	return animSet;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
mesh* modelLoader::loadMesh(const char*  fileName)
{
	mesh* me = new mesh();


	int chunk = -1;


	
	while (chunk != MeshEndChunk) //Loop to scan the whole file 
	{
		chunk = fileManager::get32le();

		switch (chunk)
		{


		case MeshNameChunk:	
			{
				int size = fileManager::get32le();

				std::string name;

				for(int i = 0; i < size; i++)
				{
					char c = fileManager::get8();						
					name += c;						
				}
				me->mName = name;
			}
			break;



		case UseSkinChunk:	
			{
				bool use =  fileManager::getBool();					
				me->mSkinned = use;
			}
			break;

		case TwoSidedChunk:	
			{
				bool use =  fileManager::getBool();					
				me->mTwoSided = use;
			}
			break;

		case TransparentChunk:	
			{
				bool use =  fileManager::getBool();						
				me->mTransparent = use;
			}
			break;

		case UseTangentSpaceChunk:	
			{
				bool use =  fileManager::getBool();						
				me->mUseTangentSpace = use;
			}
			break;
			

		case IndexedMeshChunk:
			{
				bool use =  fileManager::getBool();					
				me->mIndexed = use;
			}
			break;


		case MeshIDChunk:	
			{
				int id = fileManager::get32le();				
				me->setId(id);
			}
			break;

		case MeshReferenceIDChunk:	
			{
				int id = fileManager::get32le();				
				me->setReferenceId(id);
			}
			break;

			

		case PhysicalDefinitionChunk:	
			{
				int def = fileManager::get32le();				
				me->setPhysicalDefinition(def);
			}
			break;

		case BoundingBoxChunk:	
			{
				me->mBoundingBox.mPosition.x  = fileManager::getFloatle();
				me->mBoundingBox.mPosition.y  = fileManager::getFloatle();
				me->mBoundingBox.mPosition.z  = fileManager::getFloatle();

				me->mBoundingBox.mWidth  = fileManager::getFloatle();
				me->mBoundingBox.mHeight  = fileManager::getFloatle();
				me->mBoundingBox.mLength  = fileManager::getFloatle();

				//me.getBoundingBox().setPoints();
			}
			break;

		case BoundingSphereChunk:	
			{
				me->mBoundingSphere.mPosition.x  = fileManager::getFloatle();
				me->mBoundingSphere.mPosition.y  = fileManager::getFloatle();
				me->mBoundingSphere.mPosition.z  = fileManager::getFloatle();

				me->mBoundingSphere.mRadius  = fileManager::getFloatle();

			}
			break;

		case WorldMatrixChunk:	
			{
				matrix transform;
				for (int i = 0; i < 16; i ++)
				{
					float val = fileManager::getFloatle();
					transform.m[i] = val;
				}
				me->mTransform = transform;

			}			
			break;
  
 

		case IndexArrayChunk:
			{
				{
                int size = fileManager::get32le();
				me->setNumberOfFaces(size);
				if (size != 0)
				{
					

					GLushort* indices = new GLushort[size *3];

					fileManager::getnle(indices, size * 3 * 2);
					
					me->mIndices = indices;



				}
			}
			break;
			}
			break;

	


		case VertexArrayChunk:
			{				
				int size = fileManager::get32le();	
				me->setNumberOfVertices(size);
				if (size != 0)
				{
				
					GLfloat* vertices = new GLfloat[size * 8];

					fileManager::getnle(vertices, size * 8 * 4);
					me->mVertices = vertices;

				}
			}
			break;

		case TangentArrayChunk:
			{				
				int size = fileManager::get32le();	
				
				if (size != 0)
				{				
					GLfloat* tangents = new GLfloat[size * 6];
					me->mTangentVertices = new GLfloat[size * 14];

					for (int i = 0; i < size ; i++ )
					{
						for (int j = 0; j < 8 ; j++ )
							me->mTangentVertices[i * 14 + j] = me->mVertices[i * 8 + j];

						for (int j = 0; j < 6 ; j++ )
						{
							float val =  fileManager::getFloatle();
							tangents[i * 6 + j] = val;
							me->mTangentVertices[i * 14 + 8 + j] = val;							
						}			
					}
	
					me->mTangents = tangents;

				}

									

			}
			break;



		case BoneArrayChunk:
			{
	
				int size = fileManager::get32le();
					
				if (size != 0)
				{
					GLfloat* boneIndices = new GLfloat[size * 4];
					GLfloat* boneWeights = new GLfloat[size * 4];

					me->mSkinnedVertices = new GLfloat[size * 16];
					for (int i = 0; i < size ; i++ )
					{
						for (int j = 0; j < 8 ; j++ )
							me->mSkinnedVertices[i * 16 + j] = me->mVertices[i * 8 + j];

						for (int j = 0; j < 4 ; j++ )
						{
							int index = fileManager::get8();
							boneIndices[i * 4 + j] = index;
							me->mSkinnedVertices[i * 16 + 8 + j] = index;
							
						}
						for (int j = 0; j < 4 ; j++ )
						{
							boneWeights[i * 4 + j] = fileManager::getFloatle();
							me->mSkinnedVertices[i * 16 + 8 + 4 + j] = boneWeights[i * 4 + j];
						}
					}
					me->setBoneWeights(boneWeights);
					me->setBoneIndices(boneIndices);
				}

			}
			break;



		case TextureNameChunk:
			{
				int size = fileManager::get32le();

				std::string name;

				for(int i = 0; i < size; i++)
				{
					char c = fileManager::get8();	
					name += c;						
				}
				me->setTextureName(0,name);


			}
			break;


		};

	};

	return me;
}
	
