/*
 * Copyright (c) 2024-2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#define KOALA_INTEROP_MODULE NotSpecifiedInteropModule
#include "native/ohos.h"

OH_OHOS_EmbeddableWindowStageHandle EmbeddableWindowStage_constructImpl() {
    return {};
}
void EmbeddableWindowStage_destructImpl(OH_OHOS_EmbeddableWindowStageHandle thiz) {
}
OH_Number EmbeddableWindowStage_onImpl(OH_NativePointer thisPtr, const OH_String* type, const OHOS_Callback_String_Void* callback_) {
    return {};
}
OH_Number EmbeddableWindowStage_offImpl(OH_NativePointer thisPtr, const OH_String* type, const OHOS_Callback_String_Void* callback_) {
    return {};
}
void EmbeddableWindowStage_loadContentImpl(OH_NativePointer thisPtr, const OH_String* url) {
}
OH_Number EmbeddableWindowStage_getMainWindowImpl(OH_NativePointer thisPtr, const OHOS_AsyncCallback_Void* asyncCallback) {
    return {};
}
OH_Number EmbeddableWindowStage_getMainWindowSyncImpl(OH_NativePointer thisPtr) {
    return {};
}
OH_Number EmbeddableWindowStage_createSubWindowImpl(OH_NativePointer thisPtr, const OH_String* windowName, const OHOS_AsyncCallback_Void* asyncCallback) {
    return {};
}
OH_Number EmbeddableWindowStage_getSubWindowImpl(OH_NativePointer thisPtr, const OHOS_AsyncCallback_Void* asyncCallback) {
    return {};
}