



include $(CLEAR_VARS)
LOCAL_MODULE    := msAUtil
LOCAL_C_INCLUDES := $(LOCAL_PATH)../../libzip/
LOCAL_CFLAGS    := -Werror 
LOCAL_SRC_FILES :=  vec3.cpp  plane.cpp  mathUtil.cpp averageCalculater.cpp matrix.cpp  vec2.cpp vec4.cpp  sphere.cpp  box.cpp glUtil.cpp fileManager.cpp textureLoader.cpp touchManager.cpp definitions.cpp bitmapinterface.cpp soundLoader.cpp fileReaderWriter.cpp profileRepository.cpp flags.cpp stringUtil.cpp texture.cpp ext/MapSearchNode.cpp AStarHelper.cpp interpolater.cpp kalmanFilter.cpp networkMessage.cpp
LOCAL_LDLIBS    := -llog -lGLESv2
LOCAL_SHARED_LIBRARIES := libzip 
include $(BUILD_SHARED_LIBRARY)
 

