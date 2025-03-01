/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#include "ohos.h"

#define KOALA_INTEROP_MODULE OHOSNativeModule
#include "common-interop.h"
#include "callback-resource.h"
#include "SerializerBase.h"
#include "DeserializerBase.h"
#include <unordered_map>

#if KOALA_USE_PANDA_VM
KOALA_ETS_INTEROP_MODULE_CLASSPATH(KOALA_INTEROP_MODULE, KOALA_QUOTE(ETS_MODULE_CLASSPATH_PREFIX) KOALA_QUOTE(KOALA_INTEROP_MODULE));
#endif

CustomDeserializer * DeserializerBase::customDeserializers = nullptr;

typedef enum CallbackKind {
    Kind_AsyncCallback_Void = 1075219926,
    Kind_Callback_String_Void = 814634522,
    Kind_Callback_Void = -1867723152,
} CallbackKind;

OH_NativePointer getManagedCallbackCaller(CallbackKind kind);
OH_NativePointer getManagedCallbackCallerSync(CallbackKind kind);

struct Counter {
    int count;
    void* data;
};

static int bufferResourceId = 0;
static std::unordered_map<int, Counter> refCounterMap;

int allocate_buffer(int len, void** mem) {
    char* data = new char[len];
    (*mem) = data;
    int id = ++bufferResourceId;
    refCounterMap[id] = Counter { 1, (void*)data };
    return id;
}

void releaseBuffer(int resourceId) {
    if (refCounterMap.find(resourceId) != refCounterMap.end()) {
        Counter& record = refCounterMap[resourceId];
        --record.count;
        if (record.count <= 0) {
            delete[] (char*)record.data;
        }
    }
}

void holdBuffer(int resourceId) {
    if (refCounterMap.find(resourceId) != refCounterMap.end()) {
        Counter& record = refCounterMap[resourceId];
        ++record.count;
    }
}

