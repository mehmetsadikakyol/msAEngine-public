


include $(CLEAR_VARS)



LOCAL_MODULE    := msAPhysics
LOCAL_SRC_FILES := collisionTester.cpp 
LOCAL_SHARED_LIBRARIES := libzip msAGraphics msAUtil
include $(BUILD_SHARED_LIBRARY)
 