/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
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

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "picture_in_picture_option_ani.h"
#include "window_manager_hilog.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {

class MockAniEnv {
public:
    MockAniEnv() {}
    ~MockAniEnv() {}
    MOCK_METHOD1(GlobalReference_Delete, void(ani_ref ref));
};

class PictureInPictureOptionAniTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
private:
    sptr<PipOptionAni> pipOption_ {nullptr};
    std::shared_ptr<MockAniEnv> mockEnv_ {nullptr};
};

void PictureInPictureOptionAniTest::SetUpTestCase()
{
}

void PictureInPictureOptionAniTest::TearDownTestCase()
{
}

void PictureInPictureOptionAniTest::SetUp()
{
    pipOption_ = sptr<PipOptionAni>::MakeSptr();
    ASSERT_NE(nullptr, pipOption_);
    mockEnv_ = std::make_shared<MockAniEnv>();
    ASSERT_NE(nullptr, mockEnv_);
}

void PictureInPictureOptionAniTest::TearDown()
{
    pipOption_ = nullptr;
    mockEnv_ = nullptr;
}

namespace {

HWTEST_F(PictureInPictureOptionAniTest, Constructor_CreatesInstance, TestSize.Level1)
{
    ASSERT_NE(nullptr, pipOption_);
}

HWTEST_F(PictureInPictureOptionAniTest, ClearAniRefs_NoRefs_DoesNothing, TestSize.Level1)
{
    pipOption_->ClearAniRefs(reinterpret_cast<ani_env*>(mockEnv_.get()));
}

HWTEST_F(PictureInPictureOptionAniTest, ClearAniRefs_WithNodeControllerRef_ClearsRef, TestSize.Level1)
{
    ani_ref nodeControllerRef = reinterpret_cast<ani_ref>(1);
    pipOption_->SetNodeControllerRef(nodeControllerRef);
    EXPECT_CALL(*mockEnv_, GlobalReference_Delete(nodeControllerRef)).Times(1);
    pipOption_->ClearAniRefs(reinterpret_cast<ani_env*>(mockEnv_.get()));
    EXPECT_EQ(nullptr, pipOption_->GetNodeControllerRef());
}

HWTEST_F(PictureInPictureOptionAniTest, ClearAniRefs_WithTypeNodeRef_ClearsRef, TestSize.Level1)
{
    ani_ref typeNodeRef = reinterpret_cast<ani_ref>(2);
    pipOption_->SetTypeNodeRef(typeNodeRef);
    EXPECT_CALL(*mockEnv_, GlobalReference_Delete(typeNodeRef)).Times(1);
    pipOption_->ClearAniRefs(reinterpret_cast<ani_env*>(mockEnv_.get()));
    EXPECT_EQ(nullptr, pipOption_->GetTypeNodeRef());
}

HWTEST_F(PictureInPictureOptionAniTest, ClearAniRefs_WithStorageRef_ClearsRef, TestSize.Level1)
{
    ani_ref storageRef = reinterpret_cast<ani_ref>(3);
    pipOption_->SetStorageRef(storageRef);
    EXPECT_CALL(*mockEnv_, GlobalReference_Delete(storageRef)).Times(1);
    pipOption_->ClearAniRefs(reinterpret_cast<ani_env*>(mockEnv_.get()));
    EXPECT_EQ(nullptr, pipOption_->GetStorageRef());
}

HWTEST_F(PictureInPictureOptionAniTest, ClearAniRefs_WithAllRefs_ClearsAll, TestSize.Level1)
{
    ani_ref nodeControllerRef = reinterpret_cast<ani_ref>(1);
    ani_ref typeNodeRef = reinterpret_cast<ani_ref>(2);
    ani_ref storageRef = reinterpret_cast<ani_ref>(3);
    
    pipOption_->SetNodeControllerRef(nodeControllerRef);
    pipOption_->SetTypeNodeRef(typeNodeRef);
    pipOption_->SetStorageRef(storageRef);
    
    EXPECT_CALL(*mockEnv_, GlobalReference_Delete(nodeControllerRef)).Times(1);
    EXPECT_CALL(*mockEnv_, GlobalReference_Delete(typeNodeRef)).Times(1);
    EXPECT_CALL(*mockEnv_, GlobalReference_Delete(storageRef)).Times(1);
    
    pipOption_->ClearAniRefs(reinterpret_cast<ani_env*>(mockEnv_.get()));
    
    EXPECT_EQ(nullptr, pipOption_->GetNodeControllerRef());
    EXPECT_EQ(nullptr, pipOption_->GetTypeNodeRef());
    EXPECT_EQ(nullptr, pipOption_->GetStorageRef());
}

HWTEST_F(PictureInPictureOptionAniTest, SetNodeControllerRef_ValidRef_SetsRef, TestSize.Level1)
{
    ani_ref nodeControllerRef = reinterpret_cast<ani_ref>(1);
    pipOption_->SetNodeControllerRef(nodeControllerRef);
    EXPECT_EQ(nodeControllerRef, pipOption_->GetNodeControllerRef());
}

HWTEST_F(PictureInPictureOptionAniTest, SetNodeControllerRef_NullRef_SetsNull, TestSize.Level1)
{
    pipOption_->SetNodeControllerRef(nullptr);
    EXPECT_EQ(nullptr, pipOption_->GetNodeControllerRef());
}

HWTEST_F(PictureInPictureOptionAniTest, GetNodeControllerRef_Default_ReturnsNull, TestSize.Level1)
{
    EXPECT_EQ(nullptr, pipOption_->GetNodeControllerRef());
}

HWTEST_F(PictureInPictureOptionAniTest, SetTypeNodeRef_ValidRef_SetsRef, TestSize.Level1)
{
    ani_ref typeNodeRef = reinterpret_cast<ani_ref>(2);
    pipOption_->SetTypeNodeRef(typeNodeRef);
    EXPECT_EQ(typeNodeRef, pipOption_->GetTypeNodeRef());
}

HWTEST_F(PictureInPictureOptionAniTest, SetTypeNodeRef_NullRef_SetsNull, TestSize.Level1)
{
    pipOption_->SetTypeNodeRef(nullptr);
    EXPECT_EQ(nullptr, pipOption_->GetTypeNodeRef());
}

HWTEST_F(PictureInPictureOptionAniTest, GetTypeNodeRef_Default_ReturnsNull, TestSize.Level1)
{
    EXPECT_EQ(nullptr, pipOption_->GetTypeNodeRef());
}

HWTEST_F(PictureInPictureOptionAniTest, SetStorageRef_ValidRef_SetsRef, TestSize.Level1)
{
    ani_ref storageRef = reinterpret_cast<ani_ref>(3);
    pipOption_->SetStorageRef(storageRef);
    EXPECT_EQ(storageRef, pipOption_->GetStorageRef());
}

HWTEST_F(PictureInPictureOptionAniTest, SetStorageRef_NullRef_SetsNull, TestSize.Level1)
{
    pipOption_->SetStorageRef(nullptr);
    EXPECT_EQ(nullptr, pipOption_->GetStorageRef());
}

HWTEST_F(PictureInPictureOptionAniTest, GetStorageRef_Default_ReturnsNull, TestSize.Level1)
{
    EXPECT_EQ(nullptr, pipOption_->GetStorageRef());
}

HWTEST_F(PictureInPictureOptionAniTest, RegisterPipContentListenerWithType_ValidType_RegistersListener, TestSize.Level1)
{
    std::string type = "nodeUpdate";
    ani_ref callbackRef = reinterpret_cast<ani_ref>(4);
    pipOption_->RegisterPipContentListenerWithType(type, callbackRef);
    EXPECT_EQ(callbackRef, pipOption_->GetANIPipContentCallbackRef(type));
}

HWTEST_F(PictureInPictureOptionAniTest, RegisterPipContentListenerWithType_NullCallback_RegistersNull, TestSize.Level1)
{
    std::string type = "nodeUpdate";
    pipOption_->RegisterPipContentListenerWithType(type, nullptr);
    EXPECT_EQ(nullptr, pipOption_->GetANIPipContentCallbackRef(type));
}

HWTEST_F(PictureInPictureOptionAniTest, RegisterPipContentListenerWithType_OverwritesExisting_RegistersNew, TestSize.Level1)
{
    std::string type = "nodeUpdate";
    ani_ref callbackRef1 = reinterpret_cast<ani_ref>(4);
    ani_ref callbackRef2 = reinterpret_cast<ani_ref>(5);
    
    pipOption_->RegisterPipContentListenerWithType(type, callbackRef1);
    EXPECT_EQ(callbackRef1, pipOption_->GetANIPipContentCallbackRef(type));
    
    pipOption_->RegisterPipContentListenerWithType(type, callbackRef2);
    EXPECT_EQ(callbackRef2, pipOption_->GetANIPipContentCallbackRef(type));
}

HWTEST_F(PictureInPictureOptionAniTest, UnRegisterPipContentListenerWithType_ValidType_RemovesListener, TestSize.Level1)
{
    std::string type = "nodeUpdate";
    ani_ref callbackRef = reinterpret_cast<ani_ref>(4);
    
    pipOption_->RegisterPipContentListenerWithType(type, callbackRef);
    EXPECT_EQ(callbackRef, pipOption_->GetANIPipContentCallbackRef(type));
    
    pipOption_->UnRegisterPipContentListenerWithType(type);
    EXPECT_EQ(nullptr, pipOption_->GetANIPipContentCallbackRef(type));
}

HWTEST_F(PictureInPictureOptionAniTest, UnRegisterPipContentListenerWithType_NonExistentType_DoesNothing, TestSize.Level1)
{
    std::string type = "nonExistent";
    pipOption_->UnRegisterPipContentListenerWithType(type);
}

HWTEST_F(PictureInPictureOptionAniTest, GetANIPipContentCallbackRef_NonExistentType_ReturnsNull, TestSize.Level1)
{
    std::string type = "nonExistent";
    EXPECT_EQ(nullptr, pipOption_->GetANIPipContentCallbackRef(type));
}

HWTEST_F(PictureInPictureOptionAniTest, GetANIPipContentCallbackRef_ExistingType_ReturnsCallback, TestSize.Level1)
{
    std::string type = "nodeUpdate";
    ani_ref callbackRef = reinterpret_cast<ani_ref>(4);
    
    pipOption_->RegisterPipContentListenerWithType(type, callbackRef);
    EXPECT_EQ(callbackRef, pipOption_->GetANIPipContentCallbackRef(type));
}

HWTEST_F(PictureInPictureOptionAniTest, MultipleListeners_RegisterAndUnregister_WorksCorrectly, TestSize.Level1)
{
    std::string type1 = "nodeUpdate";
    std::string type2 = "stateChange";
    ani_ref callbackRef1 = reinterpret_cast<ani_ref>(4);
    ani_ref callbackRef2 = reinterpret_cast<ani_ref>(5);
    
    pipOption_->RegisterPipContentListenerWithType(type1, callbackRef1);
    pipOption_->RegisterPipContentListenerWithType(type2, callbackRef2);
    
    EXPECT_EQ(callbackRef1, pipOption_->GetANIPipContentCallbackRef(type1));
    EXPECT_EQ(callbackRef2, pipOption_->GetANIPipContentCallbackRef(type2));
    
    pipOption_->UnRegisterPipContentListenerWithType(type1);
    EXPECT_EQ(nullptr, pipOption_->GetANIPipContentCallbackRef(type1));
    EXPECT_EQ(callbackRef2, pipOption_->GetANIPipContentCallbackRef(type2));
    
    pipOption_->UnRegisterPipContentListenerWithType(type2);
    EXPECT_EQ(nullptr, pipOption_->GetANIPipContentCallbackRef(type2));
}

}
}
}
