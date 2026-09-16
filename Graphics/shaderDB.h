#pragma once

#include "../Util/definitions.h"

#ifdef IS_IOS
#include <OpenGLES/ES2/gl.h>
#include <OpenGLES/ES2/glext.h>
#endif

#ifdef IS_ANDROID
#include <GLES2/gl2.h>
#include <GLES2/gl2ext.h>
#endif


#ifdef IS_PC
#define GL_GLEXT_PROTOTYPES 1
#include <windows.h>

#include <gl/glew.h>
#include <gl/gl.h>
#include <gl/GLU.h>

#endif

#include <vector>
#include "program.h"
#include "../Util/glUtil.h"




namespace shaders
{


	// General vertex shaders
	// OK
	static const char mVertexShader[] =	
		"uniform mat4 uMVPMatrix;\n"   
		"uniform mat4 uMMatrix;\n"
		"uniform vec3 uLightDir;\n"
		"uniform float uAmbient;\n"
		"attribute vec4 aPosition;\n"   
		"attribute vec3 aNormal;\n"
		"attribute vec2 aTextureCoord;\n"   
		"varying vec2 vTextureCoord;\n"   
		"varying float vDiffuse;\n"  
		"void main() {\n" 
		"  gl_Position = uMVPMatrix * aPosition;\n"  
		"  vTextureCoord = aTextureCoord;\n"
		"  vec4 normal = vec4(aNormal.x, aNormal.y, aNormal.z, 0.0); \n"
		"  normal = normalize(uMMatrix * normal);\n"
		"  vDiffuse = min(1.0, max(dot(normal.xyz, -uLightDir), 0.0) + uAmbient);\n"
		"}\n"; 

		static const char mVertexShaderDoubleLight[] =	
		"uniform mat4 uMVPMatrix;\n"   
		"uniform mat4 uMMatrix;\n"
		"uniform vec3 uLightDir;\n"
		"uniform float uAmbient;\n"
		"attribute vec4 aPosition;\n"   
		"attribute vec3 aNormal;\n"
		"attribute vec2 aTextureCoord;\n"   
		"varying vec2 vTextureCoord;\n"   
		"varying float vDiffuse;\n"  
		"void main() {\n" 
		"  gl_Position = uMVPMatrix * aPosition;\n"  
		"  vTextureCoord = aTextureCoord;\n"
		"  vec4 normal = vec4(aNormal.x, aNormal.y, aNormal.z, 0.0); \n"
		"  normal = normalize(uMMatrix * normal);\n"
		"  vDiffuse = min(1.0, max(dot(normal.xyz, uLightDir), 0.0) * 0.5 + max(dot(normal.xyz, -uLightDir), 0.0) + uAmbient);\n"
		"}\n"; 

	
		static const char mVertexShaderDetailMap[] =	
		"uniform mat4 uMVPMatrix;\n"   
		"uniform mat4 uMMatrix;\n"
		"uniform vec3 uLightDir;\n"
		"uniform float uAmbient;\n"
		"attribute vec4 aPosition;\n"   
		"attribute vec3 aNormal;\n"
		"attribute vec2 aTextureCoord;\n"   
		"varying vec2 vTextureCoord;\n"
		"varying vec2 vTextureCoord2;\n"
		"varying float vDiffuse;\n"  
		"void main() {\n" 
		"  gl_Position = uMVPMatrix * aPosition;\n"  
		"  vTextureCoord = aTextureCoord;\n"
		"  vTextureCoord2 = vec2(aPosition.x * 0.2, aPosition.z * 0.2);\n"
		"  vec4 normal = vec4(aNormal.x, aNormal.y, aNormal.z, 0.0); \n"
		"  normal = normalize(uMMatrix * normal);\n"
		"  vDiffuse = min(1.0, max(dot(normal.xyz, -uLightDir), 0.0) + uAmbient);\n"
		"}\n"; 


	static const char mVertexShaderDetailMapReceiveShadow[] =	
		"uniform mat4 uMVPMatrix;\n"
		"uniform mat4 uLVPMatrix;\n"
		"uniform mat4 uMMatrix;\n"
		"uniform vec3 uLightDir;\n"
		"uniform float uAmbient;\n"
		"attribute vec4 aPosition;\n"   
		"attribute vec3 aNormal;\n"
		"attribute vec2 aTextureCoord;\n"   
		"varying vec2 vTextureCoord;\n"
		"varying vec2 vTextureCoord2;\n"
		"varying float vDiffuse;\n"  
		"varying vec4 vShadowTexCoord;\n"
        "varying float vAmbient;\n"
		"void main() {\n" 
		"	const mat4 biasMat = mat4(0.5, 0.0, 0.0, 0.0,\n"
		"	0.0, 0.5, 0.0, 0.0,\n"
		"	0.0, 0.0, 1.0, 0.0,\n"
		"	0.5, 0.5, 0.0, 1.0);\n"
		"	vShadowTexCoord = uLVPMatrix * uMMatrix * aPosition;\n"
		"	vShadowTexCoord = biasMat * vShadowTexCoord;\n"
		"  gl_Position = uMVPMatrix * aPosition;\n"  
		"  vTextureCoord = aTextureCoord;\n"
		"  vTextureCoord2 = vec2(aPosition.x * 0.2, aPosition.z * 0.2);\n"
		"  vec4 normal = vec4(aNormal.x, aNormal.y, aNormal.z, 0.0); \n"
		"  normal = normalize(uMMatrix * normal);\n"
		"  vDiffuse = min(1.0, max(dot(normal.xyz, -uLightDir), 0.0) + uAmbient);\n"
	    "  vAmbient = uAmbient;\n"
		"}\n"; 




	static const char mVertexShaderNoLight[] =
		"uniform mat4 uMVPMatrix;\n"
		"attribute vec4 aPosition;\n"
		"attribute vec2 aTextureCoord;\n"
		"varying vec2 vTextureCoord;\n"
		"void main() {\n"
		"  gl_Position = uMVPMatrix * aPosition;\n"
		"  vTextureCoord = aTextureCoord;\n"
		"}\n";

	static const char mVertexShaderLightMapCoords[] =	
		"uniform mat4 uMVPMatrix;\n"   
		"uniform mat4 uMMatrix;\n"
		"uniform vec3 uLightDir;\n"
		"uniform vec4 uLightMapCoords;\n"
		"uniform float uAmbient;\n"
		"attribute vec4 aPosition;\n"   
		"attribute vec3 aNormal;\n"
		"attribute vec2 aTextureCoord;\n"   
		"varying vec2 vTextureCoord;\n"
		"varying vec2 vLightMapCoord;\n"
		"varying float vDiffuse;\n"
		"varying float vAmbient;\n"
		"void main() {\n" 
		"  gl_Position = uMVPMatrix * aPosition;\n"  
		"  vTextureCoord = aTextureCoord;\n"
		"  vec4 normal = vec4(aNormal.x, aNormal.y, aNormal.z, 0.0); \n"
		"  normal = normalize(uMMatrix * normal);\n"
		"  vDiffuse = min(1.0, max(dot(normal.xyz, -uLightDir), 0.0));\n"
		"  vAmbient = uAmbient;\n"
		"  vLightMapCoord.x = (aPosition.x - uLightMapCoords.x) / uLightMapCoords.z;\n"
		"  vLightMapCoord.y = 1.0 - (aPosition.z - uLightMapCoords.y) / uLightMapCoords.w;\n"
		"}\n"; 





	static const char mVertexShaderDynamicVertex[] =
		"uniform mat4 uMVPMatrix;\n"
		"uniform vec4 uPoints[4];\n"
		"attribute vec4 aPosition;\n"
		"attribute vec2 aTextureCoord;\n"
		"varying vec2 vTextureCoord;\n"
		"void main() {\n"
		"  gl_Position = uMVPMatrix * uPoints[int(aPosition.x)];\n"
		"  vTextureCoord = aTextureCoord;\n"
		"}\n";


	static const char mVertexShaderBillboard[] =
		"uniform mat4 uMVPMatrix;\n"
		"uniform mat4 uIVRMatrix;\n"
		"uniform vec3 uPos;\n"
		"uniform vec2 uScale;\n"
		"uniform float uRot;\n"
		"attribute vec4 aPosition;\n"
		//"attribute vec3 aNormal;\n"
		"attribute vec2 aTextureCoord;\n"
		"varying vec2 vTextureCoord;\n"
		"void main() {\n"
		"  vec4 pos = vec4(uPos.xyz, 1.0);\n"
		"  vec4 spos = aPosition;\n"
		"  spos.xy *= uScale.xy;\n"
		"  vec4 rpos = spos;\n"
		"  rpos.x = cos(uRot) * spos.x + sin(uRot) * spos.y;\n"
		"  rpos.y = cos(uRot) * spos.y - sin(uRot) * spos.x;\n"
		"  pos += uIVRMatrix * rpos;\n"
		"  gl_Position = uMVPMatrix * vec4(pos.xyz, 1.0);\n"
		"  vTextureCoord = aTextureCoord;\n"
		"}\n";

	static const char mVertexShaderReceiveShadow[] =
		"uniform mat4 uMVPMatrix;\n"
		"uniform mat4 uLVPMatrix;\n"
		"uniform mat4 uMMatrix;\n"
		"uniform vec3 uLightDir;\n"
		"uniform float uAmbient;\n"
		"attribute vec4 aPosition;\n"
		"attribute vec3 aNormal;\n"
		"attribute vec2 aTextureCoord;\n"
		"varying vec2 vTextureCoord;\n"
		"varying float vDiffuse;\n"
		"varying vec4 vShadowTexCoord;\n"
        "varying float vAmbient;\n"
		"void main() {\n"
		"	const mat4 biasMat = mat4(0.5, 0.0, 0.0, 0.0,\n"
		"	0.0, 0.5, 0.0, 0.0,\n"
		"	0.0, 0.0, 1.0, 0.0,\n"
		"	0.5, 0.5, 0.0, 1.0);\n"
		"	vShadowTexCoord = uLVPMatrix * uMMatrix * aPosition;\n"
		"	vShadowTexCoord = biasMat * vShadowTexCoord;\n"
		"  gl_Position = uMVPMatrix * aPosition;\n"
		"  vTextureCoord = aTextureCoord;\n"
        "  vAmbient = uAmbient;\n"
		"  vec4 normal = vec4(aNormal.x, aNormal.y, aNormal.z, 0.0); \n"
		"  normal = normalize(uMMatrix * normal);\n"
		"  vDiffuse = min(1.0, max(dot(normal.xyz, -uLightDir), 0.0) + uAmbient);\n"
		"}\n";

				


		static const char mVertexShaderDoubleLightReceiveShadow[] =
		"uniform mat4 uMVPMatrix;\n"
		"uniform mat4 uLVPMatrix;\n"
		"uniform mat4 uMMatrix;\n"
		"uniform vec3 uEyePos;\n"
		"attribute vec4 aPosition;\n"
		"attribute vec3 aNormal;\n"
		"attribute vec2 aTextureCoord;\n"
		"attribute vec3 aTangent;\n"
		"attribute vec3 aBiNormal;\n"
		"varying vec2 vTextureCoord;\n"
		"varying vec4 vShadowTexCoord;\n"
		"varying mat3 vTanMatrix;\n"
		"varying vec3 vEyeVector;\n"
		"void main() {\n"
		"	vTanMatrix= mat3(aTangent.x, aTangent.y, aTangent.z,\n"
		"	aBiNormal.x, aBiNormal.y, aBiNormal.z,\n"
		"	aNormal.x, aNormal.y, aNormal.z);\n"
		"	const mat4 biasMat = mat4(0.5, 0.0, 0.0, 0.0,\n"
		"	0.0, 0.5, 0.0, 0.0,\n"
		"	0.0, 0.0, 1.0, 0.0,\n"
		"	0.5, 0.5, 0.0, 1.0);\n"
		"	vShadowTexCoord = uLVPMatrix * uMMatrix * aPosition;\n"
		"	vShadowTexCoord = biasMat * vShadowTexCoord;\n"
		"  gl_Position = uMVPMatrix * aPosition;\n"
		"  vTextureCoord = aTextureCoord;\n"
		"  vec4 pos = uMMatrix * aPosition;\n"
		"  vEyeVector = normalize( vec3(pos.x - uEyePos.x, pos.y - uEyePos.y, pos.z - uEyePos.z) );\n"
		"}\n";

	static const char mVertexShaderCastShadow[] =
		"uniform mat4 uMVPMatrix;\n"
		"attribute vec4 aPosition;\n"
		"void main() {\n"
		"  gl_Position = uMVPMatrix * aPosition;\n"
		"}\n";
		
	static const char mVertexShaderSkyBox[] =	
		"uniform mat4 uMVPMatrix;\n"   
		"attribute vec4 aPosition;\n"   
		"varying vec3 vTextureCoord;\n"   
		"void main() {\n"
		"  vec4 pos = uMVPMatrix * aPosition;\n"
		"  vTextureCoord = aPosition.xyz;\n"
		"  gl_Position = pos;\n"
		"}\n"; 

	static const char mVertexShaderMetalic[] =
		"uniform mat4 uMVPMatrix;\n"   
		"uniform mat4 uMMatrix;\n"
		"uniform vec4 uLightMapCoords;\n"
		"uniform vec3 uLightDir;\n"
		"uniform float uAmbient;\n"
		"uniform vec3 uEyePos;\n"
		"attribute vec4 aPosition;\n"   
		"attribute vec3 aNormal;\n"
		"attribute vec2 aTextureCoord;\n"   		
		"varying vec2 vTextureCoord;\n"
		"varying vec3 vTextureCoordCube;\n"
		"varying vec2 vLightMapCoord;\n"
		"varying float vDiffuse;\n" 
		"varying float vAmbient;\n" 
		"varying vec4 vCoord;\n"
		"void main() {\n" 
		"  gl_Position = uMVPMatrix * aPosition;\n"  
		"  vec4 normal = vec4(aNormal.x, aNormal.y, aNormal.z, 0.0); \n"
		"  normal = normalize(uMMatrix * normal);\n"
		"  vDiffuse = min(1.0, max(dot(normal.xyz, -uLightDir), 0.0));\n"
		"  vAmbient = uAmbient;\n"
		"  vCoord = aPosition;\n"		
		"  vec4 pos = uMMatrix * aPosition;\n"
		"  vec3 u = normalize( vec3(pos.x - uEyePos.x, pos.y - uEyePos.y, pos.z - uEyePos.z) );\n"
		"  vec3 n = normalize( vec3(normal.x, normal.y, normal.z) );\n"
	    "  vec3 r = reflect( u, n );\n"
		"  vTextureCoord = aTextureCoord;\n"
		"  vTextureCoordCube = r;\n"
		"  vLightMapCoord.x = (pos.x - uLightMapCoords.x) / uLightMapCoords.z;\n"
		"  vLightMapCoord.y = 1.0 - (pos.z - uLightMapCoords.y) / uLightMapCoords.w;\n"
		"}\n"; 



	// OK
	static const char mVertexShaderSurface[] =       
		"attribute vec4 aPosition;\n" 
		"attribute vec2 aTextureCoord;\n" 
		"varying vec2 vTextureCoord;\n"   
		"void main() {\n"     
		"  gl_Position =  aPosition;\n"  
		"  gl_Position.x =  (gl_Position.x - 0.5) * 2.0;\n" 
		"  gl_Position.y =  (gl_Position.y - 0.5) * -2.0;\n" 
		"  vTextureCoord = aTextureCoord;\n"  
		"}\n"; 


	static const char mVertexShaderSkinned[] =
		"uniform mat4 uMVPMatrix;\n" 		
		"uniform mat3 uQuats[38];\n" //38 sigdi
		"uniform vec3 uPoses[38];\n"
		"uniform mat4 uMMatrix;\n" 
		"uniform vec3 uLightDir;\n"
		"uniform float uAmbient;\n"
		"attribute vec4 aPosition;\n"    
		"attribute vec3 aNormal;\n" 
		"attribute vec2 aTextureCoord;\n"  
		"attribute vec4 aBoneIndices;\n"    
		"attribute vec4 aBoneWeights;\n"    
		"varying vec2 vTextureCoord;\n"     
		"varying float vDiffuse;\n"
		"void main() {\n"     
		" mat3 tt = ( (aBoneWeights.x * uQuats[int(aBoneIndices.x + 0.5)]) + \n" 
		"  (aBoneWeights.y * uQuats[int(aBoneIndices.y + 0.5)]) + \n"  
		"  (aBoneWeights.z * uQuats[int(aBoneIndices.z + 0.5)]) +  \n"  
		"  (aBoneWeights.w * uQuats[int(aBoneIndices.w + 0.5)]) );\n" 		
		" vec3 tt2 = ( (aBoneWeights.x * uPoses[int(aBoneIndices.x + 0.5)]) + \n" 
		"  (aBoneWeights.y * uPoses[int(aBoneIndices.y + 0.5)]) + \n"  
		"  (aBoneWeights.z * uPoses[int(aBoneIndices.z + 0.5)]) +  \n"  
		"  (aBoneWeights.w * uPoses[int(aBoneIndices.w + 0.5)]) );\n" 		
		"  vec4 pos = aPosition;\n"			
		"  pos.xyz = tt * pos.xyz + tt2;\n"
		"  vec4 normal = vec4(aNormal.x, aNormal.y, aNormal.z, 0.0); \n" 
		"  normal.xyz = normalize(tt * normal.xyz);\n"
		"  normal = normalize(uMMatrix * normal);\n"
		"  gl_Position = uMVPMatrix * pos;\n"
		"  vTextureCoord = aTextureCoord;\n"  
		"  vDiffuse = min(1.0, max(dot(normal.xyz, -uLightDir), 0.0) + uAmbient);\n"
		"}\n"; 


