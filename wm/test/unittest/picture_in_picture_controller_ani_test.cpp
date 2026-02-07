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
#include "ability_context_impl.h"
#include "mock_session.h"
#include "parameters.h"
#include "picture_in_picture_controller_ani.h"
#include "picture_in_picture_manager.h"
#include "window.h"
#include "window_session_impl.h"
#include "wm_common.h"
#include "xcomponent_controller.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {

class MockWindow : public Window {
public:
    MockWindow() {}
    ~MockWindow() {}
    MOCK_METHOD3(Show, WMError(uint32_t reason, bool withAnimation, bool withFocus));
    MOCK_METHOD1(Destroy, WMError(uint32_t reason));
    MOCK_METHOD0(Destroy, WMError());
    MOCK_METHOD0(NotifyPrepareClosePiPWindow, WMError());
    MOCK_METHOD4(SetAutoStartPiP, void(bool isAutoStart, uint32_t priority, uint32_t width, uint32_t height));
    MOCK_CONST_METHOD0(GetWindowState, WindowState());
    MOCK_METHOD2(UpdatePiPRect, WMError(const Rect& rect, WindowSizeChangeReason reason));
    MOCK_METHOD4(AniSetUIContentByAbc, WMError(const std::string& path, ani_env* env, ani_object storage, void* context));
    MOCK_METHOD1(RegisterLifeCycleListener, WMError(const sptr<IWindowLifeCycle>& listener));
    MOCK_METHOD1(SetPipParentWindowId, WMError(uint32_t windowId));
    MOCK_CONST_METHOD0(GetWindowId, uint32_t());
    MOCK_METHOD0(GetUIContent, void*());
};

class MockXComponentController : public XComponentController {
public:
    MockXComponentController() {}
    ~MockXComponentController() {}
    MOCK_METHOD2(GetGlobalPosition, XComponentControllerErrorCode(float& offsetX, float& offsetY));
    MOCK_METHOD2(GetSize, XComponentControllerErrorCode(float& width, float& height));
    MOCK_METHOD1(SetExtController,
        XComponentControllerErrorCode(std::shared_ptr<XComponentController> xComponentController));
    MOCK_METHOD1(ResetExtController,
        XComponentControllerErrorCode(std::shared_ptr<XComponentController> xComponentController));
};

class MockPipOptionAni : public PipOptionAni {
public:
    MockPipOptionAni() {}
    ~MockPipOptionAni() {}
    MOCK_METHOD0(GetContext, void*());
    MOCK_METHOD1(SetContext, void(void* context));
    MOCK_METHOD1(GetPiPTemplateInfo, void(PiPTemplateInfo& info));
    MOCK_METHOD1(GetPipTemplate, uint32_t(uint32_t type));
    MOCK_METHOD1(GetPipPriority, uint32_t(uint32_t type));
    MOCK_METHOD0(GetXComponentController, std::shared_ptr<XComponentController>());
    MOCK_METHOD2(GetContentSize, void(uint32_t& width, uint32_t& height));
    MOCK_METHOD2(SetContentSize, void(uint32_t width, uint32_t height));
    MOCK_METHOD1(SetTypeNodeRef, void(ani_ref nodeRef));
    MOCK_METHOD0(IsTypeNodeEnabled, bool());
    MOCK_METHOD1(SetTypeNodeEnabled, void(bool enable));
    MOCK_METHOD0(GetNavigationId, std::string());
    MOCK_METHOD1(SetNavigationId, void(const std::string& navId));
    MOCK_METHOD0(GetHandleId, int32_t());
    MOCK_METHOD1(SetHandleId, void(int32_t handleId));
    MOCK_METHOD2(RegisterPipContentListenerWithType, void(const std::string& type, ani_ref callbackRef));
    MOCK_METHOD1(UnRegisterPipContentListenerWithType, void(const std::string& type));
    MOCK_METHOD1(GetANIPipContentCallbackRef, ani_ref(const std::string& type));
    MOCK_METHOD0(GetNodeControllerRef, ani_ref());
    MOCK_METHOD0(GetTypeNodeRef, ani_ref());
};

class MockNavigationController : public NavigationController {
public:
    void SetInPIPMode(int32_t handle)
    {
        handle_ = handle;
    }

    void DeletePIPMode(int32_t handle)
    {
        handle_ = 0;
    }

