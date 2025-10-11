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

#include "ani_window_animation_utils.h"

#include <accesstoken_kit.h>
#include <ipc_skeleton.h>
#include <tokenid_kit.h>
#include "window_manager_hilog.h"

namespace OHOS {
namespace Rosen {
namespace {
ani_status CallAniMethodVoid(ani_env *env, ani_object object, ani_class cls,
    const char* method, const char* signature, ...)
{
    ani_method aniMethod;
    ani_status ret = env->Class_FindMethod(cls, method, signature, &aniMethod);
    if (ret != ANI_OK) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI] method:%{public}s not found", method);
        return ret;
    }
    va_list args;
    va_start(args, signature);
    ret = env->Object_CallMethod_Void_V(object, aniMethod, args);
    va_end(args);
    if (ret != ANI_OK) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI] fail to call method:%{public}s", method);
    }
    return ret;
}

ani_status CallAniMethodVoid(ani_env *env, ani_object object, const char* cls,
    const char* method, const char* signature, ...)
{
    ani_class aniClass;
    ani_status ret = env->FindClass(cls, &aniClass);
    if (ret != ANI_OK) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI] class:%{public}s not found", cls);
        return ret;
    }
    ani_method aniMethod;
    ret = env->Class_FindMethod(aniClass, method, nullptr, &aniMethod);
    if (ret != ANI_OK) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI]2 class:%{public}s method:%{public}s not found, ret:%{public}d",
            cls, method, ret);
        return ret;
    }
    va_list args;
    va_start(args, signature);
    ret = env->Object_CallMethod_Void_V(object, aniMethod, args);
    if (ret != ANI_OK) {
        TLOGE(WmsLogTag::DEFAULT, "[ANI] fail to call method:%{public}s", method);
    }
    va_end(args);
    return ret;
}

ani_object CreateAniUndefined(ani_env* env)
{
    ani_ref aniRef;
    env->GetUndefined(&aniRef);
    return static_cast<ani_object>(aniRef);
}

std::string GetAnimationTypeItemName(AnimationType type)
{
    std::string name = "END";
    switch (type)
    {
    case AnimationType::FADE_IN_OUT:
        name = "FADE_IN_OUT";
        break;
    case AnimationType::FADE_IN:
        name = "FADE_IN";
        break;
    case AnimationType::SEE_THE_WORLD:
        name = "SEE_THE_WORLD";
        break;
    default:
        break;
    }
    return name;
}
}
bool IsSystemCalling()
{
    uint64_t accessTokenID = IPCSkeleton::GetCallingFullTokenID();
    return Security::AccessToken::TokenIdKit::IsSystemAppByFullTokenID(accessTokenID);
}

ani_object ConvertTransitionAnimationToAniValue(napi_env env, std::shared_ptr<TransitionAnimation> transitionAnimation)
{
    ani_class aniClass;
    ani_status ret = env->FindClass("L@ohos/window/window/TransitionAnimationInternal;", &aniClass);
    if (ret != ANI_OK) {
        TLOGE(WmsLogTag::WMS_ROTATION, "[ANI] class not found");
        return CreateAniUndefined(env);
    }
    ani_method aniCtor;
    ret = env->Class_FindMethod(aniClass, "<ctor>", nullptr, &aniCtor);
    if (ret != ANI_OK) {
        TLOGE(WmsLogTag::WMS_ROTATION, "[ANI] ctor not found");
        return CreateAniUndefined(env);
    }
    ani_object transitionAnimation;
    ret = env->Object_New(aniClass, aniCtor, &transitionAnimation);
    if (ret != ANI_OK) {
        TLOGE(WmsLogTag::WMS_ROTATION, "[ANI] failed to new obj");
        return CreateAniUndefined(env);
    }
    ani_object windowAnimationOption;
    windowAnimationOption = ConvertWindowAnimationOptionToAniValue(env, transitionAnimation->config);
    if (windowAnimationOption == nullptr) {
        TLOGE(WmsLogTag::WMS_ROTATION, "[ANI] Convert window animation config value failed");
        return CreateAniUndefined(env);
    }

    ret = CallAniMethodVoid(env, transitionAnimation, aniClass, "<set>config", nullptr,
        windowAnimationOption);
    if (ret != ANI_OK) {
        TLOGE(WmsLogTag::WMS_ROTATION, "[ANI] set config failed");
        return CreateAniUndefined(env);
    }
    ret = CallAniMethodVoid(env, transitionAnimation, aniClass, "<set>opacity", nullptr,
        transitionAnimation->opacity);
    if (ret != ANI_OK) {
        TLOGE(WmsLogTag::WMS_ROTATION, "[ANI] set opacity failed");
        return CreateAniUndefined(env);
    }
    return transitionAnimation;
}