		static const char mVertexShaderSkinnedCastShadow[] =
		"uniform mat4 uMVPMatrix;\n"
		"uniform mat3 uQuats[22];\n" //38 sigdi
		"uniform vec3 uPoses[22];\n"
		"attribute vec4 aPosition;\n"
		"attribute vec4 aBoneIndices;\n"    
		"attribute vec4 aBoneWeights;\n"   
		"void main() {\n"
		" mat3 tt = ( (aBoneWeights.x * uQuats[int(aBoneIndices.x + 0.5)]) + \n" 
		"  (aBoneWeights.y * uQuats[int(aBoneIndices.y + 0.5)]) + \n"  
		"  (aBoneWeights.z * uQuats[int(aBoneIndices.z + 0.5)]) +  \n"  
		"  (aBoneWeights.w * uQuats[int(aBoneIndices.w + 0.5)]) );\n" 		
		" vec3 tt2 = ( (aBoneWeights.x * uPoses[int(aBoneIndices.x + 0.5)]) + \n" 
		"  (aBoneWeights.y * uPoses[int(aBoneIndices.y + 0.5)]) + \n"  
		"  (aBoneWeights.z * uPoses[int(aBoneIndices.z + 0.5)]) +  \n"  
		"  (aBoneWeights.w * uPoses[int(aBoneIndices.w + 0.5)]) );\n" 		
		"  vec4 pos = aPosition;\n"			
		"  pos.xyz = tt * pos.xyz + tt2;\n"
		"  gl_Position = uMVPMatrix * pos;\n"
		"}\n";

	// General Pixel Shaders
	// OK
	static const char mFragmentShader[] =   
#ifndef IS_PC
			"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n" 
		"varying float vDiffuse;\n"  
		"uniform sampler2D sTexture;\n"
		"uniform float uScreenFactor;\n"
		"uniform vec3 uLightColor;\n"
		"void main() {\n"     
		"  gl_FragColor = texture2D(sTexture, vTextureCoord);\n"
		"  gl_FragColor.xyz *= vDiffuse * uScreenFactor * uLightColor.xyz;\n"
		"}\n";

		// Modern (PBR, no bump map) shading for static menu-scene props (ceiling/picture/staffs/clock) -
		// separate from mVertexShader/mFragmentShader since those are shared by many other objects across
		// the whole game and must not change. attrCount 3 (position+normal+texcoord), no tangent data needed.
		static const char mVertexShaderMenuPropModern[] =
		"uniform mat4 uMVPMatrix;\n"
		"uniform mat4 uMMatrix;\n"
		"uniform vec3 uEyePos;\n"
		"attribute vec4 aPosition;\n"
		"attribute vec3 aNormal;\n"
		"attribute vec2 aTextureCoord;\n"
		"varying vec2 vTextureCoord;\n"
		"varying vec3 vNormal;\n"
		"varying vec3 vEyeVector;\n"
		"void main() {\n"
		"  gl_Position = uMVPMatrix * aPosition;\n"
		"  vTextureCoord = aTextureCoord;\n"
		"  vec4 normal = vec4(aNormal.x, aNormal.y, aNormal.z, 0.0); \n"
		"  normal = normalize(uMMatrix * normal);\n"
		"  vNormal = normal.xyz;\n"
		"  vec4 pos = uMMatrix * aPosition;\n"
		"  vEyeVector = normalize( vec3(pos.x - uEyePos.x, pos.y - uEyePos.y, pos.z - uEyePos.z) );\n"
		"}\n";

		static const char mFragmentShaderMenuPropModern[] =
#ifndef IS_PC
			"precision mediump float;\n"
#endif
		"varying vec2 vTextureCoord;\n"
		"varying vec3 vNormal;\n"
		"varying vec3 vEyeVector;\n"
		"uniform sampler2D sTexture;\n"
		"uniform float uScreenFactor;\n"
		"uniform vec3 uLightColor;\n"
		"uniform vec3 uLightDir;\n"
		"uniform float uAmbient;\n"
			// Same shared PBR-ish BRDF as the player/hair shaders (Fresnel-Schlick + GGX specular, energy-conserving diffuse).
		"vec3 pbrLit(vec3 albedo, vec3 N, vec3 V, vec3 L, vec3 lightColor, float ambient, float roughness, float f0) {\n"
		"  float nDotV = max(dot(N, V), 0.001);\n"
		"  float nDotL = max(dot(N, L), 0.0);\n"
		"  vec3 h = normalize(V + L);\n"
		"  float nDotH = max(dot(N, h), 0.0);\n"
		"  float a = roughness * roughness;\n"
		"  float a2 = a * a;\n"
		"  float ggxDenom = nDotH * nDotH * (a2 - 1.0) + 1.0;\n"
		"  float ggxD = a2 / (3.14159265 * ggxDenom * ggxDenom);\n"
		"  float k = (roughness + 1.0) * (roughness + 1.0) * 0.125;\n"
		"  float geoG = (nDotV / (nDotV * (1.0 - k) + k)) * (nDotL / (nDotL * (1.0 - k) + k));\n"
		"  float fresnel = f0 + (1.0 - f0) * pow(1.0 - nDotV, 5.0);\n"
		"  float spec = (ggxD * geoG * fresnel) / max(4.0 * nDotV * nDotL, 0.001);\n"
		"  vec3 diffuse = albedo * (1.0 - fresnel) * ((nDotL + ambient) * lightColor);\n"
		"  return diffuse + vec3(spec) * lightColor;\n"
		"}\n"
		"void main() {\n"
		"  vec3 N = normalize(vNormal);\n"
		"  vec3 V = -vEyeVector;\n"
		"  if (dot(N, V) < 0.0) N = -N;\n"
		"  vec3 L = -uLightDir;\n"
		"  vec4 albedoTex = texture2D(sTexture, vTextureCoord);\n"
		"  vec3 lit = pbrLit(albedoTex.xyz, N, V, L, uLightColor, uAmbient, 0.55, 0.03);\n"
		"  gl_FragColor = vec4(lit, albedoTex.w);\n"
		"  gl_FragColor.xyz *= uScreenFactor;\n"
		"}\n";

		// Same as mFragmentShaderMenuPropModern but with the old mVertexShaderDoubleLight-style soft fill
		// light from the opposite side, for staffs (props previously lit with a double-light hack).
		static const char mFragmentShaderMenuPropModernDoubleLight[] =
#ifndef IS_PC
			"precision mediump float;\n"
#endif
		"varying vec2 vTextureCoord;\n"
		"varying vec3 vNormal;\n"
		"varying vec3 vEyeVector;\n"
		"uniform sampler2D sTexture;\n"
		"uniform float uScreenFactor;\n"
		"uniform vec3 uLightColor;\n"
		"uniform vec3 uLightDir;\n"
		"uniform float uAmbient;\n"
		"vec3 pbrLit(vec3 albedo, vec3 N, vec3 V, vec3 L, vec3 lightColor, float ambient, float roughness, float f0) {\n"
		"  float nDotV = max(dot(N, V), 0.001);\n"
		"  float nDotL = max(dot(N, L), 0.0);\n"
		"  vec3 h = normalize(V + L);\n"
		"  float nDotH = max(dot(N, h), 0.0);\n"
		"  float a = roughness * roughness;\n"
		"  float a2 = a * a;\n"
		"  float ggxDenom = nDotH * nDotH * (a2 - 1.0) + 1.0;\n"
		"  float ggxD = a2 / (3.14159265 * ggxDenom * ggxDenom);\n"
		"  float k = (roughness + 1.0) * (roughness + 1.0) * 0.125;\n"
		"  float geoG = (nDotV / (nDotV * (1.0 - k) + k)) * (nDotL / (nDotL * (1.0 - k) + k));\n"
		"  float fresnel = f0 + (1.0 - f0) * pow(1.0 - nDotV, 5.0);\n"
		"  float spec = (ggxD * geoG * fresnel) / max(4.0 * nDotV * nDotL, 0.001);\n"
		"  vec3 diffuse = albedo * (1.0 - fresnel) * ((nDotL + ambient) * lightColor);\n"
		"  return diffuse + vec3(spec) * lightColor;\n"
		"}\n"
		"void main() {\n"
		"  vec3 N = normalize(vNormal);\n"
		"  vec3 V = -vEyeVector;\n"
		"  if (dot(N, V) < 0.0) N = -N;\n"
		"  vec3 L = -uLightDir;\n"
		"  vec4 albedoTex = texture2D(sTexture, vTextureCoord);\n"
		"  vec3 lit = pbrLit(albedoTex.xyz, N, V, L, uLightColor, uAmbient, 0.55, 0.03);\n"
		"  float fillLight = max(dot(N, uLightDir), 0.0) * 0.4;\n" // soft fill from the opposite side, same role as the old double-light hack
		"  gl_FragColor.xyz = lit + albedoTex.xyz * fillLight * uLightColor;\n"
		"  gl_FragColor.w = albedoTex.w;\n"
		"  gl_FragColor.xyz *= uScreenFactor;\n"
		"}\n";

		// Modern (PBR, no bump map) shading for the football itself - own dedicated program/uEyePos
		// (rendered during gameplay, a different context from the menu-scene props above), attrCount 3
		// (position+normal+texcoord).
		static const char mVertexShaderBallModern[] =
		"uniform mat4 uMVPMatrix;\n"
		"uniform mat4 uMMatrix;\n"
		"uniform vec3 uEyePos;\n"
		"attribute vec4 aPosition;\n"
		"attribute vec3 aNormal;\n"
		"attribute vec2 aTextureCoord;\n"
		"varying vec2 vTextureCoord;\n"
		"varying vec3 vNormal;\n"
		"varying vec3 vEyeVector;\n"
		"void main() {\n"
		"  gl_Position = uMVPMatrix * aPosition;\n"
		"  vTextureCoord = aTextureCoord;\n"
		"  vec4 normal = vec4(normalize(aPosition.xyz), 0.0); \n" // the ball is a sphere centered at its own local origin, so the outward normal is just the normalized local position - the mesh's own aNormal data is unreliable (same class of bug as the hair model), so we ignore it entirely
		"  normal = normalize(uMMatrix * normal);\n"
		"  vNormal = normal.xyz;\n"
		"  vec4 pos = uMMatrix * aPosition;\n"
		"  vEyeVector = normalize( vec3(pos.x - uEyePos.x, pos.y - uEyePos.y, pos.z - uEyePos.z) );\n"
		"}\n";

		static const char mFragmentShaderBallModern[] =
#ifndef IS_PC
			"precision mediump float;\n"
#endif
		"varying vec2 vTextureCoord;\n"
		"varying vec3 vNormal;\n"
		"varying vec3 vEyeVector;\n"
		"uniform sampler2D sTexture;\n"
		"uniform float uScreenFactor;\n"
		"uniform vec3 uLightColor;\n"
		"uniform vec3 uLightDir;\n"
		"uniform float uAmbient;\n"
			// Same shared PBR-ish BRDF as the other modernized shaders (Fresnel-Schlick + GGX specular, energy-conserving diffuse).
		"vec3 pbrLit(vec3 albedo, vec3 N, vec3 V, vec3 L, vec3 lightColor, float ambient, float roughness, float f0) {\n"
		"  float nDotV = max(dot(N, V), 0.001);\n"
		"  float nDotL = max(dot(N, L), 0.0);\n"
		"  vec3 h = normalize(V + L);\n"
		"  float nDotH = max(dot(N, h), 0.0);\n"
		"  float a = roughness * roughness;\n"
		"  float a2 = a * a;\n"
		"  float ggxDenom = nDotH * nDotH * (a2 - 1.0) + 1.0;\n"
		"  float ggxD = a2 / (3.14159265 * ggxDenom * ggxDenom);\n"
		"  float k = (roughness + 1.0) * (roughness + 1.0) * 0.125;\n"
		"  float geoG = (nDotV / (nDotV * (1.0 - k) + k)) * (nDotL / (nDotL * (1.0 - k) + k));\n"
		"  float fresnel = f0 + (1.0 - f0) * pow(1.0 - nDotV, 5.0);\n"
		"  float spec = (ggxD * geoG * fresnel) / max(4.0 * nDotV * nDotL, 0.001);\n"
		"  spec = min(spec * 1.4, 1.2);\n" // punch up and allow a bright, tight glossy-plastic hotspot
			// ambient is a floor, not an add: at nDotL=1 this is always 1.0 regardless of ambient, so raising ambient only lifts the shadow side
		"  vec3 diffuse = albedo * (1.0 - fresnel) * ((nDotL * (1.0 - ambient) + ambient) * lightColor);\n"
		"  return diffuse + vec3(spec) * lightColor;\n"
		"}\n"
		"void main() {\n"
		"  vec3 N = normalize(vNormal);\n"
		"  vec3 V = -vEyeVector;\n"
		"  if (dot(N, V) < 0.0) N = -N;\n"
		"  vec3 L = -uLightDir;\n"
		"  vec4 albedoTex = texture2D(sTexture, vTextureCoord);\n"
			// diffuse's ambient term is now a floor (see pbrLit), so it's safe to push this well above uAmbient without touching the lit side
		"  vec3 lit = pbrLit(albedoTex.xyz, N, V, L, uLightColor * 0.9, min(uAmbient * 1.5, 0.9), 0.15, 0.08) * 1.05;\n"
		"  gl_FragColor = vec4(lit, albedoTex.w);\n"
		"  gl_FragColor.xyz *= uScreenFactor;\n"
		"}\n";


		static const char mVertexShaderSoccerPlayer[] =
		"uniform mat4 uMVPMatrix;\n" 		
		"uniform mat3 uQuats[22];\n" //38 sigdi
		"uniform vec3 uPoses[22];\n"
		"uniform mat4 uMMatrix;\n" 
		"uniform vec3 uEyePos;\n"
		"attribute vec4 aPosition;\n"    
		"attribute vec3 aNormal;\n" 
		"attribute vec2 aTextureCoord;\n"  
		"attribute vec4 aBoneIndices;\n"
		"attribute vec4 aBoneWeights;\n"
		"varying vec2 vTextureCoord;\n"
		"varying vec3 vNormal;\n"
		"varying vec3 vEyeVector;\n"
		"void main() {\n"
		" mat3 tt = ( (aBoneWeights.x * uQuats[int(aBoneIndices.x + 0.5)]) + \n"
		"  (aBoneWeights.y * uQuats[int(aBoneIndices.y + 0.5)]) + \n"
		"  (aBoneWeights.z * uQuats[int(aBoneIndices.z + 0.5)]) +  \n"
		"  (aBoneWeights.w * uQuats[int(aBoneIndices.w + 0.5)]) );\n"
		" vec3 tt2 = ( (aBoneWeights.x * uPoses[int(aBoneIndices.x + 0.5)]) + \n"
		"  (aBoneWeights.y * uPoses[int(aBoneIndices.y + 0.5)]) + \n"
		"  (aBoneWeights.z * uPoses[int(aBoneIndices.z + 0.5)]) +  \n"
		"  (aBoneWeights.w * uPoses[int(aBoneIndices.w + 0.5)]) );\n"
		"  vec4 pos = aPosition;\n"
		"  pos.xyz = tt * pos.xyz + tt2;\n"
		"  vec4 normal = vec4(aNormal.x, aNormal.y, aNormal.z, 0.0); \n"
		"  normal.xyz = normalize(tt * normal.xyz);\n"
		"  normal = normalize(uMMatrix * normal);\n"
		"  vec4 posForEye = uMMatrix * pos;\n"
		"  vEyeVector = normalize( vec3(posForEye.x - uEyePos.x, posForEye.y - uEyePos.y, posForEye.z - uEyePos.z) );\n"
		"  gl_Position = uMVPMatrix * pos;\n"
		"  vTextureCoord = aTextureCoord;\n"
		"  vNormal = normal.xyz;\n"
		"}\n";


		static const char mFragmentShaderSoccerPlayer[] =   
#ifndef IS_PC
			"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n" 
		"varying vec3 vNormal;\n"  
		"varying vec3 vEyeVector;\n"
		"uniform vec3 uLightDir;\n"
		"uniform float uAmbient;\n"
		"uniform sampler2D sTexture;\n"
		"uniform sampler2D sTexture2;\n"
		"uniform float uScreenFactor;\n"
		"uniform vec3 uLightColor;\n"
		"void main() {\n"     
		"  vec4 specMap = texture2D(sTexture2, vTextureCoord);\n" 
		"  float diffuse = max(dot(vNormal.xyz, -uLightDir), 0.0) * (1.0 - uAmbient) ;\n"
		"  vec3 r = reflect( uLightDir, vNormal.xyz );\n"
		"  float specular = pow(max(dot(r, -vEyeVector), 0.0), 1.0) * specMap.x * 0.4;\n"		
		"  gl_FragColor = texture2D(sTexture, vTextureCoord);\n" 		
		"  gl_FragColor.xyz *= ((diffuse + uAmbient)  * uLightColor.xyz );\n"
		"  gl_FragColor.xyz += (specular * vec3(1.0 , 1.0, 0.8));\n"
		"  gl_FragColor.xyz *= uScreenFactor;\n"
		"}\n";



