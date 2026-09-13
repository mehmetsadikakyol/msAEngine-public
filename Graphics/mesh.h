#pragma once

#include "drawable.h"
#include "camera.h"

#include "../Util/glUtil.h"



enum {
		NonePhysicalMesh			= 0,
		TrianglePhysicalMesh		= 1,
		BoxPhysicalMesh				= 2,
		SpherePhysicalMesh			= 3,
		ConvexPhysicalMesh			= 4
	};

class mesh : public drawable, public transformable
{


private:
	int mPhysicalDefinition;
	matrix mMVPMatrix;

	bool mProgramActivated;

	int mReferenceId;

	bool mStatic;

	mesh* mReferenceMesh;
public:

	mesh();
	
	virtual ~mesh();


	void setReferenceMesh(mesh* m);

	mesh* getReferenceMesh();

	void setReferenceId(int id);

	int getReferenceId();
	
	void createGPUdatas();
	
	void setProgramObject(program* pr) ;

	void update(float deltaTime);
	
	void activateProgram();
	
	void setupRender(camera* cam, vec3 lightDir, float ambient, vec3 lightColor);

	void render(camera* cam, vec3 lightDir, float ambient, vec3 lightColor);

	void renderInstanced(camera* cam, vec3 lightDir, float ambient, vec3 lightColor, std::vector<matrix> mats);

	void clearRenderState();
	
	void renderShadow(camera* cam, vec3 lightDirp);

	int getPhysicalDefinition();

	void setPhysicalDefinition(int physicalDefinition);
	
	vec3 getPositionOfVertex(int vertIndex);
	
	void applytransformToVertices();

	void setStaticFlag(bool val);

	bool getStaticFlag();

	void releaseTextures();

	void restoreTextures();

	void releaseVertexBuffers();

	void releaseVertices();

	bool mProgramChanged;

	int mTextureCount;

	bool mTextureOverrided[MAX_TEXTURE_COUNT];

	void deactivateTexture(int channel, bool cubeMap = false);

	void activateTexture(int channel, GLuint textureId, bool cubeMap = false);

    GLint mLightDirUniform;
	
	GLint mAmbientUniform;

	GLint mLightColorUniform;

	GLuint mVertexBufferObject;

	GLuint mIndexBufferObject;

	void recalculateNormals();

};