ani_object ConvertStartAnimationOptionsToJsValue(napi_env env,
    std::shared_ptr<StartAnimationOptions> startAnimationOptions)
{
    napi_value objValue = nullptr;
    if (!startAnimationOptions) {
        return objValue;
    }
    CHECK_NAPI_CREATE_OBJECT_RETURN_IF_NULL(env, objValue);
    NAPI_CHECK_RETURN_IF_NULL(napi_set_named_property(env, objValue, "type",
        CreateJsValue(env, startAnimationOptions->animationType)),
        "ConvertStartAnimationOptionsToJsValue failed");
    return objValue;
}

ani_object ConvertStartAnimationSystemOptionsToAniValue(napi_env env,
    std::shared_ptr<StartAnimationSystemOptions> startAnimationSystemOptions)
{
    ani_class aniClass;
    ani_status ret = env->FindClass("L@ohos/window/window/StartAnimationSystemParamsInternal;", &aniClass);
    if (ret != ANI_OK) {
        TLOGE(WmsLogTag::WMS_ROTATION, "[ANI] class not found");
        return nullptr;
    }
    ani_method aniCtor;
    ret = env->Class_FindMethod(aniClass, "<ctor>", nullptr, &aniCtor);
    if (ret != ANI_OK) {
        TLOGE(WmsLogTag::WMS_ROTATION, "[ANI] ctor not found");
        return nullptr;
    }
    ani_object systemParamsObj;
    ret = env->Object_New(aniClass, aniCtor, &systemParamsObj);
    if (ret != ANI_OK) {
        TLOGE(WmsLogTag::WMS_ROTATION, "[ANI] failed to new obj");
        return nullptr;
    }

    ani_enum animationType;
    ret = env->FindEnum("L@ohos/window/window/AnimationType;", &animationType);
    if (ret != ANI_OK) {
        TLOGE(WmsLogTag::WMS_ROTATION, "[ANI] failed to FindEnum");
        return AniWindowUtils::CreateAniUndefined(env);
    }
    ani_enum_item animationTypeItem;
    std::string itemName = GetAnimationTypeItemName(startAnimationSystemOptions->animationType);
    ret = env->Enum_GetEnumItemByName(animationTypeItem, itemName.c_str(), &rotationChangeTypeItem);
    if (ret != ANI_OK) {
        TLOGE(WmsLogTag::WMS_ROTATION, "[ANI] Enum_GetEnumItemByName failed");
        return AniWindowUtils::CreateAniUndefined(env);
    }

    ret = CallAniMethodVoid(env, animationConfigObj, aniClass, "<set>type", nullptr, startAnimationSystemOptions->animationType);
    NAPI_CHECK_RETURN_IF_NULL(napi_set_named_property(env, objValue, "type",
        CreateJsValue(env, startAnimationSystemOptions->animationType)),
        "ConvertStartAnimationSystemOptionsToJsValue failed");
    if (startAnimationSystemOptions->animationConfig != nullptr) {
        napi_value configJsValue = ConvertWindowAnimationOptionToJsValue(env,
            *(startAnimationSystemOptions->animationConfig));
        if (configJsValue != nullptr) {
            NAPI_CHECK_RETURN_IF_NULL(napi_set_named_property(env, objValue, "animationConfig", configJsValue),
                "Set animationConfig failed");
        } else {
            TLOGE(WmsLogTag::WMS_ANIMATION, "ConvertWindowAnimationOptionToJsValue failed");
        }
    }
    return systemParamsObj;
}

ani_object ConvertWindowAnimationOptionToAniValue(napi_env env,
    const WindowAnimationOption& animationConfig)
{
    ani_class aniClass;
    ani_status ret = env->FindClass("L@ohos/window/window/WindowAnimationConfigInternal;", &aniClass);
    if (ret != ANI_OK) {
        TLOGE(WmsLogTag::WMS_ROTATION, "[ANI] class not found");
        return nullptr;
    }
    ani_method aniCtor;
    ret = env->Class_FindMethod(aniClass, "<ctor>", nullptr, &aniCtor);
    if (ret != ANI_OK) {
        TLOGE(WmsLogTag::WMS_ROTATION, "[ANI] ctor not found");
        return nullptr;
    }
    ani_object animationConfigObj;
    ret = env->Object_New(aniClass, aniCtor, &animationConfigObj);
    if (ret != ANI_OK) {
        TLOGE(WmsLogTag::WMS_ROTATION, "[ANI] failed to new obj");
        return nullptr;
    }
    ret = CallAniMethodVoid(env, animationConfigObj, aniClass, "<set>curve", nullptr, animationConfig.curve);
    if (ret != ANI_OK) {
        TLOGE(WmsLogTag::WMS_ROTATION, "[ANI] set curve failed");
        return nullptr;
    }

    switch (animationConfig.curve) {
        case WindowAnimationCurve::LINEAR: {
            ret = CallAniMethodVoid(env, animationConfigObj, aniClass, "<set>duration", nullptr, animationConfig.duration);
            break;
        }
        case WindowAnimationCurve::CUBIC_BEZIER: {
            ret = CallAniMethodVoid(env, animationConfigObj, aniClass, "<set>duration", nullptr, animationConfig.duration);
            [[fallthrough]];
        }
        case WindowAnimationCurve::INTERPOLATION_SPRING: {
            ani_array_ref params = nullptr;
            for (uint32_t i = 0; i < ANIMATION_PARAM_SIZE; ++i) {
                if (env->Array_Set_Ref(params, i, static_cast<double>(animationConfig.param[i])) != ANI_OK) {
                    TLOGE(WmsLogTag::WMS_LIFE, "[ANI] set params failed");
                    return nullptr;
                }
            }
            ret = CallAniMethodVoid(env, animationConfigObj, aniClass, "<set>param", nullptr, params);
            break;
        }
        default:
            break;
    }
    if (ret != ANI_OK) {
        TLOGE(WmsLogTag::WMS_ROTATION, "[ANI] Convert animation config ani object failed");
        return nullptr;
    }
    return animationConfigObj;
}