		static const char mFragmentShaderSoccerPlayerDynamic[] =
#ifndef IS_PC
			"precision mediump float;\n"
#endif
		"varying vec2 vTextureCoord;\n"
		"varying vec3 vNormal;\n"
		"varying vec3 vEyeVector;\n"
		"uniform vec3 uLightDir;\n"
		"uniform vec3 uShirtColor1;\n"
		"uniform vec3 uShirtColor2;\n"
		"uniform vec3 uShirtColor3;\n"
		"uniform vec3 uShortColor1;\n"
		"uniform vec3 uShortColor2;\n"
		"uniform vec3 uSockColor1;\n"
		"uniform vec3 uSockColor2;\n"
		"uniform vec3 uHairColor1;\n"
		"uniform vec3 uSkinColor1;\n"
		"uniform vec3 uShoeColor1;\n"
		"uniform vec3 uShirtType1;\n"
		"uniform vec3 uShirtType2;\n"
		"uniform vec3 uShortType1;\n"
		"uniform float uAmbient;\n"
		"uniform sampler2D sTexture;\n" // detail + extended types
		"uniform sampler2D sTexture2;\n" // dynamic text
		"uniform sampler2D sTexture3;\n" // dynamic text adress
		"uniform sampler2D sTexture4;\n" // parts1
		"uniform sampler2D sTexture5;\n" // parts2
		"uniform sampler2D sTexture6;\n" // types
		"uniform sampler2D sTexture7;\n" // specular map (grayscale, multiplies each material's base f0)
		"uniform float uScreenFactor;\n"
		"uniform vec3 uLightColor;\n"
			// Shared PBR-ish BRDF (Lambertian diffuse energy-conserved by Fresnel + GGX specular). Used for
			// every material (shirt/short/sock/shoe/skin) with per-material roughness/F0, N always faces the viewer.
		"vec3 pbrLit(vec3 albedo, vec3 N, vec3 V, vec3 L, vec3 lightColor, float ambient, float roughness, float f0) {\n"
		"  float nDotV = max(dot(N, V), 0.001);\n"
		"  float nDotL = max(dot(N, L), 0.0);\n"
		"  vec3 h = normalize(V + L);\n"
		"  float nDotH = max(dot(N, h), 0.0);\n"
		"  float a = roughness * roughness;\n"
		"  float a2 = a * a;\n"
		"  float ggxDenom = nDotH * nDotH * (a2 - 1.0) + 1.0;\n"
		"  float ggxD = a2 / (3.14159265 * ggxDenom * ggxDenom);\n"
		"  float k = (roughness + 1.0) * (roughness + 1.0) * 0.125;\n"
		"  float geoG = (nDotV / (nDotV * (1.0 - k) + k)) * (nDotL / (nDotL * (1.0 - k) + k));\n"
		"  float fresnel = f0 + (1.0 - f0) * pow(1.0 - nDotV, 5.0);\n"
		"  float spec = (ggxD * geoG * fresnel) / max(4.0 * nDotV * nDotL, 0.001);\n"
			// ambient is a floor, not an add: at nDotL=1 this is always 1.0 regardless of ambient, so raising ambient only lifts the shadow side
		"  vec3 diffuse = albedo * (1.0 - fresnel) * ((nDotL * (1.0 - ambient) + ambient) * lightColor);\n"
		"  return diffuse + vec3(spec) * lightColor;\n"
		"}\n"
		"void main() {\n"
		"  vec4 textColor = texture2D(sTexture, vTextureCoord);\n"
		"  float detailColor = textColor.x;\n"
		"  vec4 parts = texture2D(sTexture4, vTextureCoord);\n"
		"  vec4 parts2 = texture2D(sTexture5, vTextureCoord);\n"
		"  vec4 types = texture2D(sTexture6, vTextureCoord);\n"
		"  vec4 shirtadress = texture2D(sTexture3, vTextureCoord);\n"
		"  float shirttypefactor = uShirtType1.x * types.x + uShirtType1.y * types.y + uShirtType1.z * types.z + uShirtType2.x * textColor.y + uShirtType2.y * textColor.z;\n"
		"  float shorttypefactor = uShortType1.x * types.x + uShortType1.y * types.y + uShortType1.z * types.z;\n"
		"  float socktypefactor = types.x;\n"
		"  float ambientBoost = min(uAmbient * 1.0, 0.9);\n" // diffuse's ambient term is a floor (see pbrLit), so it's safe to push this above uAmbient without touching the lit side
		"  float diffuse = max(dot(vNormal.xyz, -uLightDir), 0.0) * (1.0 - ambientBoost) ;\n"
		"  textColor.xyz = parts.x * (uShirtColor1.xyz * shirttypefactor + uShirtColor2.xyz * (1.0 - shirttypefactor)) * detailColor + (1.0 - parts.x) * textColor.xyz;\n"
		"  textColor.xyz = parts.y * (uShortColor1.xyz * shorttypefactor + uShortColor2.xyz * (1.0 - shorttypefactor)) * detailColor + (1.0 - parts.y) * textColor.xyz;\n"
		"  textColor.xyz = parts.z * (uSockColor1.xyz * socktypefactor + uSockColor2.xyz * (1.0 - socktypefactor)) * detailColor  + (1.0 - parts.z) * textColor.xyz;\n"
		"  textColor.xyz = parts2.y * uHairColor1.xyz * detailColor  + (1.0 - parts2.y) * textColor.xyz;\n"
		"  textColor.xyz = parts2.z * uShoeColor1.xyz * (textColor.xyz + uShoeColor1.xyz * 0.15)  + (1.0 - parts2.z) * textColor.xyz;\n"
		"  textColor.xyz = parts2.x * uSkinColor1.xyz * textColor.xyz  + (1.0 - parts2.x) * textColor.xyz;\n"
		"  vec2 lc = vec2(shirtadress.y, shirtadress.z);\n"
		"  float ll = texture2D(sTexture2, lc.xy ).x * shirtadress.x;\n"
		"  textColor.xyz = ll * uShirtColor3.xyz * detailColor  + (1.0 - ll) * textColor.xyz;\n"
		"  vec3 baseLit = textColor.xyz * ((diffuse + ambientBoost) * uLightColor.xyz);\n"
			// --- Shading normal shared by every material's PBR term ---
		"  vec3 shadingNormal = normalize(vNormal);\n"
		"  vec3 viewDir = -vEyeVector;\n"
		"  if (dot(shadingNormal, viewDir) < 0.0) shadingNormal = -shadingNormal;\n" // mesh renders with culling disabled - make sure it always faces the viewer
		"  vec3 lightDir = -uLightDir;\n"
		"  float specMap = texture2D(sTexture7, vTextureCoord).x;\n" // per-pixel specular intensity, multiplies each material's base f0 below
		"  vec3 shirtLit = pbrLit(textColor.xyz, shadingNormal, viewDir, lightDir, uLightColor, ambientBoost, 0.65, 0.03 * specMap);\n"
		"  vec3 shortLit = pbrLit(textColor.xyz, shadingNormal, viewDir, lightDir, uLightColor, ambientBoost, 0.65, 0.03 * specMap);\n"
		"  vec3 sockLit = pbrLit(textColor.xyz, shadingNormal, viewDir, lightDir, uLightColor, ambientBoost, 0.70, 0.03 * specMap);\n"
		"  vec3 shoeLit = pbrLit(textColor.xyz, shadingNormal, viewDir, lightDir, uLightColor, ambientBoost, 0.35, 0.05 * specMap);\n"
			// --- Skin keeps its own subsurface "wrap" diffuse term on top of the shared BRDF ---
		"  float wrap = 0.4;\n"
		"  float nDotLWrapped = clamp((dot(shadingNormal, lightDir) + wrap) / (1.0 + wrap), 0.0, 1.0);\n"
		"  float nDotLSkin = max(dot(shadingNormal, lightDir), 0.0);\n"
		"  vec3 skinLit = pbrLit(textColor.xyz, shadingNormal, viewDir, lightDir, uLightColor, ambientBoost, 0.35, 0.028 * specMap);\n"
		"  skinLit += textColor.xyz * (nDotLWrapped - nDotLSkin) * uLightColor.xyz;\n" // extra soft wrap-around light skin gets that the shared BRDF's hard N.L cutoff doesn't
		"  vec3 finalColor = baseLit;\n"
		"  finalColor = mix(finalColor, shirtLit, parts.x);\n"
		"  finalColor = mix(finalColor, shortLit, parts.y);\n"
		"  finalColor = mix(finalColor, sockLit, parts.z);\n"
		"  finalColor = mix(finalColor, shoeLit, parts2.z);\n"
		"  finalColor = mix(finalColor, skinLit, parts2.x);\n"
		"  gl_FragColor = vec4(finalColor, textColor.w);\n"
		"  gl_FragColor.xyz *= uScreenFactor;\n"
		"}\n";

		static const char mFragmentShaderSoccerPlayerTextDynamic[] =   
#ifndef IS_PC
			"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n" 
		"varying vec3 vNormal;\n"  
		"varying vec3 vEyeVector;\n"
		"uniform vec3 uLightDir;\n"
		"uniform vec3 uShirtColor3;\n"		
		"uniform float uAmbient;\n"
		"uniform sampler2D sTexture;\n" // detail + extended types
		"uniform sampler2D sTexture2;\n" // dynamic text
		"uniform sampler2D sTexture3;\n" // dynamic text adress
		"uniform float uScreenFactor;\n"
		"uniform vec3 uLightColor;\n"
		"void main() {\n"   
		"  vec4 textColor = texture2D(sTexture, vTextureCoord);\n"
		"  vec4 shirtadress = texture2D(sTexture3, vTextureCoord);\n"		
		"  float diffuse = max(dot(vNormal.xyz, -uLightDir), 0.0) * (1.0 - uAmbient) ;\n"
		"  vec3 r = reflect( uLightDir, vNormal.xyz );\n"
		"  float specular = pow(max(dot(r, -vEyeVector), 0.0), 2.0) * textColor.w * 0.4;\n"	// specular katsayisi deri, ayakkabi ve detail carpimi		
		"  vec2 lc = vec2(shirtadress.y, shirtadress.z);\n"
		"  float ll = texture2D(sTexture2, lc.xy ).x * shirtadress.x;\n"
		//"  textColor.xyz = ll * uShirtColor3.xyz * detailColor  + (1.0 - ll) * textColor.xyz;\n"
		"  textColor.xyz = ll * uShirtColor3.xyz  + (1.0 - ll) * textColor.xyz;\n"
		"  gl_FragColor = textColor;\n" 
		"  gl_FragColor.xyz *= ((diffuse + uAmbient)  * uLightColor.xyz );\n"
		"  specular *= 0.75;\n"
		"  gl_FragColor.xyz += (specular * vec3(1.0 , 1.0, 0.8));\n"
		"  gl_FragColor.xyz *= uScreenFactor;\n"
		"}\n";

		

		static const char mFragmentShaderSoccerPlayerDefenderStatic[] =   
#ifndef IS_PC
			"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n" 
		"varying vec3 vNormal;\n"  
		"varying vec3 vEyeVector;\n"
		"uniform vec3 uLightDir;\n"
		"uniform float uAmbient;\n"
		"uniform sampler2D sTexture;\n" 
		"uniform sampler2D sTexture2;\n" // parts2 
		"uniform float uScreenFactor;\n"
		"uniform vec3 uLightColor;\n"
		"uniform vec3 uHairColor1;\n"
		"uniform vec3 uSkinColor1;\n"
			// Same shared PBR-ish BRDF as the (UserPlayer/GoalKeeper/MultiPlayer) dynamic player shader -
			// this one has no per-part (shirt/short/sock) recoloring, so one generic material is used for
			// the whole body, with the existing sTexture alpha channel (previously a crude spec mask)
			// modulating f0 the same way sTexture7 does on the dynamic shader.
		"vec3 pbrLit(vec3 albedo, vec3 N, vec3 V, vec3 L, vec3 lightColor, float ambient, float roughness, float f0) {\n"
		"  float nDotV = max(dot(N, V), 0.001);\n"
		"  float nDotL = max(dot(N, L), 0.0);\n"
		"  vec3 h = normalize(V + L);\n"
		"  float nDotH = max(dot(N, h), 0.0);\n"
		"  float a = roughness * roughness;\n"
		"  float a2 = a * a;\n"
		"  float ggxDenom = nDotH * nDotH * (a2 - 1.0) + 1.0;\n"
		"  float ggxD = a2 / (3.14159265 * ggxDenom * ggxDenom);\n"
		"  float k = (roughness + 1.0) * (roughness + 1.0) * 0.125;\n"
		"  float geoG = (nDotV / (nDotV * (1.0 - k) + k)) * (nDotL / (nDotL * (1.0 - k) + k));\n"
		"  float fresnel = f0 + (1.0 - f0) * pow(1.0 - nDotV, 5.0);\n"
		"  float spec = (ggxD * geoG * fresnel) / max(4.0 * nDotV * nDotL, 0.001);\n"
			// ambient is a floor, not an add: at nDotL=1 this is always 1.0 regardless of ambient, so raising ambient only lifts the shadow side
		"  vec3 diffuse = albedo * (1.0 - fresnel) * ((nDotL * (1.0 - ambient) + ambient) * lightColor);\n"
		"  return diffuse + vec3(spec) * lightColor;\n"
		"}\n"
		"void main() {\n"
		"  vec4 textColor = texture2D(sTexture, vTextureCoord);\n"
		"  vec4 parts2 = texture2D(sTexture2, vTextureCoord);\n"
		"  float detailColor = textColor.x;\n"
		"  textColor.xyz = parts2.y * uHairColor1.xyz * detailColor  + (1.0 - parts2.y) * textColor.xyz;\n"
		"  textColor.xyz = parts2.x * uSkinColor1.xyz * textColor.xyz  + (1.0 - parts2.x) * textColor.xyz;\n"
		"  vec3 N = normalize(vNormal);\n"
		"  vec3 V = -vEyeVector;\n"
		"  if (dot(N, V) < 0.0) N = -N;\n" // mesh renders with culling disabled - keep N facing the viewer
		"  vec3 L = -uLightDir;\n"
			// diffuse's ambient term is a floor (see pbrLit), so it's safe to push this above uAmbient without touching the lit side
		"  vec3 lit = pbrLit(textColor.xyz, N, V, L, uLightColor, min(uAmbient * 1.4, 0.9), 0.55, 0.05 * textColor.w);\n"
		"  gl_FragColor = vec4(lit, textColor.w);\n"
		"  gl_FragColor.xyz *= uScreenFactor;\n"
		"}\n";

		static const char mFragmentShaderSoccerPlayerStatic[] =   
#ifndef IS_PC
			"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n" 
		"varying vec3 vNormal;\n"  
		"varying vec3 vEyeVector;\n"
		"uniform vec3 uLightDir;\n"
		"uniform float uAmbient;\n"
		"uniform sampler2D sTexture;\n" // detail + extended types
		"uniform float uScreenFactor;\n"
		"uniform vec3 uLightColor;\n"
		"void main() {\n"   
		"  vec4 textColor = texture2D(sTexture, vTextureCoord);\n"
		"  float diffuse = max(dot(vNormal.xyz, -uLightDir), 0.0) * (1.0 - uAmbient) ;\n"
		"  vec3 r = reflect( uLightDir, vNormal.xyz );\n"
		"  float specular = pow(max(dot(r, -vEyeVector), 0.0), 2.0) * textColor.w * 0.4;\n"	// specular katsayisi deri, ayakkabi ve detail carpimi		
		"  gl_FragColor = textColor;\n" 
		"  gl_FragColor.xyz *= ((diffuse + uAmbient)  * uLightColor.xyz );\n"
		"  specular *= 0.75;\n"
		"  gl_FragColor.xyz += (specular * vec3(1.0 , 1.0, 0.8));\n"
		"  gl_FragColor.xyz *= uScreenFactor;\n"
		"}\n";


		static const char mFragmentShaderHair[] =   
#ifndef IS_PC
			"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n" 
		"varying float vDiffuse;\n"  
		"uniform sampler2D sTexture;\n"
		"uniform float uScreenFactor;\n"
		"uniform vec3 uLightColor;\n"
		"uniform vec3 uHairType1;\n"
		"uniform vec3 uHairColor1;\n"
		"void main() {\n"     
		"  vec4 textcolor = texture2D(sTexture, vTextureCoord);\n" 
		"  float hairdetail = textcolor.x * uHairType1.x + textcolor.y * uHairType1.y + textcolor.z * uHairType1.z;\n" 
		"  textcolor.xyz = hairdetail * uHairColor1.xyz;\n"
		"  gl_FragColor = textcolor;\n" 
		"  gl_FragColor.xyz *= vDiffuse * uScreenFactor * uLightColor.xyz;\n"
		"}\n";
	
    

	
		static const char mFragmentShaderPostEffects[] =
       // "  float uSaturation = 1.0;\n"
        "  float uExposure = 0.2;\n"
        "  float uGamma = 1.15;\n"
		"  vec3 RGB = min(gl_FragColor.xyz, vec3(1.0,1.0,1.0));\n"
	
		//"  float saturationFactor = 1.0 - uSaturation;\n"
		"  float exposureFactor   = pow(2.0, uExposure);\n"
	
		"  RGB = pow(RGB, vec3(uGamma,uGamma,uGamma));\n"
		
		"  RGB = min( RGB * exposureFactor, vec3(1.0,1.0,1.0));\n"
    
		//"  float gray = ((RGB.x * 0.3) + (RGB.y * 0.59) + (RGB.z * 0.11)) * saturationFactor;\n"
		//"  RGB = vec3(gray,gray,gray) + RGB * uSaturation;\n"
      
		"  gl_FragColor.xyz = RGB.xyz;\n"
		"}\n";
    
  

    static const char mFragmentShaderPostEffects2[] =
    "  float uSaturation = 0.7;\n"
    "  float uExposure = 0.27;\n"
    "  float uGamma = 1.2;\n"
    "  vec3 RGB = min(gl_FragColor.xyz, vec3(1.0,1.0,1.0));\n"
    
    "  float saturationFactor = 1.0 - uSaturation;\n"
    "  float exposureFactor   = pow(2.0, uExposure);\n"
    
    "  RGB = pow(RGB, vec3(uGamma,uGamma,uGamma));\n"
    
    "  RGB = min( RGB * exposureFactor, vec3(1.0,1.0,1.0));\n"
    
