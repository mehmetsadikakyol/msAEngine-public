


include $(CLEAR_VARS)
LOCAL_MODULE    := msASound
LOCAL_CFLAGS    := -Werror
LOCAL_SRC_FILES :=  soundManager.cpp sound.cpp mediaplayer.cpp
LOCAL_LDLIBS    := -llog -lGLESv2 -lOpenSLES -landroid
LOCAL_SHARED_LIBRARIES := libzip msAUtil
include $(BUILD_SHARED_LIBRARY)

