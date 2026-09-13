


include $(CLEAR_VARS)
LOCAL_MODULE    := msAGraphics
LOCAL_CFLAGS    := -Werror
LOCAL_C_INCLUDES := $(LOCAL_PATH)/../../libfreetype/include
LOCAL_SRC_FILES :=  frustumCuller.cpp  renderer.cpp transformable.cpp animationSet.cpp drawable.cpp program.cpp mesh.cpp camera.cpp model.cpp renderReport.cpp scene.cpp surface.cpp shaderDB.cpp modelLoader.cpp font.cpp skybox.cpp shadowMap.cpp uniform.cpp billboard.cpp modelBasement.cpp drawableSurface.cpp dynamicModelBasement.cpp  bloom.cpp emitter.cpp particle.cpp
LOCAL_LDLIBS    := -llog -lGLESv2 
LOCAL_SHARED_LIBRARIES := libfreetype libzip msAUtil
include $(BUILD_SHARED_LIBRARY)