    "  float gray = ((RGB.x * 0.3) + (RGB.y * 0.59) + (RGB.z * 0.11)) * saturationFactor;\n"
    "  RGB = vec3(gray,gray,gray) + RGB * uSaturation;\n"
    
    "  gl_FragColor.xyz = RGB.xyz;\n"
    "}\n";
    
    
    static const char mFragmentShaderDetailMap[] =   
#ifndef IS_PC
			"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n"
		"varying vec2 vTextureCoord2;\n"
		"varying float vDiffuse;\n"  
		"uniform sampler2D sTexture;\n"
		"uniform sampler2D sTexture2;\n"
		"uniform float uScreenFactor;\n"
		"uniform vec3 uLightColor;\n"
		"void main() {\n"     
		"  vec4 detailcolor = texture2D(sTexture2, vTextureCoord2.xy);\n" 
		"  gl_FragColor = texture2D(sTexture, vTextureCoord);\n" 
		"  detailcolor.x += 0.7;\n"
		"  gl_FragColor.xyz *= vec3(detailcolor.x, detailcolor.x, detailcolor.x);\n"
		"  gl_FragColor.xyz *= vDiffuse * uScreenFactor * uLightColor.xyz;\n"
		"}\n";
		


		static const char mFragmentShaderDetailMapReceiveShadow[] =   
#ifndef IS_PC
			"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n"
		"varying vec2 vTextureCoord2;\n"
		"varying float vDiffuse;\n"  
		"varying float vAmbient;\n"
		"varying vec4 vShadowTexCoord;\n"
		"uniform sampler2D sTexture;\n"
		"uniform sampler2D sTexture2;\n"
		"uniform sampler2D sTexture3;\n"
		"uniform float uScreenFactor;\n"
		"uniform vec3 uLightColor;\n"
		"void main() {\n"  
		"  vec2 stc = vShadowTexCoord.xy / vec2(vShadowTexCoord.w, vShadowTexCoord.w);\n"
		"  float vfDepth = texture2D(sTexture2, stc.xy).x;\n"
		"  float dif = vDiffuse * vfDepth + (1.0 - vfDepth) * vAmbient;\n"
		"  vec4 detailcolor = texture2D(sTexture3, vTextureCoord2.xy);\n" 
		"  gl_FragColor = texture2D(sTexture, vTextureCoord);\n" 
		"  detailcolor.x += 0.55;\n"
		"  detailcolor.x = min(detailcolor.x, 1.2);\n"
		"  gl_FragColor.xyz *= vec3(detailcolor.x, detailcolor.x, detailcolor.x);\n"
		"  gl_FragColor.xyz *= dif * uScreenFactor * uLightColor.xyz;\n"
		"}\n";

		
	


	
		static const char mFragmentShaderAsphaltRoad[] =
#ifndef IS_PC
		"precision mediump float;\n"
		"varying highp vec4 vCoord;\n"
#else
		"varying vec4 vCoord;\n"
#endif     
		"varying vec2 vTextureCoord;\n"
		"varying vec2 vTextureCoord2;\n"
		"varying vec2 vLightMapCoord;\n"
		
		"varying float vDiffuse;\n"
		"uniform sampler2D sTexture;\n"
		"uniform sampler2D sTexture2;\n"
		"uniform sampler2D sTexture3;\n"
		"uniform float uScreenFactor;\n"
		"uniform vec3 uLightColor;\n"
		"uniform float uOpenLamp;\n"
		"uniform vec3 uEyePos;\n"
		"varying float vAmbient;\n"
		"void main() {\n"     
		"  vec4 lm = texture2D(sTexture2, vLightMapCoord);\n" 
		"  vec4 sc = texture2D(sTexture3, vTextureCoord2);\n"
		"  vec3 u = normalize( vec3(vCoord.x - uEyePos.x, vCoord.y - uEyePos.y, vCoord.z - uEyePos.z) );\n"			
		"  float ambFactor = min(1.0, lm.x + 0.6);\n"
		"  float diffuse = min(1.0, vDiffuse * lm.x + vAmbient * ambFactor);\n"
		"  gl_FragColor = texture2D(sTexture, vTextureCoord);\n"	
		"  vec3 rs = vec3(0.6, 0.8, 0.0);\n"
		"  float specular = max(dot(rs, -u), 0.0);\n"
		"  rs.x = -0.6;\n"
		"  specular += max(dot(rs, -u), 0.0);\n"
		"  specular *= (lm.x * 1.24);\n"		
		"  specular *= specular;\n"
		"  specular *= specular;\n"
		"  specular = min(specular, 1.0);\n"
		"  gl_FragColor.xyz *= (diffuse + (1.0 - gl_FragColor.w) * 0.8 * uOpenLamp) * uLightColor.xyz;\n"
		"  gl_FragColor.xyz += ( 0.65 * (sc.x * 0.7 + 0.3) * specular * vec3(1.0, 0.96, 0.6));\n"
		"  gl_FragColor.xyz = min(gl_FragColor.xyz, vec3(0.85, 0.85, 0.85));\n"
		"  gl_FragColor.xyz *= uScreenFactor;\n"
		"  gl_FragColor.w = 1.0;\n" 		
		"}\n";

		static const char mFragmentShaderAsphaltRoadNight[] =   
#ifndef IS_PC
			"precision mediump float;\n"
			"varying highp vec4 vCoord;\n"
#else
			"varying vec4 vCoord;\n"
#endif   
			"varying vec2 vTextureCoord;\n" 
			"varying vec2 vTextureCoord2;\n"
			"varying vec2 vLightMapCoord;\n"
			"varying float vDiffuse;\n"  
			"uniform sampler2D sTexture;\n"
			"uniform sampler2D sTexture2;\n"
			"uniform sampler2D sTexture3;\n"
			"uniform float uScreenFactor;\n"
			"uniform vec3 uLightColor;\n"
			"uniform float uOpenLamp;\n"
			"uniform vec3 uEyePos;\n"
			"varying float vAmbient;\n"
			"void main() {\n"     
			"  vec4 lm = texture2D(sTexture2, vLightMapCoord);\n" 
			"  vec4 sc = texture2D(sTexture3, vTextureCoord2);\n"
			"  vec3 u = normalize( vec3(vCoord.x - uEyePos.x, vCoord.y - uEyePos.y, vCoord.z - uEyePos.z) );\n"			
			"  float ambFactor = min(1.0, lm.x + 0.6);\n"
			"  float diffuse = min(1.0, vDiffuse * lm.x + vAmbient * ambFactor);\n"
			//"  gl_FragColor = texture2D(sTexture, vec2(vTextureCoord.x,vTextureCoord.y + 0.19));\n"	
			//"  gl_FragColor.w = texture2D(sTexture, vTextureCoord).w;\n"	
			"  gl_FragColor = texture2D(sTexture, vTextureCoord);\n"	
			"  vec3 rs = vec3(0.6, 0.8, 0.0);\n"
			"  float specular = max(dot(rs, -u), 0.0);\n"
			"  rs.x = -0.6;\n"
			"  specular += max(dot(rs, -u), 0.0);\n"
			"  specular *= (lm.x * 1.24);\n"		
			"  specular *= specular;\n"
			"  specular *= specular;\n"
			"  specular = min(specular, 1.0);\n"
			"  gl_FragColor.xyz *= (diffuse + (1.0 - gl_FragColor.w) * 0.8 * uOpenLamp) * uLightColor.xyz;\n"
			"  gl_FragColor.xyz += ( 0.4 * (sc.x * 0.7 + 0.3 + (1.0 - gl_FragColor.w) * 1.4 ) * specular * vec3(1.0, 0.8, 0.6));\n"
			"  gl_FragColor.xyz = min(gl_FragColor.xyz, vec3(0.8, 0.8, 0.8));\n"
			"  gl_FragColor.xyz *= uScreenFactor;\n"
			"  gl_FragColor.w = 1.0;\n" 		
			"}\n";

		static const char mFragmentShaderLightMapCoords[] =   
#ifndef IS_PC
			"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n" 
		"varying vec2 vLightMapCoord;\n"
		"varying float vDiffuse;\n"  
		"uniform sampler2D sTexture;\n"
		"uniform sampler2D sTexture2;\n"
		"uniform float uScreenFactor;\n"
		"uniform vec3 uLightColor;\n"
		"uniform float uOpenLamp;\n"
		"varying float vAmbient;\n"
		"void main() {\n"     
		"  vec4 lm = texture2D(sTexture2, vLightMapCoord);\n" 
		"  float ambFactor = min(1.0, lm.x + 0.6);\n"
		"  float diffuse = min(1.0, vDiffuse * lm.x + vAmbient * ambFactor);\n"
		"  gl_FragColor = texture2D(sTexture, vTextureCoord);\n" 
		"  gl_FragColor.xyz *= (diffuse + (1.0 - gl_FragColor.w) * 0.8 * uOpenLamp) * uScreenFactor * uLightColor.xyz;\n"
		"  gl_FragColor.w = 1.0;\n" 
		"}\n";

	static const char mFragmentShaderLightMap[] =
#ifndef IS_PC
			"precision mediump float;\n"
#endif
		"varying vec2 vTextureCoord;\n"
		"varying float vDiffuse;\n"
		"uniform sampler2D sTexture;\n"
		"uniform float uScreenFactor;\n"
		"uniform float uOpenLamp;\n"
		"uniform vec3 uLightColor;\n"
		"void main() {\n"
		"  gl_FragColor = texture2D(sTexture, vTextureCoord);\n"
		"  gl_FragColor.xyz *= vDiffuse * uScreenFactor * (uLightColor.xyz + vec3(1,1,1) * gl_FragColor.w * uOpenLamp);\n"
		"}\n";

	/*static const char mFragmentShaderObs[] =
		"precision mediump float;\n"      
		"varying vec2 vTextureCoord;\n" 
		"varying float vDiffuse;\n"  
		"uniform sampler2D sTexture;\n"
		"uniform float uScreenFactor;\n"
		"uniform vec3 uLightColor;\n"
		"uniform float uOpen;\n"   		
		"void main() {\n"     
		"  gl_FragColor = texture2D(sTexture, vTextureCoord);\n"
		"  float lamp = gl_FragColor.y;\n"
		"  float closedlamp = gl_FragColor.z;\n"
		"  gl_FragColor.y = gl_FragColor.x;\n"
		"  gl_FragColor.z = gl_FragColor.x;\n"
		"  gl_FragColor.x += closedlamp * 0.65;\n"
		"  gl_FragColor.xyz *= vDiffuse * uScreenFactor * uLightColor.xyz;\n"
		"  gl_FragColor.x += uOpen * lamp;\n" 
		"  gl_FragColor.y += uOpen * lamp * 0.25;\n" 
		"}\n";*/

	static const char mFragmentShaderObs[] =
#ifndef IS_PC
			"precision mediump float;\n"
#endif
		"varying vec2 vTextureCoord;\n"
		"varying float vDiffuse;\n"
		"uniform sampler2D sTexture;\n"
		"uniform float uScreenFactor;\n"
		"uniform vec3 uLightColor;\n"
		"uniform float uOpen;\n"
		"void main() {\n"
		"  vec4 tcolor = texture2D(sTexture, vTextureCoord);\n"
		"  float lamp = tcolor.y;\n"
		"  float closedlamp = tcolor.z;\n"
		"  gl_FragColor.y = tcolor.x;\n"
		"  gl_FragColor.z = tcolor.x;\n"
		"  gl_FragColor.x = tcolor.x;\n"
		"  gl_FragColor.w = 1.0;\n"
		"  gl_FragColor.x += (closedlamp * 0.65);\n"
		"  gl_FragColor.xyz *= vDiffuse * uScreenFactor * uLightColor.xyz;\n"
		"  gl_FragColor.x += uOpen * lamp;\n"
		"  gl_FragColor.y += uOpen * lamp * 0.25;\n"
		"}\n";

	static const char mFragmentShaderReceiveShadow[] =
#ifndef IS_PC
			"precision mediump float;\n"
#endif
		"varying vec2 vTextureCoord;\n"
		"varying float vDiffuse;\n"
		"uniform sampler2D sTexture;\n"
		"uniform float uScreenFactor;\n"
		"uniform vec3 uLightColor;\n"
		"uniform sampler2D sTexture2;\n"
        "varying float vAmbient;\n"
		"varying vec4 vShadowTexCoord;\n"
		"void main() {\n"
		"  vec2 stc = vShadowTexCoord.xy / vec2(vShadowTexCoord.w, vShadowTexCoord.w);\n"
		"  float vfDepth = texture2D(sTexture2, vec2(stc.x,stc.y)).x;\n"
		"  float dif = min(1.0, vDiffuse * vfDepth + (1.0 - vfDepth) * vAmbient);\n"
		"  gl_FragColor = texture2D(sTexture, vTextureCoord);\n"
		"  gl_FragColor.xyz *= dif * uScreenFactor * uLightColor.xyz;\n"
		"}\n";

		static const char mFragmentShaderDoubleLightReceiveShadow[] =
#ifndef IS_PC
			"precision mediump float;\n"
#endif
		"varying vec2 vTextureCoord;\n"
		"uniform sampler2D sTexture;\n"
		"uniform float uScreenFactor;\n"
		"uniform vec3 uLightDir;\n"
		"uniform vec3 uLightColor;\n"
		"uniform float uAmbient;\n"
		"uniform sampler2D sTexture3;\n"
       	"varying vec4 vShadowTexCoord;\n"
		"varying mat3 vTanMatrix;\n"
		"varying vec3 vEyeVector;\n"
			// Same shared PBR-ish BRDF as the player/hair/menu-prop shaders (Fresnel-Schlick + GGX specular, energy-conserving diffuse).
		"vec3 pbrLit(vec3 albedo, vec3 N, vec3 V, vec3 L, vec3 lightColor, float ambient, float roughness, float f0) {\n"
		"  float nDotV = max(dot(N, V), 0.001);\n"
		"  float nDotL = max(dot(N, L), 0.0);\n"
		"  vec3 h = normalize(V + L);\n"
		"  float nDotH = max(dot(N, h), 0.0);\n"
		"  float a = roughness * roughness;\n"
		"  float a2 = a * a;\n"
		"  float ggxDenom = nDotH * nDotH * (a2 - 1.0) + 1.0;\n"
		"  float ggxD = a2 / (3.14159265 * ggxDenom * ggxDenom);\n"
		"  float k = (roughness + 1.0) * (roughness + 1.0) * 0.125;\n"
		"  float geoG = (nDotV / (nDotV * (1.0 - k) + k)) * (nDotL / (nDotL * (1.0 - k) + k));\n"
		"  float fresnel = f0 + (1.0 - f0) * pow(1.0 - nDotV, 5.0);\n"
		"  float spec = (ggxD * geoG * fresnel) / max(4.0 * nDotV * nDotL, 0.001);\n"
		"  vec3 diffuse = albedo * (1.0 - fresnel) * ((nDotL + ambient) * lightColor);\n"
		"  return diffuse + vec3(spec) * lightColor;\n"
		"}\n"
		"void main() {\n"
		"  vec3 N = normalize(vTanMatrix[2]);\n" // bump map removed - vTanMatrix's normal column is the plain surface normal
		"  vec3 V = -vEyeVector;\n"
		"  if (dot(N, V) < 0.0) N = -N;\n"
		"  vec3 L = -uLightDir;\n"
		"  vec4 albedoTex = texture2D(sTexture, vTextureCoord);\n"
		"  vec3 lit = pbrLit(albedoTex.xyz, N, V, L, uLightColor, uAmbient, 0.7, 0.02);\n"
		"  vec3 ambientOnly = albedoTex.xyz * uAmbient * uLightColor;\n"
		"  vec2 stc = vShadowTexCoord.xy / vec2(vShadowTexCoord.w, vShadowTexCoord.w);\n"
		"  float vfDepth = texture2D(sTexture3, vec2(stc.x,stc.y)).x;\n"
		"  gl_FragColor = vec4(mix(ambientOnly, lit, vfDepth), albedoTex.w);\n"
		"  gl_FragColor.xyz *= uScreenFactor;\n"
		"}\n";



		static const char mVertexShaderStaticAndDynamicReceiveShadow[] =
		"uniform mat4 uMVPMatrix;\n"
		"uniform mat4 uLVPMatrix;\n"
		"uniform mat4 uLVPMatrix2;\n"
		"uniform mat4 uMMatrix;\n"	
		"uniform vec3 uEyePos;\n"
		"attribute vec4 aPosition;\n"
		"attribute vec3 aNormal;\n"
		"attribute vec2 aTextureCoord;\n"
		"varying vec2 vTextureCoord;\n"
		"varying float vDiffuse;\n"
		"varying vec4 vShadowTexCoord;\n"
		"varying vec4 vShadowTexCoord2;\n"
		"varying vec3 vEyeVector;\n"
		"void main() {\n"
		"	const mat4 biasMat = mat4(0.5, 0.0, 0.0, 0.0,\n"
		"	0.0, 0.5, 0.0, 0.0,\n"
		"	0.0, 0.0, 1.0, 0.0,\n"
		"	0.5, 0.5, 0.0, 1.0);\n"
		"	vShadowTexCoord = uLVPMatrix * uMMatrix * aPosition;\n"
		"	vShadowTexCoord = biasMat * vShadowTexCoord;\n"
		"	vShadowTexCoord2 = uLVPMatrix2 * uMMatrix * aPosition;\n"
		"	vShadowTexCoord2 = biasMat * vShadowTexCoord2;\n"
		"  gl_Position = uMVPMatrix * aPosition;\n"
		"  vTextureCoord = aTextureCoord;\n"
     	"  vec4 normal = vec4(aNormal.x, aNormal.y, aNormal.z, 0.0); \n"
		"  normal = normalize(uMMatrix * normal);\n"
		"  vec4 pos = uMMatrix * aPosition;\n"
		"  vEyeVector = normalize( vec3(pos.x - uEyePos.x, pos.y - uEyePos.y, pos.z - uEyePos.z) );\n"	
		"}\n";

