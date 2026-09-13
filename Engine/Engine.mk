


include $(CLEAR_VARS)
LOCAL_MODULE    := msAEngine
LOCAL_CFLAGS    := -Werror
LOCAL_SRC_FILES :=    engine.cpp  msAgame.cpp
LOCAL_LDLIBS    := -llog -lGLESv2
LOCAL_C_INCLUDES := $(LOCAL_PATH)/../../libfreetype/include
LOCAL_SHARED_LIBRARIES := libfreetype libzip msAPhysics msAGui msAGraphics msAUtil msASound
include $(BUILD_SHARED_LIBRARY)