bool ConvertTransitionAnimationFromJsValue(napi_env env, napi_value jsObject, TransitionAnimation& transitionAnimation,
    WmErrorCode& result)
{
    napi_value jsAnimationConfig = nullptr;
    napi_get_named_property(env, jsObject, "config", &jsAnimationConfig);
    if (!ConvertWindowAnimationOptionFromJsValue(env, jsAnimationConfig, transitionAnimation.config, result) ||
        !CheckWindowAnimationOption(env, transitionAnimation.config, result)) {
        return false;
    }
    double opacity = 1.0f;
    napi_value jsOpacityValue = nullptr;
    napi_get_named_property(env, jsObject, "opacity", &jsOpacityValue);
    napi_valuetype type = napi_undefined;
    napi_typeof(env, jsOpacityValue, &type);
    if (type != napi_undefined) {
        if (!ConvertFromJsValue(env, jsOpacityValue, opacity)) {
            result = WmErrorCode::WM_ERROR_INVALID_PARAM;
            return false;
        } else if (opacity < 0.0 || opacity > 1.0) {
            result = WmErrorCode::WM_ERROR_ILLEGAL_PARAM;
            return false;
        }
    }
    transitionAnimation.opacity = static_cast<float>(opacity);
    return true;
}

bool ConvertStartAnimationOptionsFromJsValue(napi_env env, napi_value jsObject,
    StartAnimationOptions& startAnimationOptions)
{
    uint32_t animationType = 0;
    if (!ParseJsValue(jsObject, env, "type", animationType)) {
        return false;
    }
    if (animationType >= static_cast<uint32_t>(AnimationType::END)) {
        return false;
    }
    startAnimationOptions.animationType = static_cast<AnimationType>(animationType);
    return true;
}

bool ConvertStartAnimationSystemOptionsFromJsValue(napi_env env, napi_value jsObject,
    StartAnimationSystemOptions& startAnimationSystemOptions)
{
    WmErrorCode result = WmErrorCode::WM_OK;
    uint32_t animationType = 0;
    if (!ParseJsValue(jsObject, env, "type", animationType)) {
        return false;
    }
    if (animationType >= static_cast<uint32_t>(AnimationType::END)) {
        return false;
    }
    startAnimationSystemOptions.animationType = static_cast<AnimationType>(animationType);
    bool hasAnimationConfig = false;
    napi_has_named_property(env, jsObject, "animationConfig", &hasAnimationConfig);
    if (!hasAnimationConfig) {
        return true;
    }
    napi_value jsAnimationConfig = nullptr;
    napi_get_named_property(env, jsObject, "animationConfig", &jsAnimationConfig);
    startAnimationSystemOptions.animationConfig = std::make_shared<WindowAnimationOption>();
    if (!ConvertWindowAnimationOptionFromJsValue(env, jsAnimationConfig, *(startAnimationSystemOptions.animationConfig),
        result) || !CheckWindowAnimationOption(env, *(startAnimationSystemOptions.animationConfig), result)) {
        startAnimationSystemOptions.animationConfig = nullptr;
    }
    return true;
}

