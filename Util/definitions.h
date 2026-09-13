#pragma once


#define DISABLE_LOGS 1
//#define EXPORT_SHADOW_MAP 1
#ifdef WIN32
#define IS_PC 1
#else 
#ifdef __ANDROID__
#define IS_ANDROID 1
#else
#define IS_IOS 1
#endif
#endif


#define LOADINGIMAGERENDERCOUNT 0
#define INITIALLOADINGIMAGERENDERCOUNT 30


//#define DISABLE_SHADOWMAP 1
#define DISABLE_PHYSICS 1
#define DISABLE_SKYBOX 1
#define DISABLE_POST_RENDER 1

#ifdef IS_PC
#include <stdio.h>
#endif
