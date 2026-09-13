#include "model.h"



int gModelIdCounter = 1;

//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
model::model() 
{
	mModelId = gModelIdCounter;
	gModelIdCounter ++;
	mPhyTransformDirty = true;
	mTexturesDirty = true;
	mVertexBuffersDirty = true;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void model::releaseModel()
{
	for (int i = 0; i < getNumberOfMeshes(); i++)
	{
		if (!mTexturesDirty)
			getMesh(i)->releaseTextures();
		if (!mVertexBuffersDirty)
			getMesh(i)->releaseVertexBuffers();
		getMesh(i)->releaseVertices();
	}
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void model::releaseTextures()
{
	for (int i = 0; i < getNumberOfMeshes(); i++)
	{
		getMesh(i)->releaseTextures();
	}
	mTexturesDirty = true;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void model::setProgramSource(std::string vertexSource, std::string fragmentSource, int attrCount)
{
	for (int i = 0; i < getNumberOfMeshes(); i++)
	{
		getMesh(i)->setProgramSource(vertexSource, fragmentSource, attrCount);
	}
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
mesh* model::getMeshById(int id)
{
	for (int i = 0; i < getNumberOfMeshes(); i++)
	{
		if (getMesh(i)->getId() == id)
			return getMesh(i);
	}
	return NULL;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void model::restoreTextures()
{
	for (int i = 0; i < getNumberOfMeshes(); i++)
	{
		getMesh(i)->restoreTextures();
	}
	mTexturesDirty = false;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void model::recalculateNormals()
{
	for (int i = 0; i < getNumberOfMeshes(); i++)
	{
		getMesh(i)->recalculateNormals();
	}
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
bool model::isTexturesDirty()
{
	return mTexturesDirty;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void model::addMesh(mesh* m)
{
	mMeshList.push_back(m);
	m->setParent(this);
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
mesh* model::getMesh(int index)
{
	return mMeshList[index];
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
mesh* model::getMesh(std::string name)
{
	for (int i = 0; i < getNumberOfMeshes(); i++)
	{
		if (getMesh(i)->mName.compare(name) == 0)
			return getMesh(i);

	}
	return NULL;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
std::vector<mesh*> model::getAllMeshes()
{
	return mMeshList;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
int model::getNumberOfMeshes()
{
	return mMeshList.size();
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void model::setTransparent(bool val)
{
	for (int i = 0; i < getNumberOfMeshes(); i++)
	{
		getMesh(i)->mTransparent = val;
	}
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void model::setLightingEnable(bool val)
{
	for (int i = 0; i < getNumberOfMeshes(); i++)
	{
		getMesh(i)->mLightingEnable = val;
	}
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void model::setPhysicalDefinition(int physicalDefinition)
{
	for (int i = 0; i < getNumberOfMeshes(); i++)
	{
		getMesh(i)->setPhysicalDefinition(physicalDefinition);
	}
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
int model::getPhysicalDefinition()
{
	if (getNumberOfMeshes() > 0)
	{
		return getMesh(0)->getPhysicalDefinition();
	}
	return NonePhysicalMesh;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void model::setStaticFlag(bool val)
{
	for (int i = 0; i < getNumberOfMeshes(); i++)
	{
		getMesh(i)->setStaticFlag(val);
	}
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void model::createGPUdatas()
{	
	for (int i = 0; i < getNumberOfMeshes(); i++)
	{
		getMesh(i)->createGPUdatas();
	}
	mTexturesDirty = false;
	mVertexBuffersDirty = false;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void model::renderShadow(camera* cam, vec3 lightDir)
{
	for (int i = 0; i < getNumberOfMeshes(); i++)
	{
		/*bool culled = false;
		box bbox = getMesh(i)->mBoundingBox;
		bbox.mWidth *= 2.5f;
		bbox.mHeight *= 2.5f;
		bbox.mLength *= 2.5f;
		if (getMesh(i)->getStaticFlag())
		{
			if (!cam->isInView(bbox))
				culled = true;
		}
		else
		{
			if (!cam->isInView(bbox, getMesh(i)->getGlobalTransform()))
				culled = true;
		}

		if (mCullDisabled || !culled)*/
		{
			getMesh(i)->renderShadow(cam, lightDir);

		}
	}
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
renderReport model::renderOrderedInstances(camera* cam, vec3 lightDir, float ambient, vec3 lightColor)
{
	renderReport report;


	std::vector< std::pair <mesh*, std::vector<matrix> > > instances;

	for (int i = 0; i < getNumberOfMeshes(); i++)
	{
		bool culled = false;
		if (getMesh(i)->getStaticFlag())
		{
			if (!cam->isInView(getMesh(i)->mBoundingBox))
				culled = true;
		}
		else
		{
			if (!cam->isInView(getMesh(i)->mBoundingBox, getMesh(i)->getGlobalTransform()))
				culled = true;
		}

		if (mCullDisabled || !culled)
		{
			if (getMesh(i)->getReferenceMesh() != NULL)
			{
				int instanceIndex = -1;
				for (int  j = 0;  j < instances.size();  j++)
				{
					if (instances[j].first == getMesh(i)->getReferenceMesh())
					{
						instanceIndex = j;
						break;
					}
				}

				if (instanceIndex >= 0)
					instances[instanceIndex].second.push_back(getMesh(i)->getGlobalTransform());
				else
				{
					std::vector<matrix> firstmat;
					firstmat.push_back(getMesh(i)->getGlobalTransform());
					instances.push_back(std::pair<mesh*, std::vector<matrix> >(getMesh(i)->getReferenceMesh(), firstmat));
				}

			}
			else
			{
				// open if you have complex model
				//getMesh(i)->render(cam, lightDir, ambient, lightColor);
			}
			report.mMeshCount ++;
			if (getMesh(i)->mIndexed)
				report.mTriangleCount += getMesh(i)->getNumberOfFaces();
			else
				report.mTriangleCount += getMesh(i)->getNumberOfVertices() / 3;
		}

	}
	//render instances
	for (int  j = 0;  j < instances.size();  j++)
	{			
		vec3 poscam = cam->mPosition;

		int size = instances[j].second.size();
		for (int i = 0; i < size - 1; i++)
		{

			for (int k = i + 1; k < size; k++)
			{
				vec3 posi(instances[j].second[i].m[12], instances[j].second[i].m[13], instances[j].second[i].m[14]);
				vec3 posk(instances[j].second[k].m[12], instances[j].second[k].m[13], instances[j].second[k].m[14]);

				float disti = (poscam - posi).length();
				float distk = (poscam - posk).length();

				if (disti < distk)
				{
					matrix temp = instances[j].second[i];
					instances[j].second[i] = instances[j].second[k];
					instances[j].second[k] = temp;
				}
				
			}

		}

		instances[j].first->renderInstanced(cam, lightDir, ambient, lightColor, instances[j].second);
	}



	addReport(report);
	return report;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
renderReport model::render(camera* cam, vec3 lightDir, float ambient, vec3 lightColor, int meshIndex)
{
	renderReport report;

	if (meshIndex < 0)
	{
		std::vector< std::pair <mesh*, std::vector<matrix> > > instances;

		for (int i = 0; i < getNumberOfMeshes(); i++)
		{
			bool culled = false;
			if (getMesh(i)->getStaticFlag())
			{
				if (!cam->isInView(getMesh(i)->mBoundingBox))
					culled = true;
			}
			else
			{
				if (!cam->isInView(getMesh(i)->mBoundingBox, getMesh(i)->getGlobalTransform()))
					culled = true;
			}
			
			if (mCullDisabled || !culled)
			{
				if (getMesh(i)->getReferenceMesh() != NULL)
				{
					int instanceIndex = -1;
					for (int  j = 0;  j < instances.size();  j++)
					{
						if (instances[j].first == getMesh(i)->getReferenceMesh())
						{
							instanceIndex = j;
							break;
						}
					}

					if (instanceIndex >= 0)
						instances[instanceIndex].second.push_back(getMesh(i)->getGlobalTransform());
					else
					{
						std::vector<matrix> firstmat;
						firstmat.push_back(getMesh(i)->getGlobalTransform());
						instances.push_back(std::pair<mesh*, std::vector<matrix> >(getMesh(i)->getReferenceMesh(), firstmat));
					}

				}
				else
				{
					getMesh(i)->render(cam, lightDir, ambient, lightColor);
				}
				report.mMeshCount ++;
				if (getMesh(i)->mIndexed)
					report.mTriangleCount += getMesh(i)->getNumberOfFaces();
				else
					report.mTriangleCount += getMesh(i)->getNumberOfVertices() / 3;
			}

		}
		//render instances
		for (int  j = 0;  j < instances.size();  j++)
		{			
			instances[j].first->renderInstanced(cam, lightDir, ambient, lightColor, instances[j].second);
		}

	}
	else
	{
		bool culled = false;
		if (getMesh(meshIndex)->getStaticFlag())
		{
			if (!cam->isInView(getMesh(meshIndex)->mBoundingBox))
				culled = true;
		}
		else
		{
			if (!cam->isInView(getMesh(meshIndex)->mBoundingBox, getMesh(meshIndex)->getGlobalTransform()))
				culled = true;
		}

		if (mCullDisabled || !culled)
		{
			getMesh(meshIndex)->render(cam, lightDir, ambient, lightColor);
			report.mMeshCount ++;
			if (getMesh(meshIndex)->mIndexed)
				report.mTriangleCount += getMesh(meshIndex)->getNumberOfFaces();
			else
				report.mTriangleCount += getMesh(meshIndex)->getNumberOfVertices() / 3;
		}
	}
	addReport(report);
	return report;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void model::setCastShadow(bool val)
{
	mCastShadow = val;
	for (int i = 0; i < getNumberOfMeshes(); i++)
	{
		getMesh(i)->mCastShadow = val;
	}
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void model::setReceiveShadow(bool val)
{
	mReceiveShadow = val;
	for (int i = 0; i < getNumberOfMeshes(); i++)
	{
		getMesh(i)->mReceiveShadow = val;
	}
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void model::calculateBounds()
{
	float maxX, maxY, maxZ, minX, minY, minZ;
	maxX = maxY = maxZ = -10000000.0f;
	minX = minY = minZ = 10000000.0f;

	for (int i = 0; i < mMeshList.size(); i++)
	{
		mesh* msh = mMeshList[i];



		for (int i = 0; i < 2; i++)
			for (int j = 0; j < 2; j++)
				for (int k = 0; k < 2; k++)
				{
					vec3 point;
					point.x = msh->mBoundingBox.mPosition.x - (msh->mBoundingBox.mWidth / 2.0f);
					if(i == 1)
						point.x += (msh->mBoundingBox.mWidth);

					point.y = msh->mBoundingBox.mPosition.y - (msh->mBoundingBox.mHeight / 2.0f);
					if(j == 1)
						point.y += (msh->mBoundingBox.mHeight);

					point.z = msh->mBoundingBox.mPosition.z - (msh->mBoundingBox.mLength / 2.0f);
					if(k == 1)
						point.z += (msh->mBoundingBox.mLength);


					point = mathUtil::transformVec3(point, msh->getTransform());

					if (point.x > maxX) maxX = point.x;
					if (point.x < minX) minX = point.x;
					if (point.y > maxY) maxY = point.y;
					if (point.y < minY) minY = point.y;
					if (point.z > maxZ) maxZ = point.z;
					if (point.z < minZ) minZ = point.z;
				}

	}
	mBoundingBox.mPosition.x = (maxX + minX) / 2.0f;
	mBoundingBox.mPosition.y = (maxY + minY) / 2.0f;
	mBoundingBox.mPosition.z = (maxZ + minZ) / 2.0f;

	mBoundingBox.mWidth =  (maxX - minX);
	mBoundingBox.mHeight = (maxY - minY);
	mBoundingBox.mLength = (maxZ - minZ);
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void model::update(float deltaTime) 
{

	if (getCustomUpdateEnable() /*&& mCustomUpdate != NULL*/)
	{
		//mCustomUpdate.call();
	}
	for (int i = 0; i < mMeshList.size(); i++)
	{
		mMeshList[i]->update(deltaTime);
	}
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
const char* model::getModelFileName()
{
	return mModelFileName;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void model::setModelFileName(const char* fname)
{
	mModelFileName = fname;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
int model::getModelId()
{
	return mModelId;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void model::applytransformToVertices()
{
	for (int i = 0; i < mMeshList.size(); i++)
	{
		mMeshList[i]->applytransformToVertices();
	}

	mTransform.makeIdentity();
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void model::setPhyTransform(matrix transform, bool setFlag)
{
	mPhyTransform = transform;
	if (setFlag)
		mPhyTransformDirty = true;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
matrix model::getPhyTransform()
{
	return mPhyTransform;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
bool model::isPhyTransformDirty()
{
	return mPhyTransformDirty;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void model::clearPhyTransform()
{
	mPhyTransformDirty = false;
}