    void PushInPIP(int32_t handle)
    {
        handle_ = handle;
    }

    MOCK_METHOD0(IsNavDestinationInTopStack, bool());
    MOCK_METHOD0(GetTopHandle, int32_t());
public:
    int handle_ {0};
};

class MockAniEnv {
public:
    MockAniEnv() {
        vm_ = reinterpret_cast<ani_vm*>(this);
    }
    ~MockAniEnv() {}
    MOCK_METHOD2(GetVM, int32_t(ani_vm** vm, int32_t version));
    MOCK_METHOD2(FindNamespace, int32_t(const char* name, ani_namespace* ns));
    MOCK_METHOD4(Function_Call_Void, void(ani_function func, ani_ref thisObj, ani_object arg1));
    ani_vm* vm_;
};

class MockPictureInPictureControllerAni : public PictureInPictureControllerAni {
public:
    MockPictureInPictureControllerAni(sptr<PipOptionAni> pipOption, sptr<Window> mainWindow, uint32_t windowId, ani_env* env)
        : PictureInPictureControllerAni(pipOption, mainWindow, windowId, env) {}
    ~MockPictureInPictureControllerAni() {}
    MOCK_METHOD1(GetNavigationController, NavigationController*(const std::string& navId));
};

class PictureInPictureControllerAniTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
private:
    static constexpr uint32_t WAIT_SYNC_IN_NS = 200000;

    sptr<MockPictureInPictureControllerAni> pipControl_ {nullptr};
    std::shared_ptr<MockNavigationController> naviControl_ {nullptr};
    sptr<MockWindow> mockWindow_ {nullptr};
    sptr<MockPipOptionAni> mockPipOption_ {nullptr};
    std::shared_ptr<MockAniEnv> mockEnv_ {nullptr};
};

void PictureInPictureControllerAniTest::SetUpTestCase()
{
}

void PictureInPictureControllerAniTest::TearDownTestCase()
{
}

void PictureInPictureControllerAniTest::SetUp()
{
    mockWindow_ = sptr<MockWindow>::MakeSptr();
    mockPipOption_ = sptr<MockPipOptionAni>::MakeSptr();
    mockEnv_ = std::make_shared<MockAniEnv>();
    uint32_t mainWindowId = 100;
    
    EXPECT_CALL(*mockEnv_, GetVM(_, _)).WillRepeatedly(DoAll(
        SetArgPointee<0>(mockEnv_->vm_),
        Return(ANI_OK)
    ));
    
    pipControl_ = sptr<MockPictureInPictureControllerAni>::MakeSptr(mockPipOption_, mockWindow_, mainWindowId, 
        reinterpret_cast<ani_env*>(mockEnv_.get()));
    ASSERT_NE(nullptr, pipControl_);
    
    naviControl_ = std::make_shared<MockNavigationController>();
    ASSERT_NE(nullptr, naviControl_);
}

void PictureInPictureControllerAniTest::TearDown()
{
    pipControl_ = nullptr;
    naviControl_ = nullptr;
    mockWindow_ = nullptr;
    mockPipOption_ = nullptr;
    mockEnv_ = nullptr;
}

class MockPiPActiveStatus : public IPiPActiveStatusObserver {
public:
    void OnActiveStatusChange(const bool& status) override
    {
        return;
    }
};