		static const char mVertexShaderStaticReceiveShadow[] =
		"uniform mat4 uMVPMatrix;\n"
		"uniform mat4 uLVPMatrix2;\n"
		"uniform mat4 uMMatrix;\n"	
		"uniform vec3 uEyePos;\n"
		"attribute vec4 aPosition;\n"
		"attribute vec3 aNormal;\n"
		"attribute vec2 aTextureCoord;\n"
		"varying vec2 vTextureCoord;\n"
		"varying float vDiffuse;\n"
		"varying vec4 vShadowTexCoord2;\n"
		"varying vec3 vEyeVector;\n"
		"void main() {\n"
		"	const mat4 biasMat = mat4(0.5, 0.0, 0.0, 0.0,\n"
		"	0.0, 0.5, 0.0, 0.0,\n"
		"	0.0, 0.0, 1.0, 0.0,\n"
		"	0.5, 0.5, 0.0, 1.0);\n"
		"	vShadowTexCoord2 = uLVPMatrix2 * uMMatrix * aPosition;\n"
		"	vShadowTexCoord2 = biasMat * vShadowTexCoord2;\n"
		"  gl_Position = uMVPMatrix * aPosition;\n"
		"  vTextureCoord = aTextureCoord;\n"
     	"  vec4 normal = vec4(aNormal.x, aNormal.y, aNormal.z, 0.0); \n"
		"  normal = normalize(uMMatrix * normal);\n"
		"  vec4 pos = uMMatrix * aPosition;\n"
		"  vEyeVector = normalize( vec3(pos.x - uEyePos.x, pos.y - uEyePos.y, pos.z - uEyePos.z) );\n"	
		"}\n";

		static const char mFragmentShaderStaticAndDynamicReceiveShadow[] =
#ifndef IS_PC
			"precision mediump float;\n"
#endif
		"varying vec2 vTextureCoord;\n"
		"uniform sampler2D sTexture;\n"
		"uniform float uScreenFactor;\n"
		"uniform vec3 uLightColor;\n"
		"uniform vec3 uLightDir;\n"
		"uniform float uAmbient;\n"
		"uniform sampler2D sTexture2;\n"
		"uniform sampler2D sTexture3;\n"
		"uniform sampler2D sTexture4;\n"
		"uniform sampler2D sTexture5;\n"
        "varying float vAmbient;\n"
		"varying vec4 vShadowTexCoord;\n"
		"varying vec4 vShadowTexCoord2;\n"
		"varying vec3 vEyeVector;\n"
		"void main() {\n"
		"  vec3 normalMap = texture2D(sTexture4, vTextureCoord).xyz;\n"
		"  float specMap = texture2D(sTexture5, vTextureCoord).x;\n"
		"  vec3 normal = normalize(vec3((normalMap.x - 0.5) * 2.0, (normalMap.z - 0.5) * 2.0, (normalMap.y - 0.5) * 2.0)); \n"
		"  float diffuse = max(dot(normal.xyz, -uLightDir), 0.0) * (1.0 - uAmbient) + uAmbient;\n"
		"  vec3 r = reflect( uLightDir, normal.xyz );\n"
		"  vec2 stc = vShadowTexCoord.xy / vec2(vShadowTexCoord.w, vShadowTexCoord.w);\n"
		"  vec2 stc2 = vShadowTexCoord2.xy / vec2(vShadowTexCoord2.w, vShadowTexCoord2.w);\n"
		"  float vfDepth = texture2D(sTexture2, vec2(stc.x,stc.y)).x;\n"
		"  vfDepth = min(vfDepth, texture2D(sTexture3, vec2(stc2.x,stc2.y)).x);\n"
		"  float dif = min(1.0, diffuse * vfDepth + (1.0 - vfDepth) * uAmbient);\n"
		"  float specular = min(pow(max(dot(r, -vEyeVector), 0.0), 2.0) * vfDepth * specMap, 0.15);\n"
		"  gl_FragColor = texture2D(sTexture, vTextureCoord);\n"
		"  gl_FragColor.xyz *= dif * uLightColor.xyz;\n"
		"  gl_FragColor.xyz += (specular * (diffuse) * vec3(1.0 , 1.0, 1.0));\n"
		"  gl_FragColor.xyz *=  uScreenFactor;\n"
		"}\n";

		static const char mFragmentShaderStaticReceiveShadow[] =
#ifndef IS_PC
			"precision mediump float;\n"
#endif
		"varying vec2 vTextureCoord;\n"
		"uniform sampler2D sTexture;\n"
		"uniform float uScreenFactor;\n"
		"uniform vec3 uLightColor;\n"
		"uniform vec3 uLightDir;\n"
		"uniform float uAmbient;\n"
		"uniform sampler2D sTexture2;\n"
		"uniform sampler2D sTexture3;\n"
		"uniform sampler2D sTexture4;\n"
        "varying float vAmbient;\n"
		"varying vec4 vShadowTexCoord2;\n"
		"varying vec3 vEyeVector;\n"
		"void main() {\n"
		"  vec3 normalMap = texture2D(sTexture3, vTextureCoord).xyz;\n"
		"  float specMap = texture2D(sTexture4, vTextureCoord).x;\n"
		"  vec3 normal = normalize(vec3((normalMap.x - 0.5) * 2.0, (normalMap.z - 0.5) * 2.0, (normalMap.y - 0.5) * 2.0)); \n"
		"  float diffuse = max(dot(normal.xyz, -uLightDir), 0.0) * (1.0 - uAmbient) + uAmbient;\n"
		"  vec3 r = reflect( uLightDir, normal.xyz );\n"
		"  vec2 stc2 = vShadowTexCoord2.xy / vec2(vShadowTexCoord2.w, vShadowTexCoord2.w);\n"
		"  float vfDepth = texture2D(sTexture2, vec2(stc2.x,stc2.y)).x;\n"
		"  float dif = min(1.0, diffuse * vfDepth + (1.0 - vfDepth) * uAmbient);\n"
		"  float specular = min(pow(max(dot(r, -vEyeVector), 0.0), 2.0) * vfDepth * specMap, 0.15);\n"
		"  gl_FragColor = texture2D(sTexture, vTextureCoord);\n"
		"  gl_FragColor.xyz *= dif * uLightColor.xyz;\n"
		"  gl_FragColor.xyz += (specular * (diffuse) * vec3(1.0 , 1.0, 1.0));\n"
		"  gl_FragColor.xyz *=  uScreenFactor;\n"
		"}\n";


	static const char mFragmentShaderCastShadow[] =
#ifndef IS_PC
			"precision mediump float;\n"
#endif
			"void main() {\n"
			"  gl_FragColor = vec4(0.0, 0.0, 0.0, 1.0);\n"
			"}\n";

	static const char mFragmentShaderLowDiffuse[] =
#ifndef IS_PC
			"precision mediump float;\n"
#endif
			"varying vec2 vTextureCoord;\n"
			"varying float vDiffuse;\n"
			"uniform sampler2D sTexture;\n"
			"uniform float uScreenFactor;\n"
			"uniform vec3 uLightColor;\n"
			"void main() {\n"
			"  gl_FragColor = texture2D(sTexture, vTextureCoord);\n"
			"  gl_FragColor.xyz *= vDiffuse * 0.85 * uScreenFactor * uLightColor.xyz;\n"
			"}\n";


		
	static const char mFragmentShaderSkyBox[] =   
#ifndef IS_PC
			"precision mediump float;\n"
#endif     
		"varying vec3 vTextureCoord;\n" 
		"uniform samplerCube sTexture;\n"
		"uniform float uScreenFactor;\n"
		"uniform vec3 uLightColor;\n"
		"void main() {\n"     
		"  gl_FragColor = textureCube(sTexture, vTextureCoord);\n"
		"  gl_FragColor.xyz *= uScreenFactor * uLightColor.xyz;\n"
		"}\n";

	static const char mFragmentShaderLamp[] =
#ifndef IS_PC
			"precision mediump float;\n"
#endif
		"varying vec2 vTextureCoord;\n"
		"varying float vDiffuse;\n"
		"uniform sampler2D sTexture;\n"
		"uniform float uScreenFactor;\n"
		"uniform vec3 uLightColor;\n"
		"uniform float uOpenLamp;\n"
		"void main() {\n"
		"  gl_FragColor = texture2D(sTexture, vTextureCoord);\n"
		"  float lig = (1.0 - uOpenLamp) * vDiffuse + 1.5 * uOpenLamp;\n"
		"  vec3 ligC = (1.0 - uOpenLamp) * uLightColor.xyz + uLightColor.xyz * uOpenLamp;\n"
		"  gl_FragColor.xyz *= lig * uScreenFactor * ligC.xyz;\n"		
		//"  gl_FragColor.w = 0.0009;\n"		
		"}\n";

	static const char mFragmentShaderAlphaLamp[] =
#ifndef IS_PC
			"precision mediump float;\n"
#endif
		"varying vec2 vTextureCoord;\n"
		"varying float vDiffuse;\n"
		"uniform sampler2D sTexture;\n"
		"uniform float uScreenFactor;\n"
		"uniform vec3 uLightColor;\n"
		"uniform float uOpenLamp;\n"
		"void main() {\n"
		"  gl_FragColor = texture2D(sTexture, vTextureCoord);\n"
		"  float lig = min(1.0, vDiffuse + 1.0 * uOpenLamp * (1.0 - gl_FragColor.w));\n"
		"  vec3 ligC = uLightColor.xyz + uOpenLamp * (1.0 - gl_FragColor.w) * 1.25;\n"
		/*"  float avg = (gl_FragColor.x + gl_FragColor.y + gl_FragColor.z) / 2.25;\n"
		"  avg = max(0.0, (1.0 - avg));\n"
		"  gl_FragColor.xyz += vec3(0.6,0.6,0.6) * uOpenLamp * (1.0 - gl_FragColor.w) * avg;\n"
		"  gl_FragColor.x = min(gl_FragColor.x, 0.95 + (1.0 - uOpenLamp) + gl_FragColor.w * 0.05);\n"
		"  gl_FragColor.y = min(gl_FragColor.y, 0.95 + (1.0 - uOpenLamp) + gl_FragColor.w * 0.05);\n"
		"  gl_FragColor.z = min(gl_FragColor.z, 0.95 + (1.0 - uOpenLamp) + gl_FragColor.w * 0.05);\n"*/
		"  gl_FragColor.xyz *= lig * uScreenFactor * ligC.xyz;\n"
		"  gl_FragColor.w += (1.0 - uOpenLamp);\n"
		"}\n";
		
	
	static const char mFragmentShaderMetalic[] =   
#ifndef IS_PC
		"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n"
		"varying vec3 vTextureCoordCube;\n"
		"varying vec4 vCoord;\n"
		"varying vec2 vLightMapCoord;\n"
		"varying float vAmbient;\n"
		"varying float vDiffuse;\n"  
		"uniform sampler2D sTexture;\n"
		"uniform sampler2D sTexture2;\n"
		"uniform samplerCube sTexture3;\n"
		"uniform float uScreenFactor;\n"
		"uniform vec3 uLightColor;\n"
		"uniform vec4 uColor;\n"       
		"uniform float uNeonHeightEpsilon;\n"     
		"uniform vec4 uNeonColor;\n"   
		"void main() {\n"     
		"  vec4 lm = texture2D(sTexture2, vLightMapCoord);\n"
		"  float ambFactor = min(1.0, lm.x + 0.6);\n"
		"  float diffuse = min(1.0, vDiffuse * lm.x + vAmbient * ambFactor);\n"
		"  vec4 tColor = texture2D(sTexture, vTextureCoord);\n"
		"  vec4 reflectColor = textureCube(sTexture3, vTextureCoordCube);\n"
		"  vec3 cuscol = tColor.x * uColor.xyz;\n"
		"  vec3 col = cuscol.xyz * tColor.w + tColor.xyz * (1.0 - tColor.w);\n"
		"  float reflectFactor =  min(1.0, (tColor.w * 1.0) + (1.0 - tColor.w) * 0.2);\n"
		"  gl_FragColor.xyz = vec3(reflectColor.x, reflectColor.y, reflectColor.z) * reflectFactor + col;\n"
		"  gl_FragColor.w = 1.0;\n" 
		"  diffuse = diffuse * (0.9 - uColor.w) + ((reflectColor.x + reflectColor.y + reflectColor.z) / 3.0) * (0.1 + uColor.w);\n" 
		"  gl_FragColor.xyz *= diffuse * uScreenFactor * uLightColor.xyz;\n"
		"  float neonFactor = (uNeonHeightEpsilon - min(vCoord.y, uNeonHeightEpsilon)) * (1.0 / uNeonHeightEpsilon);\n"		
		"  neonFactor *= neonFactor;\n"		
		"  neonFactor = min(uNeonColor.w, neonFactor);\n"	
		"  gl_FragColor.xyz += neonFactor * uNeonColor.xyz;\n"
		"  gl_FragColor.xyz = min (vec3(1.0 - uColor.w, 1.0 - uColor.w, 1.0 - uColor.w), gl_FragColor.xyz);\n"
		"}\n";


	static const char mVertexShaderSigns[] =	
		"uniform mat4 uMVPMatrix;\n"   
		"uniform mat4 uMMatrix;\n"
		"uniform vec3 uLightDir;\n"
		"uniform float uAmbient;\n"
		"uniform float uTime;\n"
		"attribute vec4 aPosition;\n"   
		"attribute vec3 aNormal;\n"
		"attribute vec2 aTextureCoord;\n"   
		"varying vec2 vTextureCoord;\n"   
		"varying float vDiffuse;\n"  
		"void main() {\n" 
		"  vec4 ppos = aPosition;\n"  
		"  ppos.x = ppos.x * 1.25;\n"  
		"  ppos.z = ppos.z * 1.5 + 0.5;\n"  
		"  gl_Position = uMVPMatrix * ppos;\n"  
		"  vTextureCoord = aTextureCoord;\n"
		"  vTextureCoord.x = aTextureCoord.x - uTime;\n"
		"  vec4 normal = vec4(aNormal.x, aNormal.y, aNormal.z, 0.0); \n"
		"  normal = normalize(uMMatrix * normal);\n"
		"  vDiffuse = min(1.0, max(dot(normal.xyz, -uLightDir), 0.0) + uAmbient);\n"
		"}\n"; 

	static const char mVertexShaderRiver[] =
		"uniform mat4 uMVPMatrix;\n"   
		"uniform mat4 uMMatrix;\n"
		"uniform vec4 uLightMapCoords;\n"			
		"attribute vec4 aPosition;\n"   
		"attribute vec3 aNormal;\n"
		"attribute vec2 aTextureCoord;\n"   		
		"varying vec2 vTextureCoord;\n"
		"varying vec2 vLightMapCoord;\n" 
		"varying vec4 vCoord;\n"
		"varying vec3 vNormal;\n"
		"void main() {\n" 
		"  gl_Position = uMVPMatrix * aPosition;\n"  		
		"  vCoord = aPosition;\n"
		"  vNormal = aNormal;\n"
		"  vec4 pos = uMMatrix * aPosition;\n"
		"  vTextureCoord = aTextureCoord;\n"
		"  vLightMapCoord.x = (pos.x - uLightMapCoords.x) / uLightMapCoords.z;\n"
		"  vLightMapCoord.y = 1.0 - (pos.z - uLightMapCoords.y) / uLightMapCoords.w;\n"
		"}\n"; 

	static const char mVertexShaderAsphaltRoad[] =
		"uniform mat4 uMVPMatrix;\n"   
		"uniform mat4 uMMatrix;\n"
		"uniform vec3 uLightDir;\n"
		"uniform vec4 uLightMapCoords;\n"
		"uniform float uAmbient;\n"
		"attribute vec4 aPosition;\n"   
		"attribute vec3 aNormal;\n"
		"attribute vec2 aTextureCoord;\n"   
		"varying vec2 vTextureCoord;\n"
		"varying vec2 vTextureCoord2;\n"
		"varying vec2 vLightMapCoord;\n"
		"varying float vDiffuse;\n"
		"varying float vAmbient;\n"
#ifndef IS_PC		
		"varying highp vec4 vCoord;\n"
#else
		"varying vec4 vCoord;\n"
#endif 
		"void main() {\n"
		"  gl_Position = uMVPMatrix * aPosition;\n"  
		"  vCoord = aPosition;\n"
		"  vTextureCoord = aTextureCoord;\n"
		"  vTextureCoord2 = aTextureCoord * vec2(2.0, 2.0);\n"
		"  vec4 normal = vec4(aNormal.x, aNormal.y, aNormal.z, 0.0); \n"
		"  normal = normalize(uMMatrix * normal);\n"
		"  vDiffuse = min(1.0, max(dot(normal.xyz, -uLightDir), 0.0));\n"
		"  vAmbient = uAmbient;\n"
		"  vLightMapCoord.x = (aPosition.x - uLightMapCoords.x) / uLightMapCoords.z;\n"
		"  vLightMapCoord.y = 1.0 - (aPosition.z - uLightMapCoords.y) / uLightMapCoords.w;\n"
		"}\n"; 

