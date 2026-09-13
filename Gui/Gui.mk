


include $(CLEAR_VARS)
LOCAL_MODULE    := msAGui
LOCAL_CFLAGS    := -Werror
LOCAL_C_INCLUDES := $(LOCAL_PATH)/../../libfreetype/include
LOCAL_SRC_FILES :=  baseComponent.cpp image.cpp button.cpp label.cpp guiManager.cpp tapButton.cpp ProgressBar.cpp stepProgressBar.cpp panel.cpp verticalScrollBar.cpp
LOCAL_LDLIBS    := -llog -lGLESv2 
LOCAL_SHARED_LIBRARIES := libfreetype libzip msAGraphics msAUtil
include $(BUILD_SHARED_LIBRARY)