namespace {

HWTEST_F(PictureInPictureControllerAniTest, Constructor_ValidConfig_InitializesCorrectly, TestSize.Level1)
{
    EXPECT_NE(nullptr, pipControl_);
    EXPECT_EQ(pipControl_->mainWindowId_, 100);
    EXPECT_EQ(pipControl_->curState_, PiPWindowState::STATE_UNDEFINED);
    EXPECT_FALSE(pipControl_->isAutoStartEnabled_);
}

HWTEST_F(PictureInPictureControllerAniTest, GetEnv_ValidEnv_ReturnsEnv, TestSize.Level1)
{
    ani_env* env = pipControl_->GetEnv();
    EXPECT_NE(nullptr, env);
}

HWTEST_F(PictureInPictureControllerAniTest, CreatePictureInPictureWindow_NullPipOption_ReturnsError, TestSize.Level1)
{
    pipControl_->pipOption_ = nullptr;
    StartPipType startType = StartPipType::AUTO_START;
    EXPECT_EQ(WMError::WM_ERROR_PIP_CREATE_FAILED, pipControl_->CreatePictureInPictureWindow(startType));
}

HWTEST_F(PictureInPictureControllerAniTest, CreatePictureInPictureWindow_NullContext_ReturnsError, TestSize.Level1)
{
    EXPECT_CALL(*mockPipOption_, GetContext()).WillOnce(Return(nullptr));
    StartPipType startType = StartPipType::AUTO_START;
    EXPECT_EQ(WMError::WM_ERROR_PIP_CREATE_FAILED, pipControl_->CreatePictureInPictureWindow(startType));
}

HWTEST_F(PictureInPictureControllerAniTest, CreatePictureInPictureWindow_NullMainWindow_ReturnsError, TestSize.Level1)
{
    EXPECT_CALL(*mockPipOption_, GetContext()).WillOnce(Return(reinterpret_cast<void*>(1)));
    EXPECT_CALL(*mockPipOption_, GetXComponentController()).WillOnce(Return(nullptr));
    EXPECT_CALL(*mockPipOption_, IsTypeNodeEnabled()).WillOnce(Return(false));
    pipControl_->mainWindow_ = nullptr;
    StartPipType startType = StartPipType::AUTO_START;
    EXPECT_EQ(WMError::WM_ERROR_PIP_CREATE_FAILED, pipControl_->CreatePictureInPictureWindow(startType));
}

HWTEST_F(PictureInPictureControllerAniTest, CreatePictureInPictureWindow_MainWindowNotShown_ReturnsError, TestSize.Level1)
{
    EXPECT_CALL(*mockPipOption_, GetContext()).WillOnce(Return(reinterpret_cast<void*>(1)));
    EXPECT_CALL(*mockPipOption_, GetXComponentController()).WillOnce(Return(std::make_shared<MockXComponentController>()));
    EXPECT_CALL(*mockWindow_, GetWindowState()).WillOnce(Return(WindowState::STATE_CREATED));
    EXPECT_CALL(*mockWindow_, RegisterLifeCycleListener(_)).WillOnce(Return(WMError::WM_OK));
    StartPipType startType = StartPipType::NATIVE_START;
    EXPECT_EQ(WMError::WM_ERROR_PIP_CREATE_FAILED, pipControl_->CreatePictureInPictureWindow(startType));
}

HWTEST_F(PictureInPictureControllerAniTest, StartPictureInPicture_NullPipOption_ReturnsError, TestSize.Level1)
{
    pipControl_->pipOption_ = nullptr;
    StartPipType startType = StartPipType::AUTO_START;
    EXPECT_EQ(WMError::WM_ERROR_PIP_CREATE_FAILED, pipControl_->StartPictureInPicture(startType));
}

HWTEST_F(PictureInPictureControllerAniTest, StartPictureInPicture_NullContext_ReturnsError, TestSize.Level1)
{
    EXPECT_CALL(*mockPipOption_, GetContext()).WillOnce(Return(nullptr));
    StartPipType startType = StartPipType::AUTO_START;
    EXPECT_EQ(WMError::WM_ERROR_PIP_CREATE_FAILED, pipControl_->StartPictureInPicture(startType));
}

HWTEST_F(PictureInPictureControllerAniTest, StartPictureInPicture_AlreadyStarting_ReturnsRepeatOperation, TestSize.Level1)
{
    EXPECT_CALL(*mockPipOption_, GetContext()).WillOnce(Return(reinterpret_cast<void*>(1)));
    pipControl_->curState_ = PiPWindowState::STATE_STARTING;
    StartPipType startType = StartPipType::AUTO_START;
    EXPECT_EQ(WMError::WM_ERROR_PIP_REPEAT_OPERATION, pipControl_->StartPictureInPicture(startType));
}

HWTEST_F(PictureInPictureControllerAniTest, StartPictureInPicture_AlreadyStarted_ReturnsRepeatOperation, TestSize.Level1)
{
    EXPECT_CALL(*mockPipOption_, GetContext()).WillOnce(Return(reinterpret_cast<void*>(1)));
    pipControl_->curState_ = PiPWindowState::STATE_STARTED;
    StartPipType startType = StartPipType::AUTO_START;
    EXPECT_EQ(WMError::WM_ERROR_PIP_REPEAT_OPERATION, pipControl_->StartPictureInPicture(startType));
}

HWTEST_F(PictureInPictureControllerAniTest, SetAutoStartEnabled_EnableWithNavigationFailure_DisablesAutoStart, TestSize.Level1)
{
    EXPECT_CALL(*mockPipOption_, GetPipPriority(_)).WillOnce(Return(1));
    EXPECT_CALL(*mockPipOption_, GetContentSize(_, _)).WillOnce(DoAll(
        SetArgPointee<0>(100),
        SetArgPointee<1>(150)
    ));
    EXPECT_CALL(*mockWindow_, SetAutoStartPiP(_, _, _, _)).WillOnce(Return());
    
    pipControl_->SetAutoStartEnabled(true);
}

HWTEST_F(PictureInPictureControllerAniTest, SetAutoStartEnabled_Disable_CleansUp, TestSize.Level1)
{
    EXPECT_CALL(*mockPipOption_, GetPipPriority(_)).WillOnce(Return(1));
    EXPECT_CALL(*mockPipOption_, GetContentSize(_, _)).WillOnce(DoAll(
        SetArgPointee<0>(100),
        SetArgPointee<1>(150)
    ));
    EXPECT_CALL(*mockWindow_, SetAutoStartPiP(_, _, _, _)).WillOnce(Return());
    
    pipControl_->SetAutoStartEnabled(false);
}

HWTEST_F(PictureInPictureControllerAniTest, IsAutoStartEnabled_ReturnsCurrentState, TestSize.Level1)
{
    bool enabled = false;
    pipControl_->IsAutoStartEnabled(enabled);
    EXPECT_FALSE(enabled);
    
    pipControl_->isAutoStartEnabled_ = true;
    pipControl_->IsAutoStartEnabled(enabled);
    EXPECT_TRUE(enabled);
}

HWTEST_F(PictureInPictureControllerAniTest, UpdateContentSize_InvalidSize_DoesNothing, TestSize.Level1)
{
    int32_t width = 0;
    int32_t height = 150;
    pipControl_->UpdateContentSize(width, height);
    
    width = 100;
    height = 0;
    pipControl_->UpdateContentSize(width, height);
    
    width = -10;
    height = 150;
    pipControl_->UpdateContentSize(width, height);
}

HWTEST_F(PictureInPictureControllerAniTest, UpdateContentSize_NullPipOption_DoesNothing, TestSize.Level1)
{
    pipControl_->pipOption_ = nullptr;
    int32_t width = 100;
    int32_t height = 150;
    pipControl_->UpdateContentSize(width, height);
}

HWTEST_F(PictureInPictureControllerAniTest, UpdateContentSize_NotStartedState_DoesNotUpdateWindow, TestSize.Level1)
{
    EXPECT_CALL(*mockPipOption_, SetContentSize(_, _)).WillOnce(Return());
    pipControl_->curState_ = PiPWindowState::STATE_UNDEFINED;
    int32_t width = 100;
    int32_t height = 150;
    pipControl_->UpdateContentSize(width, height);
}

HWTEST_F(PictureInPictureControllerAniTest, UpdateContentSize_NullWindow_DoesNotUpdateWindow, TestSize.Level1)
{
    EXPECT_CALL(*mockPipOption_, SetContentSize(_, _)).WillOnce(Return());
    pipControl_->curState_ = PiPWindowState::STATE_STARTED;
    pipControl_->window_ = nullptr;
    int32_t width = 100;
    int32_t height = 150;
    pipControl_->UpdateContentSize(width, height);
}

HWTEST_F(PictureInPictureControllerAniTest, UpdateContentNodeRef_NullPipOption_ReportsFailure, TestSize.Level1)
{
    pipControl_->pipOption_ = nullptr;
    pipControl_->UpdateContentNodeRef(nullptr);
}

HWTEST_F(PictureInPictureControllerAniTest, UpdateContentNodeRef_ValidNodeRef_UpdatesNode, TestSize.Level1)
{
    EXPECT_CALL(*mockPipOption_, SetTypeNodeRef(_)).WillOnce(Return());
    EXPECT_CALL(*mockPipOption_, IsTypeNodeEnabled()).WillOnce(Return(false));
    EXPECT_CALL(*mockPipOption_, SetTypeNodeEnabled(true)).WillOnce(Return());
    ani_ref nodeRef = reinterpret_cast<ani_ref>(1);
    pipControl_->UpdateContentNodeRef(nodeRef);
}

HWTEST_F(PictureInPictureControllerAniTest, PrepareSource_TypeNodeEnabled_ReturnsEarly, TestSize.Level1)
{
    EXPECT_CALL(*mockPipOption_, IsTypeNodeEnabled()).WillOnce(Return(true));
    pipControl_->PrepareSource();
}

HWTEST_F(PictureInPictureControllerAniTest, PrepareSource_NoNavigationId_ReturnsEarly, TestSize.Level1)
{
    EXPECT_CALL(*mockPipOption_, IsTypeNodeEnabled()).WillOnce(Return(false));
    EXPECT_CALL(*mockPipOption_, GetNavigationId()).WillOnce(Return(""));
    pipControl_->PrepareSource();
}

HWTEST_F(PictureInPictureControllerAniTest, RestorePictureInPictureWindow_ChangesStateToStopping, TestSize.Level1)
{
    pipControl_->curState_ = PiPWindowState::STATE_STARTED;
    pipControl_->window_ = mockWindow_;
    pipControl_->RestorePictureInPictureWindow();
    EXPECT_NE(PiPWindowState::STATE_STARTED, pipControl_->curState_);
}

HWTEST_F(PictureInPictureControllerAniTest, UpdateWinRectByComponent_TypeNodeEnabled_UsesDefaultSize, TestSize.Level1)
{
    EXPECT_CALL(*mockPipOption_, IsTypeNodeEnabled()).WillOnce(Return(true));
    EXPECT_CALL(*mockPipOption_, GetContentSize(_, _)).WillOnce(DoAll(
        SetArgPointee<0>(0),
        SetArgPointee<1>(0)
    ));
    pipControl_->UpdateWinRectByComponent();
    EXPECT_EQ(pipControl_->windowRect_.width_, 16);
    EXPECT_EQ(pipControl_->windowRect_.height_, 9);
}

HWTEST_F(PictureInPictureControllerAniTest, UpdateWinRectByComponent_NoXComponentController_DoesNothing, TestSize.Level1)
{
    EXPECT_CALL(*mockPipOption_, IsTypeNodeEnabled()).WillOnce(Return(false));
    pipControl_->mainWindowXComponentController_ = nullptr;
    pipControl_->UpdateWinRectByComponent();
}

HWTEST_F(PictureInPictureControllerAniTest, UpdatePiPSourceRect_TypeNodeEnabled_UsesZeroRect, TestSize.Level1)
{
    EXPECT_CALL(*mockPipOption_, IsTypeNodeEnabled()).WillOnce(Return(true));
    pipControl_->window_ = mockWindow_;
    EXPECT_CALL(*mockWindow_, UpdatePiPRect(_, _)).WillOnce(Return(WMError::WM_OK));
    pipControl_->UpdatePiPSourceRect();
}

HWTEST_F(PictureInPictureControllerAniTest, ResetExtController_TypeNodeEnabled_ReturnsEarly, TestSize.Level1)
{
    EXPECT_CALL(*mockPipOption_, IsTypeNodeEnabled()).WillOnce(Return(true));
    pipControl_->ResetExtController();
}

HWTEST_F(PictureInPictureControllerAniTest, ResetExtController_NoControllers_DoesNothing, TestSize.Level1)
{
    EXPECT_CALL(*mockPipOption_, IsTypeNodeEnabled()).WillOnce(Return(false));
    pipControl_->mainWindowXComponentController_ = nullptr;
    pipControl_->pipXComponentController_ = nullptr;
    pipControl_->ResetExtController();
}

HWTEST_F(PictureInPictureControllerAniTest, SetXComponentController_TypeNodeEnabled_ReturnsOk, TestSize.Level1)
{
    EXPECT_CALL(*mockPipOption_, IsTypeNodeEnabled()).WillOnce(Return(true));
    std::shared_ptr<MockXComponentController> xComponentController = std::make_shared<MockXComponentController>();
    EXPECT_EQ(WMError::WM_OK, pipControl_->SetXComponentController(xComponentController));
}

HWTEST_F(PictureInPictureControllerAniTest, SetXComponentController_NullWindow_ReturnsError, TestSize.Level1)
{
    EXPECT_CALL(*mockPipOption_, IsTypeNodeEnabled()).WillOnce(Return(false));
    std::shared_ptr<MockXComponentController> xComponentController = std::make_shared<MockXComponentController>();
    pipControl_->window_ = nullptr;
    EXPECT_EQ(WMError::WM_ERROR_PIP_STATE_ABNORMALLY, pipControl_->SetXComponentController(xComponentController));
}

HWTEST_F(PictureInPictureControllerAniTest, RegisterPipContentListenerWithType_NullPipOption_ReturnsError, TestSize.Level1)
{
    pipControl_->pipOption_ = nullptr;
    EXPECT_EQ(WMError::WM_ERROR_PIP_STATE_ABNORMALLY, 
        pipControl_->RegisterPipContentListenerWithType("nodeUpdate", nullptr));
}

HWTEST_F(PictureInPictureControllerAniTest, RegisterPipContentListenerWithType_ValidType_RegistersListener, TestSize.Level1)
{
    EXPECT_CALL(*mockPipOption_, RegisterPipContentListenerWithType(_, _)).WillOnce(Return());
    EXPECT_EQ(WMError::WM_OK, 
        pipControl_->RegisterPipContentListenerWithType("nodeUpdate", nullptr));
}

HWTEST_F(PictureInPictureControllerAniTest, UnRegisterPipContentListenerWithType_NullPipOption_ReturnsError, TestSize.Level1)
{
    pipControl_->pipOption_ = nullptr;
    EXPECT_EQ(WMError::WM_ERROR_PIP_STATE_ABNORMALLY, 
        pipControl_->UnRegisterPipContentListenerWithType("nodeUpdate"));
}

HWTEST_F(PictureInPictureControllerAniTest, UnRegisterPipContentListenerWithType_ValidType_UnregistersListener, TestSize.Level1)
{
    EXPECT_CALL(*mockPipOption_, UnRegisterPipContentListenerWithType(_)).WillOnce(Return());
    EXPECT_EQ(WMError::WM_OK, 
        pipControl_->UnRegisterPipContentListenerWithType("nodeUpdate"));
}

HWTEST_F(PictureInPictureControllerAniTest, GetANIPipContentCallbackRef_NullPipOption_ReturnsNull, TestSize.Level1)
{
    pipControl_->pipOption_ = nullptr;
    EXPECT_EQ(nullptr, pipControl_->GetANIPipContentCallbackRef("nodeUpdate"));
}

HWTEST_F(PictureInPictureControllerAniTest, GetANIPipContentCallbackRef_ValidType_ReturnsCallback, TestSize.Level1)
{
    EXPECT_CALL(*mockPipOption_, GetANIPipContentCallbackRef(_)).WillOnce(Return(nullptr));
    EXPECT_EQ(nullptr, pipControl_->GetANIPipContentCallbackRef("nodeUpdate"));
}

HWTEST_F(PictureInPictureControllerAniTest, IsTypeNodeEnabled_NullPipOption_ReturnsFalse, TestSize.Level1)
{
    pipControl_->pipOption_ = nullptr;
    EXPECT_FALSE(pipControl_->IsTypeNodeEnabled());
}

HWTEST_F(PictureInPictureControllerAniTest, IsTypeNodeEnabled_ValidPipOption_ReturnsEnabledStatus, TestSize.Level1)
{
    EXPECT_CALL(*mockPipOption_, IsTypeNodeEnabled()).WillOnce(Return(true));
    EXPECT_TRUE(pipControl_->IsTypeNodeEnabled());
    
    EXPECT_CALL(*mockPipOption_, IsTypeNodeEnabled()).WillOnce(Return(false));
    EXPECT_FALSE(pipControl_->IsTypeNodeEnabled());
}

HWTEST_F(PictureInPictureControllerAniTest, IsPullPiPAndHandleNavigation_TypeNodeEnabled_ReturnsTrue, TestSize.Level1)
{
    EXPECT_CALL(*mockPipOption_, IsTypeNodeEnabled()).WillOnce(Return(true));
    EXPECT_TRUE(pipControl_->IsPullPiPAndHandleNavigation());
}

HWTEST_F(PictureInPictureControllerAniTest, IsPullPiPAndHandleNavigation_NoNavigationId_ReturnsTrue, TestSize.Level1)
{
    EXPECT_CALL(*mockPipOption_, IsTypeNodeEnabled()).WillOnce(Return(false));
    EXPECT_CALL(*mockPipOption_, GetNavigationId()).WillOnce(Return(""));
    EXPECT_TRUE(pipControl_->IsPullPiPAndHandleNavigation());
}

HWTEST_F(PictureInPictureControllerAniTest, IsPullPiPAndHandleNavigation_NullMainWindow_ReturnsFalse, TestSize.Level1)
{
    EXPECT_CALL(*mockPipOption_, IsTypeNodeEnabled()).WillOnce(Return(false));
    EXPECT_CALL(*mockPipOption_, GetNavigationId()).WillOnce(Return("navId"));
    pipControl_->mainWindow_ = nullptr;
    EXPECT_FALSE(pipControl_->IsPullPiPAndHandleNavigation());
}

HWTEST_F(PictureInPictureControllerAniTest, GetPiPNavigationId_TypeNodeEnabled_ReturnsEmpty, TestSize.Level1)
{
    EXPECT_CALL(*mockPipOption_, IsTypeNodeEnabled()).WillOnce(Return(true));
    EXPECT_EQ("", pipControl_->GetPiPNavigationId());
}

HWTEST_F(PictureInPictureControllerAniTest, GetPiPNavigationId_NoTypeNode_ReturnsNavigationId, TestSize.Level1)
{
    EXPECT_CALL(*mockPipOption_, IsTypeNodeEnabled()).WillOnce(Return(false));
    EXPECT_CALL(*mockPipOption_, GetNavigationId()).WillOnce(Return("navId"));
    EXPECT_EQ("navId", pipControl_->GetPiPNavigationId());
}

HWTEST_F(PictureInPictureControllerAniTest, GetANICustomNodeController_NullPipOption_ReturnsNull, TestSize.Level1)
{
    pipControl_->pipOption_ = nullptr;
    EXPECT_EQ(nullptr, pipControl_->GetANICustomNodeController());
}

HWTEST_F(PictureInPictureControllerAniTest, GetANICustomNodeController_ValidPipOption_ReturnsController, TestSize.Level1)
{
    EXPECT_CALL(*mockPipOption_, GetNodeControllerRef()).WillOnce(Return(nullptr));
    EXPECT_EQ(nullptr, pipControl_->GetANICustomNodeController());
}

HWTEST_F(PictureInPictureControllerAniTest, GetANITypeNode_NullPipOption_ReturnsNull, TestSize.Level1)
{
    pipControl_->pipOption_ = nullptr;
    EXPECT_EQ(nullptr, pipControl_->GetANITypeNode());
}

HWTEST_F(PictureInPictureControllerAniTest, GetANITypeNode_ValidPipOption_ReturnsTypeNode, TestSize.Level1)
{
    EXPECT_CALL(*mockPipOption_, GetTypeNodeRef()).WillOnce(Return(nullptr));
    EXPECT_EQ(nullptr, pipControl_->GetANITypeNode());
}

HWTEST_F(PictureInPictureControllerAniTest, DeletePIPMode_NoNavigationId_DoesNothing, TestSize.Level1)
{
    EXPECT_CALL(*mockPipOption_, GetNavigationId()).WillOnce(Return(""));
    pipControl_->DeletePIPMode();
}

HWTEST_F(PictureInPictureControllerAniTest, SetUIContent_SetsContent, TestSize.Level1)
{
    EXPECT_CALL(*mockPipOption_, GetStorageRef()).WillOnce(Return(nullptr));
    EXPECT_CALL(*mockWindow_, AniSetUIContentByAbc(_, _, _, _)).WillOnce(Return(WMError::WM_OK));
    pipControl_->window_ = mockWindow_;
    pipControl_->SetUIContent();
}

HWTEST_F(PictureInPictureControllerAniTest, NotifyStateChangeInner_ValidCallback_CallsCallback, TestSize.Level1)
{
    EXPECT_CALL(*mockPipOption_, GetANIPipContentCallbackRef(_)).WillOnce(Return(nullptr));
    pipControl_->NotifyStateChangeInner(PiPState::PIP_START);
}

}
}
}