void impl_AllocateNativeBuffer(KInt len, KByte* ret, KByte* init) {
    void* mem;
    int resourceId = allocate_buffer(len, &mem);
    memcpy((KByte*)mem, init, len);
    SerializerBase ser { ret, 40 }; // todo check
    ser.writeInt32(resourceId);
    ser.writePointer((void*)&holdBuffer);
    ser.writePointer((void*)&releaseBuffer);
    ser.writePointer(mem);
    ser.writeInt64(len);

}
KOALA_INTEROP_V3(AllocateNativeBuffer, KInt, KByte*, KByte*);
template <>
inline OH_OHOS_RuntimeType runtimeType(const OH_Int32& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const Opt_Int32* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_OHOS_RuntimeType runtimeType(const Opt_Int32& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_OHOS_RuntimeType runtimeType(const OHOS_AsyncCallback_Void& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const OHOS_AsyncCallback_Void* value) {
    result->append("{");
    result->append(".resource=");
    WriteToString(result, &value->resource);
    result->append(", .call=0");
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_OHOS_AsyncCallback_Void* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_OHOS_RuntimeType runtimeType(const Opt_OHOS_AsyncCallback_Void& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_OHOS_RuntimeType runtimeType(const OHOS_Callback_String_Void& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const OHOS_Callback_String_Void* value) {
    result->append("{");
    result->append(".resource=");
    WriteToString(result, &value->resource);
    result->append(", .call=0");
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_OHOS_Callback_String_Void* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_OHOS_RuntimeType runtimeType(const Opt_OHOS_Callback_String_Void& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_OHOS_RuntimeType runtimeType(const OH_String& value)
{
    return INTEROP_RUNTIME_STRING;
}
template <>
inline void WriteToString(std::string* result, const Opt_String* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_OHOS_RuntimeType runtimeType(const Opt_String& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_OHOS_RuntimeType runtimeType(const OH_Number& value)
{
    return INTEROP_RUNTIME_NUMBER;
}
template <>
inline void WriteToString(std::string* result, const Opt_Number* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_OHOS_RuntimeType runtimeType(const Opt_Number& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_OHOS_RuntimeType runtimeType(const OHOS_Callback_Void& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const OHOS_Callback_Void* value) {
    result->append("{");
    result->append(".resource=");
    WriteToString(result, &value->resource);
    result->append(", .call=0");
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_OHOS_Callback_Void* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_OHOS_RuntimeType runtimeType(const Opt_OHOS_Callback_Void& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_OHOS_RuntimeType runtimeType(const OH_OHOS_EmbeddableWindowStage& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const OH_OHOS_EmbeddableWindowStage value) {
    WriteToString(result, static_cast<InteropNativePointer>(value));
}
template <>
inline void WriteToString(std::string* result, const Opt_EmbeddableWindowStage* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_OHOS_RuntimeType runtimeType(const Opt_EmbeddableWindowStage& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_OHOS_RuntimeType runtimeType(const OH_OHOS_AsyncCallback& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const OH_OHOS_AsyncCallback* value) {
    result->append("{");
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_AsyncCallback* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_OHOS_RuntimeType runtimeType(const Opt_AsyncCallback& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_OHOS_RuntimeType runtimeType(const OH_OHOS_Callback& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const OH_OHOS_Callback* value) {
    result->append("{");
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_Callback* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_OHOS_RuntimeType runtimeType(const Opt_Callback& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
template <>
inline OH_OHOS_RuntimeType runtimeType(const OH_OHOS_BusinessError& value)
{
    return INTEROP_RUNTIME_OBJECT;
}
template <>
inline void WriteToString(std::string* result, const OH_OHOS_BusinessError* value) {
    result->append("{");
    // OH_Number code
    result->append(".code=");
    WriteToString(result, &value->code);
    // OH_String message
    result->append(", ");
    result->append(".message=");
    WriteToString(result, &value->message);
    result->append("}");
}
template <>
inline void WriteToString(std::string* result, const Opt_BusinessError* value) {
    result->append("{.tag=");
    result->append(tagNameExact((OH_Tag)(value->tag)));
    result->append(", .value=");
    if (value->tag != INTEROP_TAG_UNDEFINED) {
        WriteToString(result, &value->value);
    } else {
        OH_Undefined undefined = { 0 };
        WriteToString(result, undefined);
    }
    result->append("}");
}
template <>
inline OH_OHOS_RuntimeType runtimeType(const Opt_BusinessError& value)
{
    return (value.tag != INTEROP_TAG_UNDEFINED) ? (INTEROP_RUNTIME_OBJECT) : (INTEROP_RUNTIME_UNDEFINED);
}
class Serializer : public SerializerBase {
    public:
    Serializer(CallbackResourceHolder* resourceHolder = nullptr) : SerializerBase(resourceHolder) {
    }
    public:
    Serializer(uint8_t* data, OH_UInt32 dataLength = 0, CallbackResourceHolder* resourceHolder = nullptr) : SerializerBase(data, dataLength, resourceHolder) {
    }
    void writeEmbeddableWindowStage(OH_OHOS_EmbeddableWindowStage value)
    {
        Serializer& valueSerializer = *this;
        valueSerializer.writePointer(value);
    }
};

class Deserializer : public DeserializerBase {
    public:
    Deserializer(uint8_t* data, OH_Int32 length) : DeserializerBase(data, length) {
    }
    OH_OHOS_EmbeddableWindowStage readEmbeddableWindowStage()
    {
        Deserializer& valueDeserializer = *this;
        OH_NativePointer ptr = valueDeserializer.readPointer();
        return static_cast<OH_OHOS_EmbeddableWindowStage>(ptr);
    }
};
OH_OHOS_EmbeddableWindowStageHandle EmbeddableWindowStage_constructImpl();
void EmbeddableWindowStage_destructImpl(OH_OHOS_EmbeddableWindowStageHandle thiz);
OH_Number EmbeddableWindowStage_onImpl(OH_NativePointer thisPtr, const OH_String* type, const OHOS_Callback_String_Void* callback_);
OH_Number EmbeddableWindowStage_offImpl(OH_NativePointer thisPtr, const OH_String* type, const OHOS_Callback_String_Void* callback_);
void EmbeddableWindowStage_loadContentImpl(OH_NativePointer thisPtr, const OH_String* url);
OH_Number EmbeddableWindowStage_getMainWindowImpl(OH_NativePointer thisPtr, const OHOS_AsyncCallback_Void* asyncCallback);
OH_Number EmbeddableWindowStage_getMainWindowSyncImpl(OH_NativePointer thisPtr);
OH_Number EmbeddableWindowStage_createSubWindowImpl(OH_NativePointer thisPtr, const OH_String* windowName, const OHOS_AsyncCallback_Void* asyncCallback);
OH_Number EmbeddableWindowStage_getSubWindowImpl(OH_NativePointer thisPtr, const OHOS_AsyncCallback_Void* asyncCallback);
const OH_OHOS_EmbeddableWindowStageModifier* OH_OHOS_EmbeddableWindowStageModifierImpl() {
    const static OH_OHOS_EmbeddableWindowStageModifier instance = {
        &EmbeddableWindowStage_constructImpl,
        &EmbeddableWindowStage_destructImpl,
        &EmbeddableWindowStage_onImpl,
        &EmbeddableWindowStage_offImpl,
        &EmbeddableWindowStage_loadContentImpl,
        &EmbeddableWindowStage_getMainWindowImpl,
        &EmbeddableWindowStage_getMainWindowSyncImpl,
        &EmbeddableWindowStage_createSubWindowImpl,
        &EmbeddableWindowStage_getSubWindowImpl,
    };
    return &instance;
}
const OH_OHOS_API* GetOHOSAPIImpl(int version) {
    const static OH_OHOS_API api = {
        1, // version
        &OH_OHOS_EmbeddableWindowStageModifierImpl,
    };
    if (version != api.version) return nullptr;
    return &api;
}

// Accessors

OH_NativePointer impl_EmbeddableWindowStage_ctor() {
        return GetOHOSAPIImpl(OHOS_API_VERSION)->EmbeddableWindowStage()->construct();
}
KOALA_INTEROP_0(EmbeddableWindowStage_ctor, OH_NativePointer)
OH_NativePointer impl_EmbeddableWindowStage_getFinalizer() {
        return (OH_NativePointer) GetOHOSAPIImpl(OHOS_API_VERSION)->EmbeddableWindowStage()->destruct;
}
KOALA_INTEROP_0(EmbeddableWindowStage_getFinalizer, OH_NativePointer)
OH_Int32 impl_EmbeddableWindowStage_on(OH_NativePointer thisPtr, const KStringPtr& type, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        OHOS_Callback_String_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_String parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_String_Void)))), reinterpret_cast<void(*)(OH_OHOS_VMContext vmContext, const OH_Int32 resourceId, const OH_String parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_String_Void))))};;
        return GetOHOSAPIImpl(OHOS_API_VERSION)->EmbeddableWindowStage()->on(thisPtr, (const OH_String*) (&type), (const OHOS_Callback_String_Void*)&callback__value).i32;
}
KOALA_INTEROP_4(EmbeddableWindowStage_on, OH_Int32, OH_NativePointer, KStringPtr, uint8_t*, int32_t)
OH_Int32 impl_EmbeddableWindowStage_off(OH_NativePointer thisPtr, const KStringPtr& type, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        OHOS_Callback_String_Void callback__value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_String parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_Callback_String_Void)))), reinterpret_cast<void(*)(OH_OHOS_VMContext vmContext, const OH_Int32 resourceId, const OH_String parameter)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_Callback_String_Void))))};;
        return GetOHOSAPIImpl(OHOS_API_VERSION)->EmbeddableWindowStage()->off(thisPtr, (const OH_String*) (&type), (const OHOS_Callback_String_Void*)&callback__value).i32;
}
KOALA_INTEROP_4(EmbeddableWindowStage_off, OH_Int32, OH_NativePointer, KStringPtr, uint8_t*, int32_t)
void impl_EmbeddableWindowStage_loadContent(OH_NativePointer thisPtr, const KStringPtr& url) {
        GetOHOSAPIImpl(OHOS_API_VERSION)->EmbeddableWindowStage()->loadContent(thisPtr, (const OH_String*) (&url));
}
KOALA_INTEROP_V2(EmbeddableWindowStage_loadContent, OH_NativePointer, KStringPtr)
OH_Int32 impl_EmbeddableWindowStage_getMainWindow(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        OHOS_AsyncCallback_Void asyncCallback_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_OHOS_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        return GetOHOSAPIImpl(OHOS_API_VERSION)->EmbeddableWindowStage()->getMainWindow(thisPtr, (const OHOS_AsyncCallback_Void*)&asyncCallback_value).i32;
}
KOALA_INTEROP_3(EmbeddableWindowStage_getMainWindow, OH_Int32, OH_NativePointer, uint8_t*, int32_t)
OH_Int32 impl_EmbeddableWindowStage_getMainWindowSync(OH_NativePointer thisPtr) {
        return GetOHOSAPIImpl(OHOS_API_VERSION)->EmbeddableWindowStage()->getMainWindowSync(thisPtr).i32;
}
KOALA_INTEROP_1(EmbeddableWindowStage_getMainWindowSync, OH_Int32, OH_NativePointer)
OH_Int32 impl_EmbeddableWindowStage_createSubWindow(OH_NativePointer thisPtr, const KStringPtr& windowName, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        OHOS_AsyncCallback_Void asyncCallback_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_OHOS_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        return GetOHOSAPIImpl(OHOS_API_VERSION)->EmbeddableWindowStage()->createSubWindow(thisPtr, (const OH_String*) (&windowName), (const OHOS_AsyncCallback_Void*)&asyncCallback_value).i32;
}
KOALA_INTEROP_4(EmbeddableWindowStage_createSubWindow, OH_Int32, OH_NativePointer, KStringPtr, uint8_t*, int32_t)
OH_Int32 impl_EmbeddableWindowStage_getSubWindow(OH_NativePointer thisPtr, uint8_t* thisArray, int32_t thisLength) {
        Deserializer thisDeserializer(thisArray, thisLength);
        OHOS_AsyncCallback_Void asyncCallback_value = {thisDeserializer.readCallbackResource(), reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCaller(Kind_AsyncCallback_Void)))), reinterpret_cast<void(*)(OH_OHOS_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointerOrDefault(reinterpret_cast<OH_NativePointer>(getManagedCallbackCallerSync(Kind_AsyncCallback_Void))))};;
        return GetOHOSAPIImpl(OHOS_API_VERSION)->EmbeddableWindowStage()->getSubWindow(thisPtr, (const OHOS_AsyncCallback_Void*)&asyncCallback_value).i32;
}
KOALA_INTEROP_3(EmbeddableWindowStage_getSubWindow, OH_Int32, OH_NativePointer, uint8_t*, int32_t)
void deserializeAndCallAsyncCallback_Void(uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    const auto _call = reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointer());
    thisDeserializer.readPointer();
    _call(_resourceId);
}
void deserializeAndCallSyncAsyncCallback_Void(OH_OHOS_VMContext vmContext, uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    thisDeserializer.readPointer();
    const auto _callSync = reinterpret_cast<void(*)(OH_OHOS_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointer());
    _callSync(vmContext, _resourceId);
}
void deserializeAndCallCallback_String_Void(uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    const auto _call = reinterpret_cast<void(*)(const OH_Int32 resourceId, const OH_String parameter)>(thisDeserializer.readPointer());
    thisDeserializer.readPointer();
    OH_String parameter = static_cast<OH_String>(thisDeserializer.readString());
    _call(_resourceId, parameter);
}
void deserializeAndCallSyncCallback_String_Void(OH_OHOS_VMContext vmContext, uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    thisDeserializer.readPointer();
    const auto _callSync = reinterpret_cast<void(*)(OH_OHOS_VMContext vmContext, const OH_Int32 resourceId, const OH_String parameter)>(thisDeserializer.readPointer());
    OH_String parameter = static_cast<OH_String>(thisDeserializer.readString());
    _callSync(vmContext, _resourceId, parameter);
}
void deserializeAndCallCallback_Void(uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    const auto _call = reinterpret_cast<void(*)(const OH_Int32 resourceId)>(thisDeserializer.readPointer());
    thisDeserializer.readPointer();
    _call(_resourceId);
}
void deserializeAndCallSyncCallback_Void(OH_OHOS_VMContext vmContext, uint8_t* thisArray, OH_Int32 thisLength)
{
    Deserializer thisDeserializer = Deserializer(thisArray, thisLength);
    const OH_Int32 _resourceId = thisDeserializer.readInt32();
    thisDeserializer.readPointer();
    const auto _callSync = reinterpret_cast<void(*)(OH_OHOS_VMContext vmContext, const OH_Int32 resourceId)>(thisDeserializer.readPointer());
    _callSync(vmContext, _resourceId);
}
void deserializeAndCallCallback(OH_Int32 kind, uint8_t* thisArray, OH_Int32 thisLength)
{
    switch (kind) {
        case 1075219926/*Kind_AsyncCallback_Void*/: return deserializeAndCallAsyncCallback_Void(thisArray, thisLength);
        case 814634522/*Kind_Callback_String_Void*/: return deserializeAndCallCallback_String_Void(thisArray, thisLength);
        case -1867723152/*Kind_Callback_Void*/: return deserializeAndCallCallback_Void(thisArray, thisLength);
    }
    printf("Unknown callback kind\n");
}
void deserializeAndCallCallbackSync(OH_OHOS_VMContext vmContext, OH_Int32 kind, uint8_t* thisArray, OH_Int32 thisLength)
{
    switch (kind) {
        case 1075219926/*Kind_AsyncCallback_Void*/: return deserializeAndCallSyncAsyncCallback_Void(vmContext, thisArray, thisLength);
        case 814634522/*Kind_Callback_String_Void*/: return deserializeAndCallSyncCallback_String_Void(vmContext, thisArray, thisLength);
        case -1867723152/*Kind_Callback_Void*/: return deserializeAndCallSyncCallback_Void(vmContext, thisArray, thisLength);
    }
    printf("Unknown callback kind\n");
}
void callManagedAsyncCallback_Void(OH_Int32 resourceId)
{
    CallbackBuffer _buffer = {{}, {}};
    const OH_OHOS_CallbackResource _callbackResource = {resourceId, holdManagedCallbackResource, releaseManagedCallbackResource};
    _buffer.resourceHolder.holdCallbackResource(&_callbackResource);
    Serializer argsSerializer = Serializer(_buffer.buffer, sizeof(_buffer.buffer), &(_buffer.resourceHolder));
    argsSerializer.writeInt32(Kind_AsyncCallback_Void);
    argsSerializer.writeInt32(resourceId);
    enqueueCallback(&_buffer);
}
void callManagedAsyncCallback_VoidSync(OH_OHOS_VMContext vmContext, OH_Int32 resourceId)
{
    uint8_t _buffer[60 * 4];
    Serializer argsSerializer = Serializer(_buffer, sizeof(_buffer), nullptr);
    argsSerializer.writeInt32(Kind_AsyncCallback_Void);
    argsSerializer.writeInt32(resourceId);
    KOALA_INTEROP_CALL_VOID(vmContext, 1, sizeof(_buffer), _buffer);
}
void callManagedCallback_String_Void(OH_Int32 resourceId, OH_String parameter)
{
    CallbackBuffer _buffer = {{}, {}};
    const OH_OHOS_CallbackResource _callbackResource = {resourceId, holdManagedCallbackResource, releaseManagedCallbackResource};
    _buffer.resourceHolder.holdCallbackResource(&_callbackResource);
    Serializer argsSerializer = Serializer(_buffer.buffer, sizeof(_buffer.buffer), &(_buffer.resourceHolder));
    argsSerializer.writeInt32(Kind_Callback_String_Void);
    argsSerializer.writeInt32(resourceId);
    argsSerializer.writeString(parameter);
    enqueueCallback(&_buffer);
}
void callManagedCallback_String_VoidSync(OH_OHOS_VMContext vmContext, OH_Int32 resourceId, OH_String parameter)
{
    uint8_t _buffer[60 * 4];
    Serializer argsSerializer = Serializer(_buffer, sizeof(_buffer), nullptr);
    argsSerializer.writeInt32(Kind_Callback_String_Void);
    argsSerializer.writeInt32(resourceId);
    argsSerializer.writeString(parameter);
    KOALA_INTEROP_CALL_VOID(vmContext, 1, sizeof(_buffer), _buffer);
}
void callManagedCallback_Void(OH_Int32 resourceId)
{
    CallbackBuffer _buffer = {{}, {}};
    const OH_OHOS_CallbackResource _callbackResource = {resourceId, holdManagedCallbackResource, releaseManagedCallbackResource};
    _buffer.resourceHolder.holdCallbackResource(&_callbackResource);
    Serializer argsSerializer = Serializer(_buffer.buffer, sizeof(_buffer.buffer), &(_buffer.resourceHolder));
    argsSerializer.writeInt32(Kind_Callback_Void);
    argsSerializer.writeInt32(resourceId);
    enqueueCallback(&_buffer);
}
void callManagedCallback_VoidSync(OH_OHOS_VMContext vmContext, OH_Int32 resourceId)
{
    uint8_t _buffer[60 * 4];
    Serializer argsSerializer = Serializer(_buffer, sizeof(_buffer), nullptr);
    argsSerializer.writeInt32(Kind_Callback_Void);
    argsSerializer.writeInt32(resourceId);
    KOALA_INTEROP_CALL_VOID(vmContext, 1, sizeof(_buffer), _buffer);
}
OH_NativePointer getManagedCallbackCaller(CallbackKind kind)
{
    switch (kind) {
        case Kind_AsyncCallback_Void: return reinterpret_cast<OH_NativePointer>(callManagedAsyncCallback_Void);
        case Kind_Callback_String_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_String_Void);
        case Kind_Callback_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_Void);
    }
    return nullptr;
}
OH_NativePointer getManagedCallbackCallerSync(CallbackKind kind)
{
    switch (kind) {
        case Kind_AsyncCallback_Void: return reinterpret_cast<OH_NativePointer>(callManagedAsyncCallback_VoidSync);
        case Kind_Callback_String_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_String_VoidSync);
        case Kind_Callback_Void: return reinterpret_cast<OH_NativePointer>(callManagedCallback_VoidSync);
    }
    return nullptr;
}
const OH_AnyAPI* impls[16] = { 0 };


const OH_AnyAPI* GetAnyAPIImpl(int kind, int version) {
    switch (kind) {
        case OH_OHOS_API_KIND:
            return reinterpret_cast<const OH_AnyAPI*>(GetOHOSAPIImpl(version));
        default:
            return nullptr;
    }
}

extern "C" const OH_AnyAPI* GetAnyAPI(int kind, int version) {
    if (kind < 0 || kind > 15) return nullptr;
    if (!impls[kind]) {
        impls[kind] = GetAnyAPIImpl(kind, version);
    }
    return impls[kind];
}
