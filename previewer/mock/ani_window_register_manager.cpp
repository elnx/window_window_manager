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

#include "ani_window_register_manager.h"

namespace OHOS {
namespace Rosen {
using namespace AbilityRuntime;

AniWindowRegisterManager::AniWindowRegisterManager()
{
}

AniWindowRegisterManager::~AniWindowRegisterManager()
{
}

WmErrorCode AniWindowRegisterManager::ProcessWindowChangeRegister(sptr<AniWindowListener> listener,
    sptr<Window> window, bool isRegister, ani_env* env)
{
    return WmErrorCode::WM_OK;
}

WmErrorCode AniWindowRegisterManager::ProcessSystemAvoidAreaChangeRegister(sptr<AniWindowListener> listener,
    sptr<Window> window, bool isRegister, ani_env* env)
{
    return WmErrorCode::WM_OK;
}

WmErrorCode AniWindowRegisterManager::ProcessAvoidAreaChangeRegister(sptr<AniWindowListener> listener,
    sptr<Window> window, bool isRegister, ani_env* env)
{
    return WmErrorCode::WM_OK;
}

WmErrorCode AniWindowRegisterManager::ProcessLifeCycleEventRegister(sptr<AniWindowListener> listener,
    sptr<Window> window, bool isRegister, ani_env* env)
{
    return WmErrorCode::WM_OK;
}

WmErrorCode AniWindowRegisterManager::ProcessOccupiedAreaChangeRegister(sptr<AniWindowListener> listener,
    sptr<Window> window, bool isRegister, ani_env* env)
{
    return WmErrorCode::WM_OK;
}

WmErrorCode AniWindowRegisterManager::ProcessSystemBarChangeRegister(sptr<AniWindowListener> listener,
    sptr<Window> window, bool isRegister, ani_env* env)
{
    return WmErrorCode::WM_OK;
}

WmErrorCode AniWindowRegisterManager::ProcessGestureNavigationEnabledChangeRegister(sptr<AniWindowListener> listener,
    sptr<Window> window, bool isRegister, ani_env* env)
{
    return WmErrorCode::WM_OK;
}

WmErrorCode AniWindowRegisterManager::ProcessWaterMarkFlagChangeRegister(sptr<AniWindowListener> listener,
    sptr<Window> window, bool isRegister, ani_env* env)
{
    return WmErrorCode::WM_OK;
}
WmErrorCode AniWindowRegisterManager::ProcessTouchOutsideRegister(sptr<AniWindowListener> listener,
    sptr<Window> window, bool isRegister, ani_env* env)
{
    return WmErrorCode::WM_OK;
}

WmErrorCode AniWindowRegisterManager::ProcessWindowVisibilityChangeRegister(sptr<AniWindowListener> listener,
    sptr<Window> window, bool isRegister, ani_env* env)
{
    return WmErrorCode::WM_OK;
}

WmErrorCode AniWindowRegisterManager::ProcessWindowNoInteractionRegister(sptr<AniWindowListener> listener,
    sptr<Window> window, bool isRegister, ani_env* env)
{
    return WmErrorCode::WM_OK;
}

WmErrorCode AniWindowRegisterManager::ProcessScreenshotRegister(sptr<AniWindowListener> listener,
    sptr<Window> window, bool isRegister, ani_env* env)
{
    return WmErrorCode::WM_OK;
}

WmErrorCode AniWindowRegisterManager::ProcessDialogTargetTouchRegister(sptr<AniWindowListener> listener,
    sptr<Window> window, bool isRegister, ani_env* env)
{
    return WmErrorCode::WM_OK;
}

WmErrorCode AniWindowRegisterManager::ProcessDialogDeathRecipientRegister(sptr<AniWindowListener> listener,
    sptr<Window> window, bool isRegister, ani_env* env)
{
    return WmErrorCode::WM_OK;
}

WmErrorCode AniWindowRegisterManager::ProcessWindowTitleButtonRectChangeRegister(sptr<AniWindowListener> listener,
    sptr<Window> window, bool isRegister, ani_env* env)
{
    return WmErrorCode::WM_OK;
}

bool AniWindowRegisterManager::IsCallbackRegistered(ani_env* env, std::string type, ani_ref jsListenerObject)
{
    return true;
}

WmErrorCode AniWindowRegisterManager::RegisterListener(sptr<Window> window, std::string type,
    CaseType caseType, ani_env* env, ani_ref callback)
{
    return WmErrorCode::WM_OK;
}

WmErrorCode AniWindowRegisterManager::ProcessListener(RegisterListenerType registerListenerType, CaseType caseType,
    const sptr<AniWindowListener>& windowManagerListener, const sptr<Window>& window, bool isRegister, ani_env* env)
{
    return WmErrorCode::WM_OK;
}

WmErrorCode AniWindowRegisterManager::UnregisterListener(sptr<Window> window, std::string type,
    CaseType caseType, ani_env* env, ani_ref callback)
{
    return WmErrorCode::WM_OK;
}

WmErrorCode AniWindowRegisterManager::ProcessWindowStatusChangeRegister(sptr<AniWindowListener> listener,
    sptr<Window> window, bool isRegister, ani_env* env)
{
    return WmErrorCode::WM_OK;
}

WmErrorCode AniWindowRegisterManager::ProcessWindowRectChangeRegister(sptr<AniWindowListener> listener,
    sptr<Window> window, bool isRegister, ani_env* env)
{
    return WmErrorCode::WM_OK;
}

WmErrorCode AniWindowRegisterManager::ProcessSubWindowCloseRegister(sptr<AniWindowListener> listener,
    sptr<Window> window, bool isRegister, ani_env* env)
{
    return WmErrorCode::WM_OK;
}

WmErrorCode AniWindowRegisterManager::ProcessMainWindowCloseRegister(const sptr<AniWindowListener>& listener,
    const sptr<Window>& window, bool isRegister, ani_env* env)
{
    return WmErrorCode::WM_OK;
}
} // namespace Rosen
} // namespace OHOS