		static const char mFragmentShaderTeamPicture[] =   
#ifndef IS_PC
			"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n" 
		"varying float vDiffuse;\n"  
		"uniform sampler2D sTexture;\n"
		"uniform sampler2D sTexture2;\n"
		"uniform float uScreenFactor;\n"
		"uniform vec3 uLightColor;\n"
		"uniform vec3 uShirtColor;\n"
		"uniform vec3 uShortColor;\n"
		"uniform vec3 uSockColor;\n"
		"void main() {\n"     
		"  vec4 infocolor = texture2D(sTexture2, vTextureCoord);\n"
		"  vec4 imagecolor = texture2D(sTexture, vTextureCoord);\n" 
		"  gl_FragColor = imagecolor;\n" 
		"  if (infocolor.z > 0.003)\n" 
		"  gl_FragColor.xyz *= uShirtColor;\n" 
		"  else if (infocolor.x > 0.003)\n" 
		"  gl_FragColor.xyz *= uShortColor;\n" 
		"  else if (infocolor.y > 0.003)\n" 
		"  gl_FragColor.xyz *= uSockColor;\n" 
		"  gl_FragColor.xyz *= vDiffuse * uScreenFactor * uLightColor.xyz;\n"
		"}\n";

	static const char mFragmentShaderRiver[] =   
#ifndef IS_PC
		"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n"
		"varying vec4 vCoord;\n"
		"varying vec2 vLightMapCoord;\n"
		"varying vec3 vNormal;\n"
		"uniform sampler2D sTexture;\n"
		"uniform sampler2D sTexture2;\n"
		"uniform samplerCube sTexture3;\n"
		"uniform float uScreenFactor;\n"
		"uniform vec3 uLightColor;\n"
		"uniform vec3 uEyePos;\n"
		"uniform float uAmbient;\n"
		"uniform vec3 uLightDir;\n"	
		"void main() {\n"     
		"  vec4 lm = texture2D(sTexture2, vLightMapCoord);\n"
		"  vec4 normalColor = texture2D(sTexture, vTextureCoord);\n"
		"  normalColor = normalColor - vec4(0.5,0.35,0.5,0.4);\n"
		//"  normalColor.y = normalColor.y * vNormal.y;\n" // this is fake
	//	"  normalColor = normalColor * vec4(2.0,2.0,2.0,2.0);\n"
		"  normalColor.xyz = normalize(normalColor.xyz );\n"
		"  float ambFactor = min(1.0, lm.x + 0.6);\n"
		"  float diffuseC = min(1.0, max(dot(normalColor.xyz, -uLightDir), 0.0));\n"
		"  float diffuse = min(1.0, diffuseC * lm.x + uAmbient * ambFactor);\n"

		"  vec3 u = normalize( vec3(vCoord.x - uEyePos.x, vCoord.y - uEyePos.y, vCoord.z - uEyePos.z) );\n"
		"  vec3 n = normalize( vec3(normalColor.x, normalColor.y, normalColor.z) );\n"
		"  vec3 r = reflect( u, n );\n"	

		//if you choose better texture you dont need to swap
		"  r.y = max(r.y, -r.y);\n"	
		"  r.z = max(r.z, -r.z);\n"	
		
		"  vec4 reflectColor = textureCube(sTexture3, r);\n"
		"  vec3 col = vec3(0.1,0.2,0.3);\n"
		"  gl_FragColor.xyz = vec3(reflectColor.x, reflectColor.y, reflectColor.z) * 0.8 + col ;\n"
		"  gl_FragColor.w = 1.0;\n" 
		"  gl_FragColor.xyz *= diffuse * uScreenFactor * uLightColor.xyz;\n"
			"}\n";

    

	// OK
	static const char mFragmentShaderSurface[] =   
#ifndef IS_PC
			"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n" 
		"uniform sampler2D sTexture;\n"  
		"uniform float uScreenFactor;\n"      
		"void main() {\n"     
		"  gl_FragColor = texture2D(sTexture, vTextureCoord);\n"  
		"  gl_FragColor.xyz *= uScreenFactor;\n"
		"}\n"; 

		// OK
	static const char mFragmentShaderColorBlendSurface[] =   
#ifndef IS_PC
			"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n" 
		"uniform sampler2D sTexture;\n"  
		"uniform float uScreenFactor;\n"      
		"void main() {\n"     
		"  gl_FragColor = texture2D(sTexture, vTextureCoord);\n"  
		"  gl_FragColor.xyz *= uScreenFactor;\n"
		"  gl_FragColor.w = gl_FragColor.x;\n"
		"}\n"; 

	// OK
	static const char mFragmentShaderColoredSurface[] =   
#ifndef IS_PC
			"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n" 
		"uniform sampler2D sTexture;\n"  
		"uniform vec4 uColor;\n"     
		"uniform float uScreenFactor;\n"      
		"void main() {\n"     
		"  gl_FragColor = texture2D(sTexture, vTextureCoord);\n"  
		"  gl_FragColor.xyzw *= uColor.xyzw;\n"
		"  gl_FragColor.xyz *= uScreenFactor;\n"			
		"}\n"; 

	static const char mFragmentShaderDefaultAvatarSurface[] =   
#ifndef IS_PC
		"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n" 
		"uniform sampler2D sTexture;\n"  
		"uniform vec3 uColor;\n"     
		"uniform float uScreenFactor;\n"      
		"void main() {\n"     
		"  gl_FragColor = texture2D(sTexture, vTextureCoord);\n"  
		"  gl_FragColor.xyz *= uColor.xyz;\n"
		"  gl_FragColor.xyz *= uScreenFactor;\n"			
		"}\n"; 

	static const char mFragmentShaderDust[] =   
#ifndef IS_PC
		"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n" 
		"uniform sampler2D sTexture;\n"  
		"uniform float uScreenFactor;\n"      
		"uniform float uLife;\n"
		"uniform vec3 uColor;\n"
		"void main() {\n"     
		"  gl_FragColor = texture2D(sTexture, vTextureCoord);\n"  
		"  gl_FragColor.xyz = uColor;\n"
		"  gl_FragColor.xyz *= uScreenFactor;\n"
		"  gl_FragColor.w *= uLife;\n"
		"}\n"; 

	static const char mFragmentShaderSpark[] =   
#ifndef IS_PC
		"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n" 
		"uniform sampler2D sTexture;\n"  
		"uniform float uScreenFactor;\n"      
		"uniform float uLife;\n"
		"uniform vec3 uColor;\n"
		"void main() {\n"     
		"  gl_FragColor = texture2D(sTexture, vTextureCoord);\n" 
		"  gl_FragColor.w = gl_FragColor.x;\n"
		"  gl_FragColor.xyz = uColor;\n"		
		"  gl_FragColor.xyz *= uScreenFactor;\n"
		"  gl_FragColor.w *= uLife;\n"
		"}\n"; 


	//OK
	static const char mFragmentShaderFont[] =   
#ifndef IS_PC
			"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n"  
		"uniform sampler2D sTexture;\n" 
		"uniform float uScreenFactor;\n"         
		"void main() {\n"      
		"  vec4 color = texture2D(sTexture, vTextureCoord);\n"   
		"  gl_FragColor = vec4(color.x, color.x, color.x, color.x);\n"  
		"  gl_FragColor.xyz *= uScreenFactor;\n"
		"}\n"; 

	static const char mFragmentShaderColoredFont[] =
#ifndef IS_PC
			"precision mediump float;\n"
#endif
			"varying vec2 vTextureCoord;\n"
			"uniform sampler2D sTexture;\n"
			"uniform vec4 uColor;\n"
			"uniform float uScreenFactor;\n"
			"uniform float reserved1;\n"
			"void main() {\n"
			"  vec4 color = texture2D(sTexture, vTextureCoord);\n"
			"  color.y = reserved1 + (1.0 - reserved1) * color.y;\n"
			"  color.z = reserved1 + (1.0 - reserved1) * color.z;\n"
			"  gl_FragColor = vec4(color.x * uColor.x, color.y * uColor.y, color.z * uColor.z, color.x * uColor.w);\n"
			"  gl_FragColor.xyz *= uScreenFactor;\n"
			"}\n";

	//OK
	static const char mFragmentShaderNoLight[] =   
#ifndef IS_PC
			"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n"  
		"uniform sampler2D sTexture;\n" 
		"uniform float uScreenFactor;\n"       
		"void main() {\n"      
		"  gl_FragColor = texture2D(sTexture, vTextureCoord);\n" 
		"  gl_FragColor.xyz *= uScreenFactor;\n"
		"}\n";    

		static const char mFragmentShaderNets[] =
#ifndef IS_PC
			"precision mediump float;\n"
#endif
		"varying vec2 vTextureCoord;\n"
		"uniform sampler2D sTexture;\n"
		"uniform float uScreenFactor;\n"
		"void main() {\n"
		"  gl_FragColor = texture2D(sTexture, vTextureCoord);\n"
		"  gl_FragColor.xyz *= 0.4;\n"
		"  gl_FragColor.xyz = vec3(0.6, 0.6, 0.6);\n"
		"  gl_FragColor.xyz *= uScreenFactor;\n"
		"}\n";

	static const char mFragmentShaderSign[] =   
#ifndef IS_PC
		"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n" 
		"varying float vDiffuse;\n" 
		"uniform sampler2D sTexture;\n" 
		"uniform float uScreenFactor;\n" 
		"uniform vec3 uSignColor;\n" 		
		"void main() {\n"      
		"  gl_FragColor = texture2D(sTexture, vTextureCoord);\n" 
		"  gl_FragColor.xyz *= uSignColor;\n"
		"  gl_FragColor.xyz *= uScreenFactor;\n"
		"}\n"; 

	static const char mFragmentShaderNeon[] =   
#ifndef IS_PC
		"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n"  
		"uniform sampler2D sTexture;\n" 
		"uniform float uScreenFactor;\n"       
		"uniform vec4 uColor;\n"    
		"void main() {\n"      
		"  gl_FragColor = texture2D(sTexture, vTextureCoord);\n"	
		"  float center = gl_FragColor.z;\n"
		"  vec3 invC = vec3(1,1,1) - uColor.xyz;\n"
		"  gl_FragColor.xyz = center * invC + gl_FragColor.x * uColor.xyz;\n"	
		"  gl_FragColor.xyz *= uScreenFactor;\n"		
		"  gl_FragColor.w = gl_FragColor.w * uColor.w + center * 0.2;\n"
		"}\n";  

	static const char mFragmentShaderFlame[] =
#ifndef IS_PC
			"precision mediump float;\n"
#endif
		"varying vec2 vTextureCoord;\n"
		"uniform sampler2D sTexture;\n"
		"uniform float uScreenFactor;\n"
		"uniform float uTecnique;\n"
		"void main() {\n"
		"  vec4 color = texture2D(sTexture, vTextureCoord);\n"
		"  gl_FragColor.x = color.x ;\n"
		"  gl_FragColor.y = color.y;\n"
		"  gl_FragColor.z = color.z + color.y * 0.25;\n"
		"  gl_FragColor.w = color.x;\n"
		"  if (uTecnique > 0.5)\n"
		"  {\n"
		//"  gl_FragColor.x = color.y;\n"
		//"  gl_FragColor.y = color.z + color.y * 0.25;\n"
		//"  gl_FragColor.z = color.x;\n"
		"  gl_FragColor.x = color.z + color.y * 0.25;\n"
		"  gl_FragColor.y = color.y;\n"
		"  gl_FragColor.z = color.x;\n"
		"  }\n"
		"  gl_FragColor.xyz *= uScreenFactor;\n"
		"}\n";



		
	// Game Specific Shader

		static const char mVertexShaderStad[] =	
		"uniform mat4 uMVPMatrix;\n"   
		"uniform mat4 uMMatrix;\n"
		"uniform vec3 uLightDir;\n"
		"uniform float uAmbient;\n"
		"attribute vec4 aPosition;\n"   
		"attribute vec3 aNormal;\n"
		"attribute vec2 aTextureCoord;\n"  
		"varying vec3 vPos;\n"   
		"varying vec2 vTextureCoord;\n"   
		"varying float vDiffuse;\n"  
		"void main() {\n" 
		"  vPos = aPosition.xyz;\n"  
		"  gl_Position = uMVPMatrix * aPosition;\n"  
		"  vTextureCoord = aTextureCoord;\n"
		"  vec4 normal = vec4(aNormal.x, aNormal.y, aNormal.z, 0.0); \n"
		"  normal = normalize(uMMatrix * normal);\n"		
		"  vDiffuse = min(1.0, max(dot(normal.xyz, -uLightDir), 0.0) + uAmbient);\n"
		"}\n"; 


		static const char mFragmentShaderStad[] =   
#ifndef IS_PC
			"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n" 
		"varying float vDiffuse;\n"
		"varying vec3 vPos;\n"
		"uniform sampler2D sTexture;\n"
		"uniform float uScreenFactor;\n"
		"uniform vec3 uLightColor;\n"
		"void main() {\n"    
		"  float diffuseFactor = min(max(((13.0 - 4.0) - (vPos.y - 4.0)) / (13.0 - 4.0), 0.0), 1.0);\n"
		"  diffuseFactor = diffuseFactor * diffuseFactor * 0.75 + 0.25;\n"
		"  gl_FragColor = texture2D(sTexture, vTextureCoord);\n" 
		"  gl_FragColor.xyz *= diffuseFactor * vDiffuse * uScreenFactor * uLightColor.xyz;\n"
		"}\n";

	static const char mVertexShaderNormalMap[] =
				"uniform mat4 uMVPMatrix;\n"
				"uniform mat4 uMMatrix;\n"
				"uniform vec3 uEyePos;\n"
				"attribute vec4 aPosition;\n"
				"attribute vec3 aNormal;\n"
				"attribute vec2 aTextureCoord;\n"
				"attribute vec3 aTangent;\n"
				"attribute vec3 aBiNormal;\n"
				"varying vec2 vTextureCoord;\n"
				"varying vec3 vEyeVector;\n"
                "varying mat4 vMMatrix;\n"
				"varying mat3 vTanMatrix;\n"
				"void main() {\n"
				"	vTanMatrix= mat3(aTangent.x, aTangent.y, aTangent.z,\n"
				"	aBiNormal.x, aBiNormal.y, aBiNormal.z,\n"
				"	aNormal.x, aNormal.y, aNormal.z);\n"
				"  gl_Position = uMVPMatrix * aPosition;\n"
				"  vec4 pos = uMMatrix * aPosition;\n"
				"  vEyeVector = normalize( vec3(pos.x - uEyePos.x, pos.y - uEyePos.y, pos.z - uEyePos.z) );\n"
				"  vTextureCoord = aTextureCoord;\n"
                "  vMMatrix = uMMatrix;\n"
				"}\n";

	static const char mFragmentShaderNormalMap[] =
#ifndef IS_PC
			"precision mediump float;\n"
#endif
			"varying vec2 vTextureCoord;\n"
			"varying vec3 vEyeVector;\n"
			"uniform sampler2D sTexture;\n"
			"uniform sampler2D sTexture2;\n"
			"uniform float uScreenFactor;\n"
			"uniform vec3 uLightColor;\n"
			"uniform vec3 uLightDir;\n"
			"uniform float uAmbient;\n"
			"varying mat4 vMMatrix;\n"
			"varying mat3 vTanMatrix;\n"
			"void main() {\n"
			"  vec4 normalMap = texture2D(sTexture2, vTextureCoord);\n"
			"  vec4 normal = vec4((normalMap.x - 0.5) * 2.0, (normalMap.y - 0.5) * 2.0, (normalMap.z - 0.5) * 2.0, 0.0); \n"
			"  normal.xyz = normalize( vTanMatrix * normal.xyz);\n"
			"  float diffuse = max(dot(normal.xyz, -uLightDir), 0.0);\n"
			//"  vec3 r = reflect( uLightDir, normal.xyz );\n"
			//"  float specular = pow(max(dot(r, -vEyeVector), 0.0), 2.0) * diffuse;\n"
			"  diffuse = diffuse * (1.0 - uAmbient) + uAmbient * normalMap.w;\n"
			"  vec4 tColor = texture2D(sTexture, vTextureCoord);\n"
			"  gl_FragColor = tColor;\n"
			"  gl_FragColor.xyz *= diffuse * uLightColor.xyz;\n"
			//"  gl_FragColor.xyz += specular * uLightColor.xyz;\n"
			"  gl_FragColor.xyz *= uScreenFactor;\n"
            "}\n";
	
