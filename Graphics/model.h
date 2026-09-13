#pragma once

#include "mesh.h"
#include "renderReport.h"

class model : public transformable 
{
public:
	
	std::vector<mesh*> mMeshList;

	
	model();
	
	void addMesh(mesh* m);
	
	mesh* getMesh(int index);

	mesh* getMeshById(int id);
	
	mesh* getMesh(std::string name);

	int getNumberOfMeshes();
	
	void setProgramSource(std::string vertexSource, std::string fragmentSource, int attrCount);

	void setPhysicalDefinition(int physicalDefinition);
	
	int getPhysicalDefinition();

	void createGPUdatas();

	void setTransparent(bool val);

	void setLightingEnable(bool val);
		
	renderReport render(camera* cam, vec3 lightDir, float ambient, vec3 lightColor, int meshIndex = -1);

	renderReport renderOrderedInstances(camera* cam, vec3 lightDir, float ambient, vec3 lightColor);
	
	void renderShadow(camera* cam, vec3 lightDir);

	void update(float deltaTime);

	const char* getModelFileName();

	void setModelFileName(const char* fname);

	int getModelId();

	std::vector<mesh*> getAllMeshes();

	void applytransformToVertices();

	void setStaticFlag(bool val);

	void calculateBounds();

	void setCastShadow(bool val);

	void setReceiveShadow(bool val);

	void setPhyTransform(matrix transform, bool setFlag = true);

	matrix getPhyTransform();

	bool isPhyTransformDirty();

	void clearPhyTransform();

	void releaseTextures();

	void restoreTextures();

	void releaseModel();

	bool isTexturesDirty();

	void recalculateNormals();

private:
	
	const char* mModelFileName;

	int mModelId;

	matrix mPhyTransform;

	bool mPhyTransformDirty;

	bool mTexturesDirty;

	bool mVertexBuffersDirty;

};