bool ConvertWindowCreateParamsFromJsValue(napi_env env, napi_value jsObject,
    WindowCreateParams& windowCreateParams)
{
    bool hasAnimationParams = false;
    napi_has_named_property(env, jsObject, "animationParams", &hasAnimationParams);
    if (hasAnimationParams) {
        napi_value jsAnimationParams = nullptr;
        napi_get_named_property(env, jsObject, "animationParams", &jsAnimationParams);
        windowCreateParams.animationParams = std::make_shared<StartAnimationOptions>();
        if (!ConvertStartAnimationOptionsFromJsValue(env, jsAnimationParams, *(windowCreateParams.animationParams))) {
            windowCreateParams.animationParams = nullptr;
        }
    }
    bool hasAnimationSystemParams = false;
    napi_has_named_property(env, jsObject, "systemAnimationParams", &hasAnimationSystemParams);
    if (hasAnimationSystemParams && IsSystemCalling()) {
        napi_value jsAnimationSystemParams = nullptr;
        napi_get_named_property(env, jsObject, "systemAnimationParams", &jsAnimationSystemParams);
        windowCreateParams.animationSystemParams = std::make_shared<StartAnimationSystemOptions>();
        if (!ConvertStartAnimationSystemOptionsFromJsValue(env, jsAnimationSystemParams,
            *(windowCreateParams.animationSystemParams))) {
            windowCreateParams.animationSystemParams = nullptr;
        }
    }
    return true;
}

bool CheckWindowAnimationOption(napi_env env, WindowAnimationOption& animationConfig, WmErrorCode& result)
{
    switch (animationConfig.curve) {
        case WindowAnimationCurve::LINEAR: {
            if (animationConfig.duration > ANIMATION_MAX_DURATION) {
                TLOGE(WmsLogTag::WMS_ANIMATION, "Duration is invalid: %{public}u", animationConfig.duration);
                result = WmErrorCode::WM_ERROR_ILLEGAL_PARAM;
                return false;
            }
            break;
        }
        case WindowAnimationCurve::INTERPOLATION_SPRING: {
            for (uint32_t i = 1; i < ANIMATION_PARAM_SIZE; ++i) {
                if (!GreatNotEqual(animationConfig.param[i], 0.0f)) {
                    TLOGI(WmsLogTag::WMS_ANIMATION, "Interpolation spring param %{public}u is invalid: %{public}f",
                        i, animationConfig.param[i]);
                    animationConfig.param[i] = 1.0f;
                }
            }
            break;
        }
        case WindowAnimationCurve::CUBIC_BEZIER: {
            if (animationConfig.duration > ANIMATION_MAX_DURATION) {
                TLOGE(WmsLogTag::WMS_ANIMATION, "Duration is invalid: %{public}u", animationConfig.duration);
                result = WmErrorCode::WM_ERROR_ILLEGAL_PARAM;
                return false;
            }
            break;
        }
        default:
            result = WmErrorCode::WM_ERROR_ILLEGAL_PARAM;
            return false;
    }
    return true;
}

bool ConvertWindowAnimationOptionFromJsValue(napi_env env, napi_value jsAnimationConfig,
    WindowAnimationOption& animationConfig, WmErrorCode& result)
{
    if (jsAnimationConfig == nullptr) {
        result = WmErrorCode::WM_ERROR_INVALID_PARAM;
        return false;
    }
    uint32_t curve = 0;
    if (!ParseJsValue(jsAnimationConfig, env, "curve", curve)) {
        result = WmErrorCode::WM_ERROR_INVALID_PARAM;
        return false;
    }
    animationConfig.curve = static_cast<WindowAnimationCurve>(curve);
    uint32_t duration = 0;
    std::array<double, ANIMATION_PARAM_SIZE> params;
    switch (curve) {
        case static_cast<uint32_t>(WindowAnimationCurve::LINEAR): {
            if (!ParseJsValue(jsAnimationConfig, env, "duration", duration)) {
                result = WmErrorCode::WM_ERROR_INVALID_PARAM;
                return false;
            }
            animationConfig.duration = duration;
            break;
        }
        case static_cast<uint32_t>(WindowAnimationCurve::CUBIC_BEZIER): {
            if (!ParseJsValue(jsAnimationConfig, env, "duration", duration)) {
                result = WmErrorCode::WM_ERROR_INVALID_PARAM;
                return false;
            }
            animationConfig.duration = duration;
            [[fallthrough]];
        }
        case static_cast<uint32_t>(WindowAnimationCurve::INTERPOLATION_SPRING): {
            napi_value paramsValue = nullptr;
            napi_get_named_property(env, jsAnimationConfig, "param", &paramsValue);
            for (uint32_t i = 0; i < ANIMATION_PARAM_SIZE; ++i) {
                napi_value element;
                napi_get_element(env, paramsValue, i, &element);
                if (!ConvertFromJsValue(env, element, params[i])) {
                    result = WmErrorCode::WM_ERROR_INVALID_PARAM;
                    return false;
                }
                animationConfig.param[i] = static_cast<float>(params[i]);
            }
            break;
        }
        default:
            result = WmErrorCode::WM_ERROR_ILLEGAL_PARAM;
            return false;
    }
    return true;
}
} // namespace Rosen
} // namespace OHOS