		static const char mFragmentShaderColoredNormalMap[] =
#ifndef IS_PC
			"precision mediump float;\n"
#endif
			"varying vec2 vTextureCoord;\n"
			"varying vec3 vEyeVector;\n"
			"uniform sampler2D sTexture;\n"
			"uniform sampler2D sTexture2;\n"
			"uniform float uScreenFactor;\n"
			"uniform vec3 uColor;\n"
			"uniform vec3 uLightColor;\n"
			"uniform vec3 uLightDir;\n"
			"uniform float uAmbient;\n"
			"varying mat4 vMMatrix;\n"
			"varying mat3 vTanMatrix;\n"
				// Same shared PBR-ish BRDF as the player shader (Fresnel-Schlick + GGX specular, energy-conserving diffuse).
			"vec3 pbrLit(vec3 albedo, vec3 N, vec3 V, vec3 L, vec3 lightColor, float ambient, float roughness, float f0) {\n"
			"  float nDotV = max(dot(N, V), 0.001);\n"
			"  float nDotL = max(dot(N, L), 0.0);\n"
			"  vec3 h = normalize(V + L);\n"
			"  float nDotH = max(dot(N, h), 0.0);\n"
			"  float a = roughness * roughness;\n"
			"  float a2 = a * a;\n"
			"  float ggxDenom = nDotH * nDotH * (a2 - 1.0) + 1.0;\n"
			"  float ggxD = a2 / (3.14159265 * ggxDenom * ggxDenom);\n"
			"  float k = (roughness + 1.0) * (roughness + 1.0) * 0.125;\n"
			"  float geoG = (nDotV / (nDotV * (1.0 - k) + k)) * (nDotL / (nDotL * (1.0 - k) + k));\n"
			"  float fresnel = clamp(f0 + (1.0 - f0) * pow(1.0 - nDotV, 5.0), 0.0, 0.1);\n" // capped - hair diffuse was getting fully eclipsed at grazing angles
			"  float spec = (ggxD * geoG * fresnel) / max(4.0 * nDotV * nDotL, 0.001);\n"
			"  spec = min(spec, 0.03);\n" // hair is a single bump-mapped shell - without this cap grazing angles blow the GGX peak out to a hot spot
			"  vec3 diffuse = albedo * (1.0 - fresnel) * ((nDotL + ambient) * lightColor);\n"
			"  return diffuse + vec3(spec) * lightColor;\n"
			"}\n"
			"void main() {\n"
			"  vec4 normalMap = texture2D(sTexture2, vTextureCoord);\n"
			"  vec4 normal = vec4((normalMap.x - 0.5) * 2.0, (normalMap.y - 0.5) * 2.0, (normalMap.z - 0.5) * 2.0, 0.0); \n"
			"  normal.xyz = normalize( vTanMatrix * normal.xyz);\n"
			"  normal = normalize(vMMatrix * normal);\n"
			"  vec3 N = normal.xyz;\n"
			"  vec3 V = -vEyeVector;\n"
			"  if (dot(N, V) < 0.0) N = -N;\n" // hair renders two-sided - keep N facing the viewer
			"  vec3 L = -uLightDir;\n"
			"  float aoMask = normalMap.w * 0.5 + 0.5;\n" // artist-authored occlusion/shine mask in the normal map's alpha
			"  vec4 tColor = texture2D(sTexture, vTextureCoord);\n"
			"  vec3 albedo = tColor.xyz * uColor;\n"
			"  vec3 lit = pbrLit(albedo, N, V, L, uLightColor, uAmbient * aoMask * 1.5, 0.95, 0.003);\n"
			"  gl_FragColor = vec4(lit, tColor.w);\n"
			"  gl_FragColor.xyz *= uScreenFactor;\n"
            "}\n";


	// Game Specific Shader
	static const char mVertexShaderGarageMetal[] =
				"uniform mat4 uMVPMatrix;\n"
				"uniform mat4 uMMatrix;\n"
				"uniform vec3 uEyePos;\n"
				"attribute vec4 aPosition;\n"
				"attribute vec3 aNormal;\n"
				"attribute vec2 aTextureCoord;\n"
				"varying vec2 vTextureCoord;\n"
				"varying vec3 vEyeVector;\n"
				"varying vec3 vNormal;\n"
				"void main() {\n"
				"  gl_Position = uMVPMatrix * aPosition;\n"
				"  vec4 normal = vec4(aNormal.x, aNormal.y, aNormal.z, 0.0); \n"
				"  normal = normalize(uMMatrix * normal);\n"
				"  vNormal = vec3(normal.x, normal.y, normal.z);\n"
				"  vec4 pos = uMMatrix * aPosition;\n"
				"  vEyeVector = normalize( vec3(pos.x - uEyePos.x, pos.y - uEyePos.y, pos.z - uEyePos.z) );\n"
				"  vTextureCoord = aTextureCoord;\n"
				"}\n";


	static const char mFragmentShaderGarageMetal[] =
#ifndef IS_PC
			"precision mediump float;\n"
#endif
			"varying vec2 vTextureCoord;\n"
			"varying vec3 vEyeVector;\n"
			"varying vec3 vNormal;\n"
			"uniform sampler2D sTexture;\n"
			"uniform float uScreenFactor;\n"
			"uniform vec3 uLightColor;\n"
			"uniform vec3 uLightDir;\n"
			"uniform float uAmbient;\n"
			"uniform float uSpecular;\n"
			"void main() {\n"
			"  float diffuse = max(dot(vNormal.xyz, -uLightDir), 0.0) * (1.0 - uAmbient) + uAmbient;\n"
			"  vec3 r = reflect( uLightDir, vNormal.xyz );\n"
			"  float specular = max(dot(r, -vEyeVector), 0.0);\n"
			"  specular *= specular;\n"
			"  specular *= specular;\n"
			"  specular = min(specular, uSpecular);\n"
			"  vec4 tColor = texture2D(sTexture, vTextureCoord);\n"
			"  tColor.xyz *= vec3(0.85, 0.95, 1.0);\n"
			"  gl_FragColor.xyz = vec3(tColor.x + specular, tColor.y + specular, tColor.z + specular * 0.9);\n"
			"  gl_FragColor.w = 1.0;\n"
			"  gl_FragColor.xyz *= diffuse * uScreenFactor * uLightColor.xyz;\n"
			"}\n";

	static const char mVertexShaderNormalMapReceiveShadow[] =
				"uniform mat4 uMMatrix;\n"
				"uniform mat4 uMVPMatrix;\n"
				"uniform mat4 uLVPMatrix;\n"
				"uniform vec3 uEyePos;\n"
				"attribute vec4 aPosition;\n"
				"attribute vec3 aNormal;\n"
				"attribute vec2 aTextureCoord;\n"
				"varying vec2 vTextureCoord;\n"
				"varying vec3 vEyeVector;\n"
				"varying vec4 vShadowTexCoord;\n"
                "varying mat4 vMMatrix;\n"
				"void main() {\n"
				"	const mat4 biasMat = mat4(0.5, 0.0, 0.0, 0.0,\n"
				"	0.0, 0.5, 0.0, 0.0,\n"
				"	0.0, 0.0, 1.0, 0.0,\n"
				"	0.5, 0.5, 0.0, 1.0);\n"
				"	vShadowTexCoord = uLVPMatrix * uMMatrix * aPosition;\n"
				"	vShadowTexCoord = biasMat * vShadowTexCoord;\n"
				"  gl_Position = uMVPMatrix * aPosition;\n"
				"  vec4 normal = vec4(aNormal.x, aNormal.y, aNormal.z, 0.0); \n"
				"  normal = normalize(uMMatrix * normal);\n"
				"  vec4 pos = uMMatrix * aPosition;\n"
				"  vEyeVector = normalize( vec3(pos.x - uEyePos.x, pos.y - uEyePos.y, pos.z - uEyePos.z) );\n"
				"  vTextureCoord = aTextureCoord;\n"
                "  vMMatrix = uMMatrix;\n"
				"}\n";


	static const char mFragmentShaderGarageSurfaceReceiveShadow[] =
#ifndef IS_PC
			"precision mediump float;\n"
#endif
			"varying vec2 vTextureCoord;\n"
			"varying vec3 vEyeVector;\n"
			"varying vec4 vShadowTexCoord;\n"
			"uniform sampler2D sTexture;\n"
			"uniform sampler2D sTexture2;\n"
			"uniform sampler2D sTexture3;\n"
			"uniform float uScreenFactor;\n"
			"uniform vec3 uLightColor;\n"
			"uniform vec3 uSpecularLightDir;\n"
			"uniform float uAmbient;\n"
			"varying mat4 vMMatrix;\n"
			"void main() {\n"
			"  vec3 normalMap = texture2D(sTexture2, vTextureCoord).xyz;\n"
			"  float vfDepth = texture2DProj(sTexture3, vShadowTexCoord).x;\n"
			"  vec4 normal = vec4((normalMap.x - 0.5) * 2.0, (normalMap.z - 0.5) * 2.0, (normalMap.y - 0.5) * -2.0, 0.0); \n"
			"  normal = normalize(vMMatrix * normal);\n"
			"  float diffuse = max(dot(normal.xyz, -uSpecularLightDir), 0.0) * (1.0 - uAmbient) + uAmbient;\n"
			"  vec3 r = reflect( uSpecularLightDir, normal.xyz );\n"
			"  float specular = max(dot(r, -vEyeVector), 0.0);\n"
			"  specular *= specular;\n"
			"  specular *= specular;\n"
			"  specular *= specular;\n"
			"  specular *= specular;\n"
			"  specular *= 0.625;\n"
			"  specular *= vfDepth;\n"
			"  float dif = diffuse * vfDepth + (1.0 - vfDepth) * uAmbient;\n"
			"  vec4 tColor = texture2D(sTexture, vTextureCoord);\n"
			"  tColor.xyz *= vec3(0.25, 0.325, 0.4);\n"
			"  gl_FragColor.xyz = vec3(tColor.x + specular, tColor.y + specular, tColor.z + specular * 0.9);\n"
			"  gl_FragColor.w = 1.0;\n"
			"  gl_FragColor.xyz *= dif * uScreenFactor * uLightColor.xyz;\n"
			"}\n";


		static const char mFragmentShaderTexturePaintUserPlayer[] =   
#ifndef IS_PC
			"precision mediump float;\n"
#endif  
		"varying vec2 vTextureCoord;\n" 
		"varying float vDiffuse;\n"  
		"uniform sampler2D sTexture;\n"
		"uniform sampler2D sTexture2;\n"
		"uniform sampler2D sTexture3;\n"  
		"uniform vec4 uShortColor1;\n"
		"uniform vec4 uShortColor2;\n"
		"uniform vec4 uShirtColor1;\n"
		"uniform vec4 uShirtColor2;\n"       
		"uniform vec4 uShirtColor3;\n"			
		"uniform vec4 uSockColor1;\n"
		"uniform vec4 uSockColor2;\n"
		"uniform vec4 uHairColor1;\n"
		"uniform vec4 uSkinColor1;\n"
		"uniform int uShortType;\n"
		"uniform int uShirtType;\n"
		"uniform float uScreenFactor;\n" 
		"void main() {\n"
		"  vec4 DetectColor = texture2D(sTexture, vTextureCoord);\n" 
		"  vec4 typeColor = texture2D(sTexture2, vTextureCoord);\n"
		"  float detailColor = DetectColor.w;\n" 
		"  DetectColor.w = 1.0;\n"

		"  if (DetectColor.y > 0.5 && DetectColor.x < 0.01 && DetectColor.z < 0.01)\n" 
		"  {\n"    
		"     float typeColorShort = typeColor.x;\n"
		"     if(uShortType == 1)\n"
		"     typeColorShort = typeColor.y;\n"
		"     if(uShortType == 2)\n"
		"     typeColorShort = typeColor.z;\n"
		"     if(uShortType == 3)\n"
		"     typeColorShort = typeColor.w;\n"
		"     DetectColor.xyz = uShortColor1.xyz * vec3(typeColorShort,typeColorShort,typeColorShort) ;\n"
		"     DetectColor.xyz = DetectColor.xyz + uShortColor2.xyz * vec3(1.0 - typeColorShort,1.0 - typeColorShort,1.0 - typeColorShort);\n"
		"     DetectColor.xyz = DetectColor.xyz * vec3(detailColor,detailColor,detailColor);\n"
		"     DetectColor.xyz = DetectColor.xyz + vec3(detailColor * 0.1,detailColor * 0.1,detailColor * 0.1);\n"
		"  }\n"    


		"  else if ((DetectColor.x > 0.99 && DetectColor.y < 0.01) )\n" 
		"  {\n"    
		"     float typeColorShirt = typeColor.x;\n"
		"     if(uShirtType == 1)\n"
		"     typeColorShirt = typeColor.y;\n"
		"     if(uShirtType == 2)\n"
		"     typeColorShirt = typeColor.z;\n"
		"     if(uShirtType == 3)\n"
		"     typeColorShirt = typeColor.w;\n"	
		"     if(DetectColor.z > 0.99)\n"
		"     {\n"
		"     vec2 lc = vTextureCoord - vec2(0.4394, 0.1738);\n"
		"     lc.xy =  lc.xy / vec2(0.1210, 0.1210);\n"
		"     lc.xy =  vec2(1.0, 1.0) - lc.xy;\n"
		"     vec4 ll = texture2D(sTexture3, lc.xy );\n"
		"     DetectColor.xyz = uShirtColor1.xyz * vec3(typeColorShirt,typeColorShirt,typeColorShirt) ;\n"
		"     DetectColor.xyz = DetectColor.xyz + uShirtColor2.xyz * vec3(1.0 - typeColorShirt,1.0 - typeColorShirt,1.0 - typeColorShirt);\n"
		"     DetectColor.xyz = DetectColor.xyz * vec3(1.0 - ll.x,1.0 - ll.x,1.0 - ll.x);\n"
		"     DetectColor.xyz = DetectColor.xyz + uShirtColor3.xyz * vec3(ll.x,ll.x,ll.x);\n"
		"     DetectColor.xyz = DetectColor.xyz * vec3(detailColor,detailColor,detailColor);\n"
		"     DetectColor.xyz = DetectColor.xyz + vec3(detailColor * 0.1,detailColor * 0.1,detailColor * 0.1);\n"
		"     }\n"
		"     else\n"
		"     {\n"
		"     DetectColor.xyz = uShirtColor1.xyz * vec3(typeColorShirt,typeColorShirt,typeColorShirt) ;\n"
		"     DetectColor.xyz = DetectColor.xyz + uShirtColor2.xyz * vec3(1.0 - typeColorShirt,1.0 - typeColorShirt,1.0 - typeColorShirt);\n"
		"     DetectColor.xyz = DetectColor.xyz * vec3(detailColor,detailColor,detailColor);\n"
		"     DetectColor.xyz = DetectColor.xyz + vec3(detailColor * 0.1,detailColor * 0.1,detailColor * 0.1);\n"
		"     }\n"
		"  }\n"   

		"  else if (DetectColor.z > 0.99 && DetectColor.y < 0.01 && DetectColor.x < 0.01)\n" 
		"  {\n"    
		"     float typeColorSock = typeColor.x;\n"
		"     DetectColor.xyz = uSockColor1.xyz * vec3(typeColorSock,typeColorSock,typeColorSock) ;\n"
		"     DetectColor.xyz = DetectColor.xyz + uSockColor2.xyz * vec3(1.0 - typeColorSock,1.0 - typeColorSock,1.0 - typeColorSock);\n"
		"     DetectColor.xyz = DetectColor.xyz * vec3(detailColor,detailColor,detailColor);\n"
		"     DetectColor.xyz = DetectColor.xyz + vec3(detailColor * 0.1,detailColor * 0.1,detailColor * 0.1);\n"			
		"  }\n"   

		"  else if (DetectColor.x > 0.99 && DetectColor.y > 0.99 && DetectColor.z < 0.01)\n" 
		"  {\n"    
		"     DetectColor.xyz =  vec3(detailColor ,detailColor ,detailColor );\n"
		"  }\n"   

		"  else if (DetectColor.x > 0.99 && DetectColor.y > 0.99 && DetectColor.z > 0.99)\n" 
		"  {\n"    
		"     DetectColor.xyz = uHairColor1.xyz * vec3(detailColor ,detailColor ,detailColor );\n"
		" 	  DetectColor.xyz = DetectColor.xyz + vec3(detailColor * 0.1,detailColor * 0.1,detailColor * 0.1);\n"
		"  }\n"   

		"  else\n" 
		"  {\n"    
		"     DetectColor.xyz = uSkinColor1.xyz * vec3(detailColor ,detailColor ,detailColor );\n"
		"     DetectColor.xyz = DetectColor.xyz + vec3(detailColor * 0.1,detailColor * 0.1,detailColor * 0.1);\n"
		"  }\n"  

		"  DetectColor.xyz *= vDiffuse * uScreenFactor;\n"
		"  gl_FragColor = DetectColor;\n"
		"  gl_FragColor = vec4(1,1,1,1);\n"

		"}\n"; 

		static const char mFragmentShaderTexturePaintUserPlayerFast[] =   
#ifndef IS_PC
			"precision mediump float;\n"
#endif    
			"varying vec2 vTextureCoord;\n" 
			"varying float vDiffuse;\n"  
			"uniform sampler2D sTexture;\n"
			"uniform sampler2D sTexture2;\n"
			"uniform vec4 uShirtColor3;\n"			
			"uniform float uScreenFactor;\n" 
			"void main() {\n"
			"  vec4 DetectColor = texture2D(sTexture, vTextureCoord);\n" 
			
			"     if(DetectColor.w > 0.99)\n"
			"     {\n"
			"     vec2 lc = vTextureCoord - vec2(0.4394, 0.1738);\n"
			"     lc.xy =  lc.xy / vec2(0.1210, 0.1210);\n"
			"     lc.xy =  vec2(1.0, 1.0) - lc.xy;\n"
			"     vec4 ll = texture2D(sTexture2, lc.xy );\n"
			"     DetectColor.xyz = DetectColor.xyz * vec3(1.0 - ll.x,1.0 - ll.x,1.0 - ll.x);\n"
			"     DetectColor.xyz = DetectColor.xyz + uShirtColor3.xyz * vec3(ll.x,ll.x,ll.x);\n"
			"     }\n"

			"  DetectColor.xyz *= vDiffuse * uScreenFactor;\n"  
			"  gl_FragColor = DetectColor;\n" 
			"}\n"; 

// ancient battle shaderrs

	static const char mVertexShaderMapSurface[] =
		"attribute vec4 aPosition;\n"
		"attribute vec2 aTextureCoord;\n"
		"uniform vec3 uCamTransform;\n"
		"varying vec2 vTextureCoord;\n"
		"void main() {\n"
		"  gl_Position =  aPosition;\n"
		"  gl_Position.x =  (gl_Position.x - 0.5) * 2.0 - uCamTransform.x;\n"
		"  gl_Position.y =  (gl_Position.y - 0.5) * -2.0 - - uCamTransform.y;\n"
		"  vTextureCoord = aTextureCoord;\n"
		"}\n";


