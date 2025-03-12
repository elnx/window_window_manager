/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

 #ifndef OHOS_ANI_WINDOW_REGISTER_MANAGER_H
 #define OHOS_ANI_WINDOW_REGISTER_MANAGER_H
 #include
 #include
 #include "ani_window_listener.h"
 #include "refbase.h"
 #include "window.h"
 namespace OHOS {
 namespace Rosen {
 enum class RegisterListenerType : uint32_t {
    SYSTEM_BAR_TINT_CHANGE_CB,
    GESTURE_NAVIGATION_ENABLED_CHANGE_CB,
    WATER_MARK_FLAG_CHANGE_CB,
    WINDOW_SIZE_CHANGE_CB,
    SYSTEM_AVOID_AREA_CHANGE_CB,
    AVOID_AREA_CHANGE_CB,
    LIFECYCLE_EVENT_CB,
    WINDOW_EVENT_CB,
    KEYBOARD_HEIGHT_CHANGE_CB,
    TOUCH_OUTSIDE_CB,
    SCREENSHOT_EVENT_CB,
    DIALOG_TARGET_TOUCH_CB,
    DIALOG_DEATH_RECIPIENT_CB,
    WINDOW_STATUS_CHANGE_CB,
    WINDOW_TITLE_BUTTON_RECT_CHANGE_CB,
    WINDOW_VISIBILITY_CHANGE_CB,
    WINDOW_NO_INTERACTION_DETECT_CB,
    WINDOW_RECT_CHANGE_CB,
    SUB_WINDOW_CLOSE_CB,
    WINDOW_STAGE_EVENT_CB,
    WINDOW_STAGE_CLOSE_CB,
 };
 
 class AniWindowRegisterManager {
 public:
    AniWindowRegisterManager();
    ~AniWindowRegisterManager();
    WmErrorCode RegisterListener(sptr window, std::string type,
    CaseType caseType, ani_env* env, ani_ref callback);
    WmErrorCode UnregisterListener(sptr window, std::string type,
    CaseType caseType, ani_env* env, ani_ref callback);
 private:
    bool IsCallbackRegistered(ani_env* env, std::string type, ani_ref jsListenerObject);
    WmErrorCode ProcessWindowChangeRegister(sptr listener, sptr window, bool isRegister,
        ani_env* env);
    WmErrorCode ProcessSystemAvoidAreaChangeRegister(sptr listener, sptr window,
        bool isRegister, ani_env* env);
    WmErrorCode ProcessAvoidAreaChangeRegister(sptr listener, sptr window, bool isRegister,
        ani_env* env);
    WmErrorCode ProcessLifeCycleEventRegister(sptr listener, sptr window, bool isRegister,
        ani_env* env);
    WmErrorCode ProcessOccupiedAreaChangeRegister(sptr listener, sptr window,
        bool isRegister, ani_env* env);
    WmErrorCode ProcessSystemBarChangeRegister(sptr listener, sptr window, bool isRegister,
      ani_env* env);
    WmErrorCode ProcessTouchOutsideRegister(sptr listener, sptr window, bool isRegister,
       ani_env* env);
    WmErrorCode ProcessScreenshotRegister(sptr listener, sptr window, bool isRegister,
      ani_env* env);
    WmErrorCode ProcessDialogTargetTouchRegister(sptr listener, sptr window, bool isRegister,
        ani_env* env);
    WmErrorCode ProcessDialogDeathRecipientRegister(sptr listener, sptr window,
        bool isRegister, ani_env* env);
    WmErrorCode ProcessGestureNavigationEnabledChangeRegister(sptr listener,
        sptr window, bool isRegister, ani_env* env);
    WmErrorCode ProcessWaterMarkFlagChangeRegister(sptr listener,
        sptr window, bool isRegister, ani_env* env);
    WmErrorCode ProcessWindowVisibilityChangeRegister(sptr listener, sptr window,
        bool isRegister, ani_env* env);
    WmErrorCode ProcessWindowNoInteractionRegister(sptr listener, sptr window,
        bool isRegister, ani_env* env);
    WmErrorCode ProcessWindowStatusChangeRegister(sptr listener, sptr window,
        bool isRegister, ani_env* env);
    WmErrorCode ProcessWindowTitleButtonRectChangeRegister(sptr listener, sptr window,
        bool isRegister, ani_env* env);
    WmErrorCode ProcessWindowRectChangeRegister(sptr listener, sptr window,
        bool isRegister, ani_env* env);
    WmErrorCode ProcessSubWindowCloseRegister(sptr listener, sptr window,
        bool isRegister, ani_env* env);
    WmErrorCode ProcessMainWindowCloseRegister(const sptr& listener, const sptr& window,
        bool isRegister, ani_env* env);
    WmErrorCode ProcessListener(RegisterListenerType registerListenerType, CaseType caseType,
        const sptr& windowManagerListener, const sptr& window, bool isRegister,
        ani_env* env);
    std::map<std::string, std::map<ani_ref, sptr>> jsCbMap_;
    std::mutex mtx_;
 };
 } // namespace Rosen
 } // namespace OHOS
 
 #endif