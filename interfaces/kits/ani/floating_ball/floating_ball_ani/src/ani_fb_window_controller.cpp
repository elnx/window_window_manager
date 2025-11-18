/*
 * Copyright (c) 2025-2025 Huawei Device Co., Ltd.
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

#include "graphic_common.h"
#include "window_manager.h"

#include "floating_ball_option.h"
#include "ani_fb_window_controller.h"

namespace OHOS {
namespace Rosen {
using namespace AbilityRuntime;
namespace {
    static std::map<ani_object, AniFbController*> localObjs;
}

AniFbController::AniFbController(const sptr<FloatingBallController>& fbController)
    : fbController_(fbController)
{
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]start and finish");
}

AniFbController::~AniFbController()
{
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]start and finish");
}

void AniFbController::Finalizer(ani_env* env, ani_long nativeObj)
{
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]start");
    std::unique_ptr<AniFbController>(reinterpret_cast<AniFbController*>(nativeObj));
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]finish");
}

// Wrap the controller object into an object available for the ets layer
ani_ref CreateAniFbControllerObject(ani_env* env, const sptr<FloatingBallController>& fbController)
{
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]start");

    ani_class cls = nullptr;
    ani_status ret;
    if ((ret = env->FindClass("@ohos.window.floatingBall.floatingBall.FbControllerInternal", &cls)) != ANI_OK) {
        TLOGD(WmsLogTag::WMS_SYSTEM, "[ANI]failed to find class FbControllerInternal %{public}u", ret);
        return AniGetUndefined(env);
    }
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]FindClass result is %{public}u", ret);

    std::unique_ptr<AniFbController> aniFbController = std::make_unique<AniFbController>(fbController);

    ani_method initFunc = nullptr;
    if ((ret = env->Class_FindMethod(cls, "<ctor>", ":", &initFunc)) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_SYSTEM, "[ANI]get ctor constructor failed %{public}u", ret);
        return AniGetUndefined(env);
    }
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]ctor is %{public}u", ret);

    ani_object obj = nullptr;
    if ((ret = env->Object_New(cls, initFunc, &obj)) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_SYSTEM, "[ANI]failed to create AniFbController obj %{public}p", obj);
        return AniGetUndefined(env);
    }
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]create AniFbController obj is %{public}p", obj);

    ani_method setObjFunc = nullptr;
    if ((ret = env->Class_FindMethod(cls, "setNativeObj", "l:", &setObjFunc)) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_SYSTEM, "[ANI]get setNativeObj failed %{public}u", ret);
        return AniGetUndefined(env);
    }
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]get setNativeObj ,result is %{public}u", ret);
    
    env->Object_CallMethod_Void(obj, setObjFunc, reinterpret_cast<ani_long>(aniFbController.get()));
    localObjs.insert(std::pair(obj, aniFbController.release()));

    // check obj
    ani_boolean isNull = false;
    ani_boolean isUndefined = false;
    env->Reference_IsNull(obj, &isNull);
    env->Reference_IsUndefined(obj, &isUndefined);
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]obj status: null=%{public}d, undefined=%{public}d", isNull, isUndefined);
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]obj is %{public}p", obj);
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]finish");
    return obj;
}

int32_t checkParamsInterface(ani_env* env, ani_object paramsInterface)
{
    if (paramsInterface == nullptr) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI]paramsInterface is nullptr");
        return -1;
    }
    ani_boolean isUndefined = false;
    ani_boolean isNull = false;
    env->Reference_IsUndefined(paramsInterface, &isUndefined);
    env->Reference_IsNull(paramsInterface, &isNull);
    if (isUndefined || isNull) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI]paramsInterface is undefined or null");
        return -1;
    }
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]point paramsInterface = %{public}p", paramsInterface);
    return 1;
}

int32_t optionSetTitle(ani_env* env, ani_object paramsInterface, FbOption& option)
{
    // option.SetTitle(title)
    ani_ref titleValue;
    env->Object_GetPropertyByName_Ref(paramsInterface, "title", &titleValue);
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]Object_GetPropertyByName_Ref titleValue finish");
    ani_boolean istitleValueUndefined = false;
    env->Reference_IsUndefined(titleValue, &istitleValueUndefined);
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]Reference_IsUndefined finish");
    if (!istitleValueUndefined) {
        TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]option.SetTitle begin");
        ani_string anititleValue = reinterpret_cast<ani_string>(titleValue);
        std::string title;
        GetStdString(env, anititleValue, title);
        TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]title: %{public}s", title.c_str());
        option.SetTitle(title);
        return 1;
    } else {
        return -1;
    }
}

int32_t optionSetTemplate(ani_env* env, ani_object paramsInterface, FbOption& option)
{
    // option.SetTemplate(templateType)
    ani_ref templateTypeValue;
    env->Object_GetPropertyByName_Ref(paramsInterface, "template", &templateTypeValue);
    ani_int ret;
    env->EnumItem_GetValue_Int(static_cast<ani_enum_item>(templateTypeValue), &ret);
    if (ret) {
        TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]option.SetTemplate begin");
        uint32_t template1 = static_cast<uint32_t>(ret);
        TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]template: %{public}d", template1);
        option.SetTemplate(template1);
        return 1;
    } else {
        TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]get template failed");
        return -1;
    }
}

void optionSetContent(ani_env* env, ani_object paramsInterface, FbOption& option)
{
    // option.SetContent(content)
    ani_ref contentValue;
    env->Object_GetPropertyByName_Ref(paramsInterface, "content", &contentValue);
    ani_boolean iscontentValueUndefined = false;
    env->Reference_IsUndefined(contentValue, &iscontentValueUndefined);
    if (!iscontentValueUndefined) {
        TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]option.SetContent begin");
        ani_string anicontentValue = reinterpret_cast<ani_string>(contentValue);
        std::string content;
        GetStdString(env, anicontentValue, content);
        TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]content: %{public}s", content.c_str());
        option.SetContent(content);
    }
}

void optionSetBackgroundColor(ani_env* env, ani_object paramsInterface, FbOption& option)
{
    // option.SetBackgroundColor(backgroundColor)
    ani_ref backgroundColorValue;
    env->Object_GetPropertyByName_Ref(paramsInterface, "backgroundColor", &backgroundColorValue);
    ani_boolean isbackgroundColorValueUndefined = false;
    env->Reference_IsUndefined(backgroundColorValue, &isbackgroundColorValueUndefined);
    if (!isbackgroundColorValueUndefined) {
        TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]option.SetBackgroundColor begin");
        ani_string anibackgroundColorValue = reinterpret_cast<ani_string>(backgroundColorValue);
        std::string backgroundColor;
        GetStdString(env, anibackgroundColorValue, backgroundColor);
        TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]backgroundColor: %{public}s", backgroundColor.c_str());
        option.SetBackgroundColor(backgroundColor);
    }
}

void optionSetIcon(ani_env* env, ani_object paramsInterface, FbOption& option)
{
    // option.SetIcon(pixelMap)
    ani_ref iconValue;
    env->Object_GetPropertyByName_Ref(paramsInterface, "icon", &iconValue);
    ani_boolean isiconValueUndefined = false;
    env->Reference_IsUndefined(iconValue, &isiconValueUndefined);
    if (!isiconValueUndefined) {
        std::shared_ptr<Media::PixelMap> pixelMap = nullptr;
        ani_object iconValueObject = static_cast<ani_object>(iconValue);
        pixelMap = Media::PixelMapTaiheAni::GetNativePixelMap(env, iconValueObject);
        if (pixelMap == nullptr) {
            TLOGE(WmsLogTag::WMS_SYSTEM, "[ANI]failed to extract icon: invalid PixelMap");
        }
        TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]icon extracted successfully");
        option.SetIcon(pixelMap);
    }
}

int32_t GetFbOption(ani_env* env, ani_object paramsInterface, FbOption& option)
{
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]start");
    int32_t checkParamsInterfaceResult = checkParamsInterface(env, paramsInterface);
    int32_t optionSetTitleResult = optionSetTitle(env, paramsInterface, option);
    int32_t optionSetTemplateResult = optionSetTemplate(env, paramsInterface, option);
    optionSetContent(env, paramsInterface, option);
    optionSetBackgroundColor(env, paramsInterface, option);
    optionSetIcon(env, paramsInterface, option);
    // judge
    if (checkParamsInterfaceResult == -1 ||
        optionSetTitleResult == -1 ||
        optionSetTemplateResult == -1) {
        return -1;
    }
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]finish");
    return 1;
}

bool AniFbController::checkParams(ani_env* env, const FbOption& option)
{
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]start");
    if (option.GetTemplate() < static_cast<uint32_t>(FloatingBallTemplate::STATIC) ||
        option.GetTemplate() >= static_cast<uint32_t>(FloatingBallTemplate::END)) {
        TLOGE(WmsLogTag::WMS_SYSTEM, "[ANI]template is invalid");
        AniThrowError(env, WmErrorCode::WM_ERROR_FB_PARAM_INVALID, "template is invalid");
        return false;
    }
    if (option.GetTitle().length() < TITLE_MIN_LEN || option.GetTitle().length() > TITLE_MAX_LEN) {
        TLOGE(WmsLogTag::WMS_SYSTEM, "[ANI]title length Exceed the limit %{public}zu", option.GetTitle().length());
        AniThrowError(env, WmErrorCode::WM_ERROR_FB_PARAM_INVALID, "title is invalid");
        return false;
    }
    if (option.GetContent().length() > CONTENT_MAX_LEN) {
        TLOGE(WmsLogTag::WMS_SYSTEM, "[ANI]content length Exceed the limit %{public}zu", option.GetContent().length());
        AniThrowError(env, WmErrorCode::WM_ERROR_FB_PARAM_INVALID, "content length Exceed the limit");
        return false;
    }
    if (option.GetIcon() != nullptr && option.GetIcon()->GetByteCount() > PIXEL_MAP_MAX_SIZE) {
        TLOGE(WmsLogTag::WMS_SYSTEM, "[ANI]icon size Exceed the limit %{public}d", option.GetIcon()->GetByteCount());
        AniThrowError(env, WmErrorCode::WM_ERROR_FB_PARAM_INVALID, "icon size Exceed the limit");
        return false;
    }
    if (!option.GetBackgroundColor().empty() && !ColorParser::IsValidColorNoAlpha(option.GetBackgroundColor())) {
        TLOGE(WmsLogTag::WMS_SYSTEM, "[ANI]backgroundColor is invalid");
        AniThrowError(env, WmErrorCode::WM_ERROR_FB_PARAM_INVALID, "backgroundColor is invalid");
        return false;
    }
    if (option.GetTemplate() == static_cast<uint32_t>(FloatingBallTemplate::STATIC) &&
        option.GetIcon() == nullptr) {
        TLOGE(WmsLogTag::WMS_SYSTEM, "[ANI]template %{public}u need icon", option.GetTemplate());
        AniThrowError(env, WmErrorCode::WM_ERROR_FB_PARAM_INVALID, "current template need icon");
        return false;
    }
    return true;
}

void AniFbController::startFloatingBallAni(ani_env* env,
                                           ani_object obj,
                                           ani_long nativeObj,
                                           ani_object paramsInterface)
{
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]start");
    if (!Permission::CheckCallingPermission("ohos.permission.USE_FLOAT_BALL")) {
        AniThrowError(env, WmErrorCode::WM_ERROR_NO_PERMISSION,
            "no permission ohos.permission.USE_FLOAT_BALL to start floatingBall");
        return;
    }
    // paramsInterface check
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]point paramsInterface = %{public}p", paramsInterface);
    if (paramsInterface == nullptr) {
        AniThrowError(env, WmErrorCode::WM_ERROR_FB_INTERNAL_ERROR, "[ANI]paramsInterface is nullptr");
        return;
    }
    ani_boolean isUndefined = false;
    ani_boolean isNull = false;
    env->Reference_IsUndefined(paramsInterface, &isUndefined);
    env->Reference_IsNull(paramsInterface, &isNull);
    if (isUndefined || isNull) {
        AniThrowError(env, WmErrorCode::WM_ERROR_FB_INTERNAL_ERROR, "[ANI]paramsInterface is undefined or null");
        return;
    }
    // check nullptr
    AniFbController* aniFbController = reinterpret_cast<AniFbController*>(nativeObj);
    if (aniFbController == nullptr) {
        std::string msg = "AniFbController* aniFbController for nativeObj is nullptr";
        AniThrowError(env, WmErrorCode::WM_ERROR_FB_INTERNAL_ERROR, msg);
        return;
    }
    // working
    aniFbController->OnstartFloatingBallAni(env, paramsInterface);
}

void AniFbController::OnstartFloatingBallAni(ani_env* env, ani_object paramsInterface)
{
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]start,point paramsInterface = %{public}p", paramsInterface);
    // fbOption
    FbOption fbOption;
    if (GetFbOption(env, paramsInterface, fbOption) == -1) {
        std::string errMsg = "[ANI]Invalid parameters, please check if title is null, or parameter is invalid";
        AniThrowError(env, WmErrorCode::WM_ERROR_FB_INTERNAL_ERROR, errMsg);
        return;
    }
    // check parameters
    if (checkParams(env, fbOption) == false) {
        AniThrowError(env, WmErrorCode::WM_ERROR_FB_PARAM_INVALID, "parameters is illegal");
        return;
    }
    // working
    sptr<FbOption> optionPtr = sptr<FbOption>::MakeSptr(fbOption);
    WMError errCode = fbController_->StartFloatingBall(optionPtr);
    // check result
    if (errCode != WMError::WM_OK) {
        TLOGE(WmsLogTag::WMS_SYSTEM, "[ANI]fbController_ is nullptr %{public}u",
            static_cast<int32_t>(WM_JS_TO_ERROR_CODE_MAP.at(errCode)));
        AniThrowError(env, WmErrorCode::WM_ERROR_FB_INTERNAL_ERROR, "[ANI]internal error");
        return;
    }
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]OnstartFloatingBallAni finish");
}

void AniFbController::updateFloatingBallAni(ani_env* env,
                                            ani_object obj,
                                            ani_long nativeObj,
                                            ani_object paramsInterface)
{
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]start");
    // check nullptr
    AniFbController* aniFbController = reinterpret_cast<AniFbController*>(nativeObj);
    if (aniFbController == nullptr) {
        std::string msg = "AniFbController* aniFbController for nativeObj is nullptr";
        AniThrowError(env, WmErrorCode::WM_ERROR_FB_INTERNAL_ERROR, msg);
        return;
    }
    // working
    aniFbController->OnupdateFloatingBallAni(env, paramsInterface);
}

void AniFbController::OnupdateFloatingBallAni(ani_env* env, ani_object paramsInterface)
{
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]start");
    // check nullptr
    if (fbController_ == nullptr) {
        AniThrowError(env, WmErrorCode::WM_ERROR_FB_INTERNAL_ERROR, "[ANI]AniFbController is nullptr");
        return;
    }
    // get fbOption
    FbOption fbOption;
    if (GetFbOption(env, paramsInterface, fbOption) == -1) {
        std::string errMsg = "[ANI]Invalid parameters, please check if title is null, or parameter is invalid";
        AniThrowError(env, WmErrorCode::WM_ERROR_FB_INTERNAL_ERROR, errMsg);
        return;
    }
    // check parameters
    if (checkParams(env, fbOption) == false) {
        AniThrowError(env, WmErrorCode::WM_ERROR_FB_PARAM_INVALID, "parameters is illegal");
        return;
    }
    // check nullptr
    sptr<FbOption> optionPtr = sptr<FbOption>::MakeSptr(fbOption);  // convert to sptr<FbOption>
    WMError errCode = fbController_->UpdateFloatingBall(optionPtr);
    // check result
    if (errCode != WMError::WM_OK) {
        TLOGE(WmsLogTag::WMS_SYSTEM, "[ANI]fbController_ is nullptr %{public}u",
            static_cast<int32_t>(WM_JS_TO_ERROR_CODE_MAP.at(errCode)));
        AniThrowError(env, WmErrorCode::WM_ERROR_FB_INTERNAL_ERROR, "[ANI]internal error");
        return;
    }
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]OnupdateFloatingBallAni finish");
}

void AniFbController::stopFloatingBallAni(ani_env* env, ani_object obj, ani_long nativeObj)
{
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]start");
    // check nullptr
    AniFbController* aniFbController = reinterpret_cast<AniFbController*>(nativeObj);
    if (aniFbController == nullptr) {
        std::string msg = "AniFbController* aniFbController for nativeObj is nullptr";
        AniThrowError(env, WmErrorCode::WM_ERROR_FB_INTERNAL_ERROR, msg);
        return;
    }
    // working and unregister
    if (aniFbController->OnstopFloatingBallAni(env)) {
        ani_ref undef = AniGetUndefined(env);
        aniFbController->OnUnRegisterCallback(env, FbListenerType::CLICK_CB, undef, aniFbController);
        aniFbController->OnUnRegisterCallback(env, FbListenerType::STATE_CHANGE_CB, undef, aniFbController);
    } else {
        AniThrowError(env, WmErrorCode::WM_ERROR_FB_INTERNAL_ERROR, "OnstopFloatingBallAni failed");
    }
}

bool AniFbController::OnstopFloatingBallAni(ani_env* env)
{
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]start");
    // check nullptr
    if (fbController_ == nullptr) {
        AniThrowError(env, WmErrorCode::WM_ERROR_FB_INTERNAL_ERROR, "[ANI]AniFbController is nullptr");
        return false;
    }
    // working
    WMError errCode = fbController_->StopFloatingBallFromClient();
    // check result
    if (errCode != WMError::WM_OK) {
        TLOGE(WmsLogTag::WMS_SYSTEM, "[ANI]AniFbController is nullptr %{public}u",
            static_cast<int32_t>(WM_JS_TO_ERROR_CODE_MAP.at(errCode)));
        AniThrowError(env, WmErrorCode::WM_ERROR_FB_INTERNAL_ERROR, "[ANI]internal error");
        return false;
    }
    return true;
}

ani_object AniFbController::getFloatingBallWindowInfoAni(ani_env* env, ani_object obj, ani_long nativeObj)
{
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]start");
    // check nullptr
    AniFbController* aniFbController = reinterpret_cast<AniFbController*>(nativeObj);
    if (aniFbController == nullptr) {
        std::string msg = "AniFbController* aniFbController for nativeObj is nullptr";
        return AniThrowError(env, WmErrorCode::WM_ERROR_FB_INTERNAL_ERROR, msg);
    }
    // working
    return aniFbController->OngetFloatingBallWindowInfoAni(env);
}

ani_object AniFbController::OngetFloatingBallWindowInfoAni(ani_env* env)
{
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]start");
    // check nullptr
    if (fbController_ == nullptr) {
        TLOGE(WmsLogTag::WMS_SYSTEM, "[ANI]AniFbController is nullptr");
        AniThrowError(env, WMError::WM_ERROR_FB_INTERNAL_ERROR, "[ANI]floating ball internal error");
        return static_cast<ani_object>(AniGetUndefined(env));
    }
    // get windowId
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]next");
    uint32_t windowId;
    WMError errCode = fbController_->GetFloatingBallWindowInfo(windowId);
    if (errCode != WMError::WM_OK) {
        TLOGE(WmsLogTag::WMS_SYSTEM, "[ANI]fbController_->GetFloatingBallWindowInfo failed: %{public}u",
            static_cast<int32_t>(WM_JS_TO_ERROR_CODE_MAP.at(errCode)));
        AniThrowError(env, WMError::WM_ERROR_FB_INTERNAL_ERROR, "[ANI]GetFloatingBallWindowInfo failed");
        return static_cast<ani_object>(AniGetUndefined(env));
    }
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]windowId is %{public}u", windowId);
    // wrap windowId to ani_interface(ani_object)
    return CreateFloatingBallWindowInfoObject(env, windowId);
}

// Wrap the windowId into an object available for the ets layer
ani_object AniFbController::CreateFloatingBallWindowInfoObject(ani_env* env, uint32_t& windowId)
{
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]wrap windowId to ani_interface(ani_object) start");
    // find class of interface
    ani_class cls = nullptr;
    ani_status ret;
    if ((ret = env->FindClass("@ohos.window.floatingBall.floatingBall.FloatingBallWindowInfoInner", &cls)) != ANI_OK) {
        TLOGD(WmsLogTag::WMS_SYSTEM, "[ANI]failed to find class FloatingBallWindowInfoInner %{public}u", ret);
        return static_cast<ani_object>(AniGetUndefined(env));
    }
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]FindClass result is %{public}u", ret);
    // find initFunc of interface
    ani_method initFunc = nullptr;
    if ((ret = env->Class_FindMethod(cls, "<ctor>", "i:", &initFunc)) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_SYSTEM, "[ANI]get ctor constructor failed %{public}u", ret);
        return static_cast<ani_object>(AniGetUndefined(env));
    }
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]ctor is %{public}u", ret);
    // init windowId of interface
    ani_object floatingBallWindowInfoObject = {};
    int windowIdAsInt = static_cast<int>(windowId);
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]windowIdAsInt is %{public}d", windowIdAsInt);
    if ((ret = env->Object_New(cls, initFunc, &floatingBallWindowInfoObject, windowIdAsInt)) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_SYSTEM, "[ANI]failed to create floatingBallWindowInfoObject %{public}p",
            floatingBallWindowInfoObject);
        return static_cast<ani_object>(AniGetUndefined(env));
    }
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]floatingBallWindowInfoObject is %{public}p", floatingBallWindowInfoObject);
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]wrap windowId to ani_interface(ani_object) finish");
    return floatingBallWindowInfoObject;
}

void AniFbController::restoreMainWindowAni(ani_env* env, ani_object obj, ani_long nativeObj, ani_object want)
{
    // check want
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]point want = %{public}p", want);
    if (want == nullptr) {
        TLOGE(WmsLogTag::WMS_SYSTEM, "[ANI]want is nullptr");
        return;
    }
    ani_boolean isUndefined = false;
    ani_boolean isNull = false;
    env->Reference_IsUndefined(want, &isUndefined);
    env->Reference_IsNull(want, &isNull);
    if (isUndefined || isNull) {
        AniThrowError(env, WmErrorCode::WM_ERROR_FB_INTERNAL_ERROR, "[ANI]want is undefined or null");
        return;
    }
    // check nullptr
    AniFbController* aniFbController = reinterpret_cast<AniFbController*>(nativeObj);
    if (aniFbController == nullptr) {
        std::string msg = "AniFbController* aniFbController for nativeObj is nullptr";
        AniThrowError(env, WmErrorCode::WM_ERROR_FB_INTERNAL_ERROR, msg);
        return;
    }
    // working
    aniFbController->OnrestoreMainWindowAni(env, want);
}

void AniFbController::OnrestoreMainWindowAni(ani_env* env, ani_object want)
{
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]start");
    // get AAFwk::Want
    AAFwk::Want wantValue;
    if (!AppExecFwk::UnwrapWant(env, want, wantValue)) {
        AniThrowError(env, WmErrorCode::WM_ERROR_FB_INTERNAL_ERROR, "unWrap want failed");
        return;
    }
    // working
    std::shared_ptr<AAFwk::Want> abilityWant = std::make_shared<AAFwk::Want>(wantValue);
    WMError errCode = fbController_->RestoreMainWindow(abilityWant);
    // check result
    if (errCode != WMError::WM_OK) {
        TLOGE(WmsLogTag::WMS_SYSTEM, "[ANI]fbController_->RestoreMainWindow failed: %{public}u",
            static_cast<int32_t>(WM_JS_TO_ERROR_CODE_MAP.at(errCode)));
        AniThrowError(env, WmErrorCode::WM_ERROR_FB_INTERNAL_ERROR, "[ANI]internal error");
        return;
    }
}

bool AniFbController::IsCallbackRegistered(ani_env* env, FbListenerType fbListenerType, ani_ref callback)
{
    // check typeCallbackListenerMap_
    if (typeCallbackListenerMap_.empty() ||
        typeCallbackListenerMap_.find(fbListenerType) == typeCallbackListenerMap_.end()) {
        TLOGI(WmsLogTag::DEFAULT, "[ANI]callback has not been registerted");
        return false;
    }
    // check typeCallbackListenerMap_[fbListenerType]
    for (auto iter = typeCallbackListenerMap_[fbListenerType].begin();
            iter != typeCallbackListenerMap_[fbListenerType].end(); ++iter) {
        ani_boolean isEquals = 0;
        env->Reference_StrictEquals(callback, iter->first, &isEquals);
        if (isEquals) {
            TLOGW(WmsLogTag::DEFAULT, "[ANI]callback has already been registered");
            return true;
        }
    }
    // final result
    return false;
}

void AniFbController::registerFbOnClickCallback(ani_env* env, ani_object obj, ani_long nativeObj, ani_ref callback)
{
    TLOGI(WmsLogTag::DEFAULT, "[ANI]start");
    // check nullptr
    AniFbController* aniFbController = reinterpret_cast<AniFbController*>(nativeObj);
    if (aniFbController == nullptr) {
        std::string msg = "AniFbController* aniFbController for nativeObj is nullptr";
        AniThrowError(env, WmErrorCode::WM_ERROR_FB_INTERNAL_ERROR, msg);
        return;
    }
    // working
    aniFbController->OnRegisterFbOnClickCallback(env, callback, aniFbController);
}

void AniFbController::OnRegisterFbOnClickCallback(ani_env* env, ani_ref callback, AniFbController*& aniFbController)
{
    TLOGI(WmsLogTag::DEFAULT, "[ANI]start");
    // working
    WmErrorCode ret = aniFbController->RegisterListenerOnClick(env, callback);
    // check result
    if (ret != WmErrorCode::WM_OK) {
        AniThrowError(env, ret, "[ANI]fbController_->RegisterListener failed");
        return;
    }
}

WmErrorCode AniFbController::RegisterListenerOnClick(ani_env* env, ani_ref callback)
{
    TLOGI(WmsLogTag::DEFAULT, "[ANI]start");
    std::lock_guard<std::mutex> lock(mtx_);

    // IsCallbackRegistered
    if (IsCallbackRegistered(env, FbListenerType::CLICK_CB, callback)) {
        TLOGI(WmsLogTag::DEFAULT, "[ANI]OnClick callback has already been registered");
        return WmErrorCode::WM_OK;
    }
    // parameters prepare
    ani_ref cbRef{};
    if (env->GlobalReference_Create(callback, &cbRef) != ANI_OK) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI]create global ref fail");
        return WmErrorCode::WM_ERROR_STATE_ABNORMALLY;
    };
    ani_vm* vm = nullptr;
    ani_status aniRet = env->GetVM(&vm);
    if (aniRet != ANI_OK || vm == nullptr) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI]Get VM failed, ret: %{public}u", aniRet);
        return WmErrorCode::WM_ERROR_STATE_ABNORMALLY;
    }
    // listener to instance
    auto fbControllerListener = sptr<AniFbWindowListener>::MakeSptr(env, vm, cbRef);
    if (fbControllerListener == nullptr) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI]New AniFbWindowListener failed");
        return WmErrorCode::WM_ERROR_STATE_ABNORMALLY;
    }
    // SetMainEventHandler
    fbControllerListener->SetMainEventHandler();
    // working
    WmErrorCode ret = ProcessOnClickListener(fbControllerListener);
    if (ret != WmErrorCode::WM_OK) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI]ProcessOnClickListener failed");
        return ret;
    }
    // save in typeCallbackListenerMap_
    typeCallbackListenerMap_[FbListenerType::CLICK_CB][cbRef] = fbControllerListener;
    TLOGI(WmsLogTag::DEFAULT, "[ANI]Register RegisterListenerOnClick success! callback map size: %{public}zu",
        typeCallbackListenerMap_[FbListenerType::CLICK_CB].size());
    // final result
    return WmErrorCode::WM_OK;
}

WmErrorCode AniFbController::ProcessOnClickListener(sptr<AniFbWindowListener>& listener)
{
    TLOGI(WmsLogTag::DEFAULT, "[ANI]start");
    // working
    WMError ret = WMError::WM_OK;
    ret = fbController_->RegisterFbClickObserver(listener);
    // convert result
    WmErrorCode res = static_cast<WmErrorCode>(ret);
    TLOGI(WmsLogTag::DEFAULT, "[ANI]finish, res is %{public}u", res);
    return res;
}

void AniFbController::registerFbOnStateChangeCallback(ani_env* env,
                                                      ani_object obj,
                                                      ani_long nativeObj,
                                                      ani_ref callback)
{
    TLOGI(WmsLogTag::DEFAULT, "[ANI]start");
    // check nullptr
    AniFbController* aniFbController = reinterpret_cast<AniFbController*>(nativeObj);
    if (aniFbController == nullptr) {
        std::string msg = "AniFbController* aniFbController for nativeObj is nullptr";
        AniThrowError(env, WmErrorCode::WM_ERROR_FB_INTERNAL_ERROR, msg);
        return;
    }
    // working
    aniFbController->OnRegisterFbOnStateChangeCallback(env, callback, aniFbController);
}

void AniFbController::OnRegisterFbOnStateChangeCallback(ani_env* env,
                                                        ani_ref callback,
                                                        AniFbController*& aniFbController)
{
    TLOGI(WmsLogTag::DEFAULT, "[ANI]start");
    // working
    WmErrorCode ret = aniFbController->RegisterListenerOnStateChange(env, callback);
    // check result
    if (ret != WmErrorCode::WM_OK) {
        AniThrowError(env, ret, "[ANI]fbController_->RegisterListener failed");
        return;
    }
}

WmErrorCode AniFbController::RegisterListenerOnStateChange(ani_env* env, ani_ref callback)
{
    TLOGI(WmsLogTag::DEFAULT, "[ANI]start");
    std::lock_guard<std::mutex> lock(mtx_);
    // IsCallbackRegistered
    if (IsCallbackRegistered(env, FbListenerType::STATE_CHANGE_CB, callback)) {
        TLOGI(WmsLogTag::DEFAULT, "[ANI]OnStateChange callback has already been registered");
        return WmErrorCode::WM_OK;
    }
    // parameters prepare
    ani_ref cbRef{};
    if (env->GlobalReference_Create(callback, &cbRef) != ANI_OK) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI]create global ref fail");
        return WmErrorCode::WM_ERROR_STATE_ABNORMALLY;
    };
    ani_vm* vm = nullptr;
    ani_status aniRet = env->GetVM(&vm);
    if (aniRet != ANI_OK || vm == nullptr) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI]Get VM failed, ret: %{public}u", aniRet);
        return WmErrorCode::WM_ERROR_STATE_ABNORMALLY;
    }
    // listener to instance
    auto fbControllerListener = sptr<AniFbWindowListener>::MakeSptr(env, vm, cbRef);
    if (fbControllerListener == nullptr) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI]New AniFbWindowListener failed");
        return WmErrorCode::WM_ERROR_STATE_ABNORMALLY;
    }
    // SetMainEventHandler
    fbControllerListener->SetMainEventHandler();
    // working
    WmErrorCode ret = ProcessOnStateChangeListener(fbControllerListener);
    if (ret != WmErrorCode::WM_OK) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI]ProcessOnStateChangeListener failed");
        return ret;
    }
    // save in typeCallbackListenerMap_
    typeCallbackListenerMap_[FbListenerType::STATE_CHANGE_CB][cbRef] = fbControllerListener;
    // log
    TLOGI(WmsLogTag::DEFAULT,
        "[ANI]Register RegisterListenerOnStateChange success! callback map size: %{public}zu",
        typeCallbackListenerMap_[FbListenerType::STATE_CHANGE_CB].size());
    return WmErrorCode::WM_OK;
}

WmErrorCode AniFbController::ProcessOnStateChangeListener(sptr<AniFbWindowListener>& listener)
{
    TLOGI(WmsLogTag::DEFAULT, "[ANI]start");
    // working
    WMError ret = WMError::WM_OK;
    TLOGI(WmsLogTag::DEFAULT, "[ANI]RegisterFbLifecycle start");
    ret = fbController_->RegisterFbLifecycle(listener);
    // convert result
    WmErrorCode res = static_cast<WmErrorCode>(ret);
    TLOGI(WmsLogTag::DEFAULT, "[ANI]finish, res is %{public}u", res);
    return res;
};

void AniFbController::unRegisterFbOnClickCallback(ani_env* env,
                                                  ani_object obj,
                                                  ani_long nativeObj,
                                                  ani_ref callback)
{
    TLOGI(WmsLogTag::DEFAULT, "[ANI]start");
    // check nullptr
    AniFbController* aniFbController = reinterpret_cast<AniFbController*>(nativeObj);
    if (aniFbController == nullptr) {
        std::string msg = "AniFbController* aniFbController for nativeObj is nullptr";
        AniThrowError(env, WmErrorCode::WM_ERROR_FB_INTERNAL_ERROR, msg);
        return;
    }
    // working
    aniFbController->OnUnRegisterCallback(env, FbListenerType::CLICK_CB, callback, aniFbController);
}

void AniFbController::unRegisterFbOnStateChangeCallback(ani_env* env,
                                                        ani_object obj,
                                                        ani_long nativeObj,
                                                        ani_ref callback)
{
    TLOGI(WmsLogTag::DEFAULT, "[ANI]");
    // check nullptr
    AniFbController* aniFbController = reinterpret_cast<AniFbController*>(nativeObj);
    if (aniFbController == nullptr) {
        std::string msg = "AniFbController* aniFbController for nativeObj is nullptr";
        AniThrowError(env, WmErrorCode::WM_ERROR_FB_INTERNAL_ERROR, msg);
        return;
    }
    // working
    aniFbController->OnUnRegisterCallback(env, FbListenerType::STATE_CHANGE_CB, callback, aniFbController);
}

void AniFbController::OnUnRegisterCallback(ani_env* env,
                                           FbListenerType fbListenerType,
                                           ani_ref callback,
                                           AniFbController*& aniFbController)
{
    TLOGI(WmsLogTag::DEFAULT, "[ANI]start");
    std::lock_guard<std::mutex> lock(mtx_);
    // registerted check
    if (typeCallbackListenerMap_.empty() ||
        typeCallbackListenerMap_.find(fbListenerType) == typeCallbackListenerMap_.end()) {
        TLOGW(WmsLogTag::DEFAULT, "[ANI]FbListenerType Code %{public}u was not registerted", fbListenerType);
    }
    // working
    ani_boolean isUndef = ANI_FALSE;
    env->Reference_IsUndefined(callback, &isUndef);
    if (isUndef == ANI_TRUE) {
        TLOGI(WmsLogTag::WMS_SYSTEM,
            "[ANI]FbListenerType code %{public}u , start unregister all callback", fbListenerType);
        for (auto it = typeCallbackListenerMap_[fbListenerType].begin();
            it != typeCallbackListenerMap_[fbListenerType].end();) {
            WMError ret = aniFbController->UnRegisterListener(fbListenerType, it->second);
            if (ret != WMError::WM_OK) {
                TLOGE(WmsLogTag::DEFAULT, "[ANI]Unregister FbListenerType code %{public}u failed", fbListenerType);
            }
            env->GlobalReference_Delete(it->second->GetAniCallback());
            it->second->SetAniCallback(nullptr);
            typeCallbackListenerMap_[fbListenerType].erase(it++);
        }
        TLOGI(WmsLogTag::DEFAULT,
            "[ANI]FbListenerType code %{public}u ,finish unregister all callback", fbListenerType);
    } else {
        TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]FbListenerType %{public}u,start unregister one callback", fbListenerType);
        for (auto it = typeCallbackListenerMap_[fbListenerType].begin();
            it != typeCallbackListenerMap_[fbListenerType].end();
            ++it) {
            ani_boolean isEquals = 0;
            env->Reference_StrictEquals(callback, it->first, &isEquals);
            TLOGI(WmsLogTag::DEFAULT, "[ANI]callback isEquals:%{public}d", static_cast<int32_t>(isEquals));
            if (!isEquals) {continue;}
            WMError ret = aniFbController->UnRegisterListener(fbListenerType, it->second);
            if (ret != WMError::WM_OK) {
                TLOGE(WmsLogTag::DEFAULT, "[ANI]Unregister FbListenerType code %{public}u failed", fbListenerType);
            }
            env->GlobalReference_Delete(it->second->GetAniCallback());
            it->second->SetAniCallback(nullptr);
            typeCallbackListenerMap_[fbListenerType].erase(it);
            break;
        }
        TLOGI(WmsLogTag::DEFAULT, "[ANI]FbListenerType %{public}u ,finish unregister one callback", fbListenerType);
    }
    // erase fbListenerType when there is no callback in one FbListenerType
    if (typeCallbackListenerMap_[fbListenerType].empty()) {typeCallbackListenerMap_.erase(fbListenerType);}
    // log
    logTypeCallbackListenerMapSize(fbListenerType);
}

void AniFbController::logTypeCallbackListenerMapSize(FbListenerType fbListenerType)
{
    switch (fbListenerType) {
        case FbListenerType::CLICK_CB:
            TLOGI(WmsLogTag::DEFAULT, "[ANI]latest CLICK_CB callback map size: %{public}zu",
                typeCallbackListenerMap_[FbListenerType::CLICK_CB].size());
            break;
        case FbListenerType::STATE_CHANGE_CB:
            TLOGI(WmsLogTag::DEFAULT, "[ANI]latest STATE_CHANGE_CB map size: %{public}zu",
                typeCallbackListenerMap_[FbListenerType::STATE_CHANGE_CB].size());
            break;
        default:
            TLOGE(WmsLogTag::DEFAULT, "[ANI]FbListenerType code %{public}u is invalid", fbListenerType);
            break;
    }
}

WMError AniFbController::UnRegisterListener(FbListenerType fbListenerType, sptr<AniFbWindowListener>& listener)
{
    switch (fbListenerType) {
        case FbListenerType::CLICK_CB:
            TLOGI(WmsLogTag::DEFAULT, "[ANI]start fbController_->UnRegisterFbClickObserver(listener)");
            return fbController_->UnRegisterFbClickObserver(listener);
        case FbListenerType::STATE_CHANGE_CB:
            TLOGI(WmsLogTag::DEFAULT, "[ANI]start fbController_->UnRegisterFbLifecycle(listener)");
            return fbController_->UnRegisterFbLifecycle(listener);
        default:
            TLOGE(WmsLogTag::DEFAULT, "[ANI]FbListenerType code %{public}u is invalid", fbListenerType);
            return WMError::WM_ERROR_FB_PARAM_INVALID;
    }
}
} // namespace Rosen
} // namespace OHOS

ani_status OHOS::Rosen::ANI_Controller_Constructor(ani_vm *vm, uint32_t *result)
{
    // ets ANI Construct
    ani_status ret;
    ani_env* env;
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]start");
    if ((ret = vm->GetEnv(ANI_VERSION_1, &env)) != ANI_OK) {
        TLOGE(WmsLogTag::WMS_SYSTEM, "[ANI]null env");
        return ANI_NOT_FOUND;
    }
    // find ets namespace from @ohos.window.floatingBall.ets
    ani_class cls = nullptr;
    if ((ret = env->FindClass("@ohos.window.floatingBall.floatingBall.FbControllerInternal", &cls)) != ANI_OK) {
        TLOGD(WmsLogTag::WMS_SYSTEM,
            "[ANI]no class %{public}u, failed to find @ohos.window.floatingBall.floatingBall.FbControllerInternal",
            ret);
        return ANI_NOT_FOUND;
    }
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]FindClass finish");
    // Bind ets and cpp
    std::array methods = {
        ani_native_function {"startFloatingBallNative", nullptr,
            reinterpret_cast<void*>(AniFbController::startFloatingBallAni)},
        ani_native_function {"updateFloatingBallNative", nullptr,
            reinterpret_cast<void*>(AniFbController::updateFloatingBallAni)},
        ani_native_function {"stopFloatingBallNative", "l:",
            reinterpret_cast<void*>(AniFbController::stopFloatingBallAni)},
        ani_native_function {"getFloatingBallWindowInfoNative", nullptr,
            reinterpret_cast<void*>(AniFbController::getFloatingBallWindowInfoAni)},
        ani_native_function {"restoreMainWindowNative", nullptr,
            reinterpret_cast<void*>(AniFbController::restoreMainWindowAni)},
        ani_native_function {"onClickNative", nullptr,
            reinterpret_cast<void*>(AniFbController::registerFbOnClickCallback)},
        ani_native_function {"onStateChangeNative", nullptr,
            reinterpret_cast<void*>(AniFbController::registerFbOnStateChangeCallback)},
        ani_native_function {"offClickNative", nullptr,
            reinterpret_cast<void*>(AniFbController::unRegisterFbOnClickCallback)},
        ani_native_function {"offStateChangeNative", nullptr,
            reinterpret_cast<void*>(AniFbController::unRegisterFbOnStateChangeCallback)},
    };
    // Bind each method in the array
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]bind method start");
    for (auto method: methods) {
        if ((ret = env->Class_BindNativeMethods(cls, &method, 1u)) != ANI_OK) {
            TLOGE(WmsLogTag::WMS_SYSTEM, "[ANI]bind window method fail %{public}u, %{public}s, %{public}s",
                ret, method.name, method.signature);
            return ANI_NOT_FOUND;
        }
    }
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]bind method finish");
    // Init and log
    *result = ANI_VERSION_1;
    TLOGI(WmsLogTag::WMS_SYSTEM, "[ANI]finish");
    return ANI_OK;
}