	static const char mFragmentShaderMultiMapSurface[] =
#ifndef IS_PC
			"precision mediump float;\n"
#endif
		"varying vec2 vTextureCoord;\n"
		"uniform sampler2D sTexture;\n"
		"uniform sampler2D sTexture2;\n"
		"uniform sampler2D sTexture3;\n"
		"uniform float uScreenFactor;\n"
		"void main() {\n"
		"  vec4 color1 = texture2D(sTexture, vTextureCoord);\n"
		"  vec4 color2 = texture2D(sTexture2, vTextureCoord);\n"
		"  vec4 color3 = texture2D(sTexture3, vTextureCoord);\n"
		"  gl_FragColor = color1 * color3.y + (1.0 - color3.y) * color2;\n"
		"  gl_FragColor.xyz *= uScreenFactor;\n"
		"}\n";

	static const char mFragmentShaderMapRoadSurface[] =
#ifndef IS_PC
			"precision mediump float;\n"
#endif
		"varying vec2 vTextureCoord;\n"
		"uniform sampler2D sTexture;\n"
		"uniform sampler2D sTexture2;\n"
		"uniform float uScreenFactor;\n"
		"void main() {\n"
			"  vec4 color1 = texture2D(sTexture, vTextureCoord);\n"
			"  vec4 color2 = texture2D(sTexture2, vTextureCoord);\n"
			"  gl_FragColor = color1 * (1.0 - color2.w) + color2.w * color2;\n"
			"  gl_FragColor.xyz *= uScreenFactor;\n"
		"}\n";


	static const char mFragmentShaderMultiMapRoadSurface[] =
#ifndef IS_PC
			"precision mediump float;\n"
#endif
		"varying vec2 vTextureCoord;\n"
		"uniform sampler2D sTexture;\n"
		"uniform sampler2D sTexture2;\n"
		"uniform sampler2D sTexture3;\n"
		"uniform sampler2D sTexture4;\n"
		"uniform float uScreenFactor;\n"
		"void main() {\n"
		"  vec4 color1 = texture2D(sTexture, vTextureCoord);\n"
		"  vec4 color2 = texture2D(sTexture2, vTextureCoord);\n"
		"  vec4 color3 = texture2D(sTexture3, vTextureCoord);\n"
		"  vec4 color4 = texture2D(sTexture4, vTextureCoord);\n"
		"  vec4 colorTerr = color1 * color3.y + (1.0 - color3.y) * color2;\n"
		"  gl_FragColor = colorTerr * (1.0 - color4.w) + color4.w * color4;\n"
		"  gl_FragColor.xyz *= uScreenFactor;\n"
		"}\n";

	static const char mFragmentShaderMapObj[] =   
#ifndef IS_PC
			"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n" 
		"uniform sampler2D sTexture;\n"  
		"uniform float uScreenFactor;\n"      
		"void main() {\n"     
		"  vec4 color = texture2D(sTexture, vTextureCoord);\n"  
		"  if (color.x * color.w > 0.95 && color.y * color.w < 0.6 && color.z * color.w > 0.95)\n"  
		"  {\n"  
		"  color = vec4(0.05, 0.05, 0.05, 0.5 * (1.0 - color.y * 0.5));\n"  
		"  }\n"  
		"  gl_FragColor = color;\n"  
		"  gl_FragColor.xyz *= uScreenFactor;\n"
		"}\n"; 

	static const char mFragmentShaderMapWithOwnerObj[] =   
#ifndef IS_PC
			"precision mediump float;\n"
#endif      
		"varying vec2 vTextureCoord;\n" 
		"uniform vec4 uColor;\n"  
		"uniform sampler2D sTexture;\n"  
		"uniform float uScreenFactor;\n"      
		"void main() {\n"     
		"  vec4 color = texture2D(sTexture, vTextureCoord);\n"  
		"  if (color.x * color.w > 0.95 && color.y * color.w < 0.6 && color.z * color.w > 0.95)\n"  
		"  {\n"  
		"  color = vec4(0.05, 0.05, 0.05, 0.5 * (1.0 - color.y * 0.5));\n"  
		"  }\n"  
		"  else if (color.x * color.w > 0.999 && color.y * color.w > 0.999  && color.z * color.w < 0.001)\n"  
		"  {\n"  
		"  color.xyz = uColor.xyz;\n"  
		"  }\n" 
		"  gl_FragColor = color;\n"  
		"  gl_FragColor.xyz *= uScreenFactor;\n"
		"}\n"; 


	// hdr shaders

	static const char passv[] =       
		"attribute vec4 aPosition;\n" 
		"attribute vec2 aTextureCoord;\n" 
		"varying vec2 vTextureCoord;\n"   
		"void main() {\n"     
		"  gl_Position =  aPosition;\n"  
		"  gl_Position.x =  (gl_Position.x - 0.5) * 2.0;\n" 
		"  gl_Position.y =  (gl_Position.y - 0.5) * -2.0;\n" 
		"  vTextureCoord = aTextureCoord;\n"  
		"}\n"; 


	static const char blitf[] =   
#ifndef IS_PC
		"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n" 
		"uniform sampler2D sTexture;\n"  		
		"void main() {\n"     
		"  gl_FragColor = texture2D(sTexture, vTextureCoord);\n"  		
		"}\n"; 

	static const char hipassf[] =   
#ifndef IS_PC
		"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n" 
		"uniform sampler2D sTexture;\n"  
		"void main() {\n"     
		"  vec4 color = texture2D(sTexture, vTextureCoord);\n"  
		/*"  if (color.w < 0.001)\n"
		"  {\n"*/
		"  color.x = max( 0.0, color.x - 0.6) * 2.5 * (1.0 - color.w ) + max( 0.0, color.x - 0.8) * 1.0 * color.w;\n"  
		"  color.y = max( 0.0, color.y - 0.6) * 2.5 * (1.0 - color.w ) + max( 0.0, color.y - 0.8) * 1.0 * color.w ;\n"  
		"  color.z = max( 0.0, color.z - 0.6) * 2.5 * (1.0 - color.w ) + max( 0.0, color.z - 0.8) * 1.0 * color.w;\n"  
		/*"  }\n"
		"  else\n"
		"  {\n"
		"  color.x = max( 0.0, color.x - 0.8) * 1.0;\n"  
		"  color.y = max( 0.0, color.y - 0.8) * 1.0;\n"  
		"  color.z = max( 0.0, color.z - 0.8) * 1.0;\n"   
		"  }\n"*/
		"  gl_FragColor = color;\n"
		"}\n"; 

	
	
	static const char combine5f[] =   
#ifndef IS_PC
		"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n"				  
		"uniform sampler2D sScene;\n"
		"uniform sampler2D sTexture1;\n"  
		"uniform sampler2D sTexture2;\n"		
		"uniform float uDofFactor;\n"
		"uniform vec2 uDofCenter;\n"
		"void main() {\n"     
		"  gl_FragColor = texture2D(sTexture1, vTextureCoord);\n"  
		"  gl_FragColor += 1.5 * texture2D(sTexture2, vTextureCoord);\n"  
		"  if (uDofFactor > 0.5)\n"  
		"  {\n"
		"		float factorx = (vTextureCoord.x - uDofCenter.x) * 3.0;\n"
		"		float factory = (vTextureCoord.y - uDofCenter.y) * 3.0;\n"
		"		float factor = (factorx * factorx + factory * factory) * (2.0 * uDofFactor);\n"
		"		factor = min(2.0, factor);\n"
		"		gl_FragColor += 1.25 * texture2D(sScene, vTextureCoord, factor);\n" 
		"  }\n"  
		"  else\n"		
		"  gl_FragColor += 1.25 * texture2D(sScene, vTextureCoord);\n"		
		"}\n"; 

	static const char row5f[] =
	#ifndef IS_PC
			"precision mediump float;\n"
	#endif
			"varying vec2 vTextureCoord;\n"
			"uniform sampler2D sTexture;\n"
			"uniform float offsetx;\n"
			"uniform float offsety;\n"
			"void main() {\n"
			"  vec4 c;\n"
			"  vec2 tc = vTextureCoord.xy;\n"
			"  vec2 offset = vec2(offsetx, offsety);\n"
			// hardware accelerated gaussian filter - 5 pixels
			"  gl_FragColor  = 0.242543 * texture2D(sTexture, tc - offset * 1.07393);\n"
			"  gl_FragColor += 0.514916 * texture2D(sTexture, tc);\n"
			"  gl_FragColor += 0.242543 * texture2D(sTexture, tc + offset * 1.07393);\n"
			"  gl_FragColor *= 1.8;\n"
			"}\n";

	static const char row9f[] =
	#ifndef IS_PC
			"precision mediump float;\n"
	#endif
			"varying vec2 vTextureCoord;\n"
			"uniform sampler2D sTexture;\n"
			"uniform float offsetx;\n"
			"uniform float offsety;\n"
			"void main() {\n"
			"  vec4 c;\n"
			"  vec2 tc = vTextureCoord.xy;\n"
			"  vec2 offset = vec2(offsetx, offsety);\n"
			// hardware accelerated gaussian filter - 9 pixels
			"  gl_FragColor = 0.0702702703 * texture2D(sTexture, tc - offset * 3.2307692308);\n"
			"  gl_FragColor += 0.3162162162 * texture2D(sTexture, tc - offset * 1.3846153846);\n"
			"  gl_FragColor += 0.2270270270 * texture2D(sTexture, tc);\n"
			"  gl_FragColor += 0.3162162162 * texture2D(sTexture, tc + offset * 1.3846153846);\n"
			"  gl_FragColor += 0.0702702703 * texture2D(sTexture, tc + offset * 3.2307692308);\n"
			"  gl_FragColor *= 1.8;\n"
			"}\n";

	static const char row13f[] =
	#ifndef IS_PC
			"precision mediump float;\n"
	#endif
			"varying vec2 vTextureCoord;\n"
			"uniform sampler2D sTexture;\n"
			"uniform float offsetx;\n"
			"uniform float offsety;\n"
			"void main() {\n"
			"  vec4 c;\n"
			"  vec2 tc = vTextureCoord.xy;\n"
			"  vec2 offset = vec2(offsetx, offsety);\n"
			// hardware accelerated gaussian filter - 13 pixels
			"  gl_FragColor  = 0.051397 * texture2D(sTexture, tc - offset * 5.34885);\n"
			"  gl_FragColor += 0.138723 * texture2D(sTexture, tc - offset * 3.402);\n"
			"  gl_FragColor += 0.240767 * texture2D(sTexture, tc - offset * 1.45755);\n"
			"  gl_FragColor += 0.138226 * texture2D(sTexture, tc);\n"
			"  gl_FragColor += 0.240767 * texture2D(sTexture, tc + offset * 1.45755);\n"
			"  gl_FragColor += 0.138723 * texture2D(sTexture, tc + offset * 3.402);\n"
			"  gl_FragColor += 0.051397 * texture2D(sTexture, tc + offset * 5.34885);\n"
			"  gl_FragColor *= 1.8;\n"
			"}\n";


	static const char row17f[] =
#ifndef IS_PC
		"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n" 
		"uniform sampler2D sTexture;\n"  		
		"uniform float offsetx;\n"
		"uniform float offsety;\n"
		"void main() {\n"     
		"  vec4 c;\n"  
		"  vec2 tc = vTextureCoord.xy;\n"  
		"  vec2 offset = vec2(offsetx, offsety);\n"
		// hardware accelerated gaussian filter - 17 pixels
		"  gl_FragColor  = 0.044521 * texture2D(sTexture, tc - offset * 7.40273);\n"
		"  gl_FragColor += 0.087373 * texture2D(sTexture, tc - offset * 5.42824);\n"
		"  gl_FragColor += 0.139342 * texture2D(sTexture, tc - offset * 3.45415);\n"
		"  gl_FragColor += 0.180589 * texture2D(sTexture, tc - offset * 1.48031);\n"
		"  gl_FragColor += 0.09635 * texture2D(sTexture, tc);\n"
		"  gl_FragColor += 0.180589 * texture2D(sTexture, tc + offset * 1.48031);\n"
		"  gl_FragColor += 0.139342 * texture2D(sTexture, tc + offset * 3.45415);\n"
		"  gl_FragColor += 0.087373 * texture2D(sTexture, tc + offset * 5.42824);\n"
		"  gl_FragColor += 0.044521 * texture2D(sTexture, tc + offset * 7.40273);\n"
		"  gl_FragColor *= 1.8;\n" 
		"}\n"; 

	static const char row21f[] =
#ifndef IS_PC
		"precision mediump float;\n"
#endif
		"varying vec2 vTextureCoord;\n"
		"uniform sampler2D sTexture;\n"
		"uniform float offsetx;\n"
		"uniform float offsety;\n"
		"void main() {\n"
		"  vec4 c;\n"
		"  vec2 tc = vTextureCoord.xy;\n"
		"  vec2 offset = vec2(offsetx, offsety);\n"
		// hardware accelerated gaussian filter - 21 pixels
		"  gl_FragColor  = 0.041303 * texture2D(sTexture, tc - offset * 9.43411);\n"
		"  gl_FragColor += 0.066157 * texture2D(sTexture, tc - offset * 7.44787);\n"
		"  gl_FragColor += 0.094846 * texture2D(sTexture, tc - offset * 5.46171);\n"
		"  gl_FragColor += 0.121711 * texture2D(sTexture, tc - offset * 3.4756);\n"
		"  gl_FragColor += 0.139799 * texture2D(sTexture, tc - offset * 1.48954);\n"
		"  gl_FragColor += 0.072365 * texture2D(sTexture, tc);\n"
		"  gl_FragColor += 0.139799 * texture2D(sTexture, tc + offset * 1.48954);\n"
		"  gl_FragColor += 0.121711 * texture2D(sTexture, tc + offset * 3.4756);\n"
		"  gl_FragColor += 0.094846 * texture2D(sTexture, tc + offset * 5.46171);\n"
		"  gl_FragColor += 0.066157 * texture2D(sTexture, tc + offset * 7.44787);\n"
		"  gl_FragColor += 0.041303 * texture2D(sTexture, tc + offset * 9.43411);\n"
		"  gl_FragColor *= 1.8;\n"
		"}\n";


		static const char mFragmentShaderTimer[] =   
#ifndef IS_PC
		"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n" 
		"uniform sampler2D sTexture;\n"  
		"uniform sampler2D sTexture2;\n"
		"uniform float uTime;\n"		
		"uniform float uScreenFactor;\n"      	     
		"void main() {\n"     
		"  vec4 backColor = texture2D(sTexture, vTextureCoord);\n"  		
		"  vec4 middleColor = texture2D(sTexture2, vTextureCoord);\n"
		"  vec2 center = vec2(0.5, 0.6445);\n"
		"  vec2 coord = vTextureCoord - center;\n"
		"  float arct = atan(coord.x, -coord.y);\n"
		"  arct /= (3.14159 * 2.0);\n"
		"  if (arct < 0.0)\n"
		"  arct = 1.0 + arct;\n"
		"  gl_FragColor = backColor;\n"			
		"if (uTime > arct)\n"
		"{\n"     
		"float alpha = middleColor.w * 0.8;\n"
		"gl_FragColor.w += alpha;\n"
		"float red = min(uTime * 2.0, 1.0);\n"
		"float green = min(2.0 - uTime * 2.0, 1.0);\n"
		"gl_FragColor.xyz = middleColor.w * vec3(red, green ,0) + (1.0 - middleColor.w) * backColor.xyz;\n"
		"}\n"     
		"  gl_FragColor.xyz *= uScreenFactor;\n"
		"}\n"; 

	static const char mFragmentShaderAdverPanel[] =
#ifndef IS_PC
		"precision mediump float;\n"
#endif  
    "varying vec2 vTextureCoord;\n"
    "varying float vDiffuse;\n"
    "uniform sampler2D sTexture;\n"
    "uniform float uScreenFactor;\n"
    "void main() {\n"
    "  gl_FragColor = texture2D(sTexture, vTextureCoord);\n"
    "  gl_FragColor.xyz *= uScreenFactor;\n"
    "}\n";

    static const char mFragmentShaderGlow[] =
#ifndef IS_PC
		"precision mediump float;\n"
#endif  
    "varying vec2 vTextureCoord;\n"
    "varying float vDiffuse;\n"
    "uniform sampler2D sTexture;\n"
    "uniform float uScreenFactor;\n"
    "void main() {\n"
    "  vec4 tc = texture2D(sTexture, vTextureCoord);\n"
	"  gl_FragColor = vec4(tc.x ,tc.y ,tc.z , 0.5);\n"
    "  gl_FragColor.xyz *= uScreenFactor;\n"
    "}\n";

	  static const char mFragmentShaderGlowPhoto[] =
#ifndef IS_PC
		"precision mediump float;\n"
#endif  
    "varying vec2 vTextureCoord;\n"
    "varying float vDiffuse;\n"
    "uniform sampler2D sTexture;\n"
    "uniform float uScreenFactor;\n"
	"uniform float uIntensity;\n"
    "void main() {\n"
    "  vec4 tc = texture2D(sTexture, vTextureCoord);\n"
	"  gl_FragColor = vec4(tc.x ,tc.y ,tc.z ,tc.z * tc.w * uIntensity);\n"
    "  gl_FragColor.xyz *= uScreenFactor;\n"
    "}\n";


}


class shaderDB 
{

public:
	static void clearCash() ;
	
	static void setScreenFactor(float factor, bool applyBloomThreshold = true);

	static float getScreenFactor();

	static void clearProgramUsage();

	static program* getLastUsedProgram();

	static std::string getPostEffectedSource(const char* source);
    
    static std::string getPostEffectedSource2(const char* source);

	static void setLastUsedProgram(program* prg);

	static GLuint loadShader(int shaderType, const char* source); 
	
	static program* createProgram(const char* vertexSource, const char* fragmentSource, int attrCount, bool useGenericUniforms = true);

	static program* getProgramById(GLuint programId);

	static void refreshScreenFactor(program* pr);

	
	
};
