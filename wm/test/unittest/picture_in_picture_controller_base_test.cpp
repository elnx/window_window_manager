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

#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "picture_in_picture_controller_base.h"
#include "picture_in_picture_option.h"
#include "window.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
namespace {

class MockWindowForPipBase : public Window {
public:
    MOCK_METHOD1(SetTransparent, WMError(bool isTransparent));
};

class TestPipControllerBase : public PictureInPictureControllerBase {
public:
    TestPipControllerBase(const sptr<PipOption>& option, const sptr<Window>& mainWindow, uint32_t mainWindowId,
        napi_env env)
        : PictureInPictureControllerBase(option, mainWindow, mainWindowId, env) {}

    ~TestPipControllerBase() override = default;

    WMError StartPictureInPicture(StartPipType startType) override
    {
        (void)startType;
        return WMError::WM_OK;
    }

    void UpdateContentSize(int32_t width, int32_t height) override
    {
        (void)width;
        (void)height;
    }

    WMError SetXComponentController(std::shared_ptr<XComponentController> xComponentController) override
    {
        (void)xComponentController;
        return WMError::WM_OK;
    }

    void RestorePictureInPictureWindow() override {}

    bool WasUpdateSourceRectCalled() const
    {
        return updateSourceRectCalled_;
    }

protected:
    WMError CreatePictureInPictureWindow(StartPipType startType) override
    {
        (void)startType;
        return WMError::WM_OK;
    }

    void UpdateWinRectByComponent() override {}

    void SetUIContent() const override {}

    void UpdatePiPSourceRect() const override
    {
        updateSourceRectCalled_ = true;
    }

private:
    mutable bool updateSourceRectCalled_ = false;
};

class CounterPiPWindowSizeObserver : public IPiPWindowSize {
public:
    void OnPipSizeChange(const PiPWindowSize& size) override
    {
        called++;
        lastSize = size;
    }

    void OnPipSizeChange(uint32_t controllerId, const PiPWindowSize& size) override
    {
        calledWithId++;
        lastControllerId = controllerId;
        lastSizeWithId = size;
    }

    int called = 0;
    int calledWithId = 0;
    uint32_t lastControllerId = 0;
    PiPWindowSize lastSize {};
    PiPWindowSize lastSizeWithId {};
};

class CounterPiPStartObserver : public IPiPStartObserver {
public:
    void OnPipStart(uint32_t controllerId, uint8_t requestId, uint64_t surfaceId) override
    {
        called++;
        lastControllerId = controllerId;
        lastRequestId = requestId;
        lastSurfaceId = surfaceId;
    }

    int called = 0;
    uint32_t lastControllerId = 0;
    uint8_t lastRequestId = 0;
    uint64_t lastSurfaceId = 0;
};

class PictureInPictureControllerBaseTest : public Test {
public:
    void SetUp() override
    {
        option_ = sptr<PipOption>::MakeSptr();
        ASSERT_NE(option_, nullptr);
        mainWindow_ = sptr<MockWindowForPipBase>::MakeSptr();
        ASSERT_NE(mainWindow_, nullptr);
        ctrl_ = sptr<TestPipControllerBase>::MakeSptr(option_, mainWindow_, 100, nullptr);
        ASSERT_NE(ctrl_, nullptr);
        ctrl_->SetControllerId(77);
    }

    sptr<PipOption> option_;
    sptr<Window> mainWindow_;
    sptr<TestPipControllerBase> ctrl_;
};

/**
 * @tc.name: SetControllerIdAndGetControllerId
 * @tc.desc: SetControllerId/GetControllerId basic contract.
 * @tc.type: FUNC
 */
HWTEST_F(PictureInPictureControllerBaseTest, SetControllerIdAndGetControllerId, TestSize.Level1)
{
    ctrl_->SetControllerId(123);
    EXPECT_EQ(ctrl_->GetControllerId(), 123u);
}

/**
 * @tc.name: SurfaceId_BasicContract
 * @tc.desc: SetSurfaceId/GetSurfaceId basic contract.
 * @tc.type: FUNC
 */
HWTEST_F(PictureInPictureControllerBaseTest, SurfaceId_BasicContract, TestSize.Level1)
{
    const uint64_t sid = 987654321;
    ctrl_->SetSurfaceId(sid);
    EXPECT_EQ(ctrl_->GetSurfaceId(), sid);
}

/**
 * @tc.name: RegisterPiPWindowSize_DuplicateAndUnregisterAll
 * @tc.desc: Register/duplicate register/unregister all for window size observers.
 * @tc.type: FUNC
 */
HWTEST_F(PictureInPictureControllerBaseTest, RegisterPiPWindowSize_DuplicateAndUnregisterAll, TestSize.Level1)
{
    sptr<CounterPiPWindowSizeObserver> listener = sptr<CounterPiPWindowSizeObserver>::MakeSptr();
    ASSERT_NE(listener, nullptr);

    EXPECT_EQ(ctrl_->RegisterPiPWindowSize(nullptr), WMError::WM_ERROR_NULLPTR);
    EXPECT_EQ(ctrl_->RegisterPiPWindowSize(listener), WMError::WM_OK);
    EXPECT_EQ(ctrl_->RegisterPiPWindowSize(listener), WMError::WM_OK); // duplicate should not append

    auto holders = ctrl_->GetPictureInPictureSizeObserver();
    EXPECT_EQ(holders.size(), 1u);

    ctrl_->UnregisterAllPiPWindowSize();
    EXPECT_EQ(ctrl_->GetPictureInPictureSizeObserver().size(), 0u);

    ctrl_->UnregisterAllPiPWindowSize(); // idempotent
    EXPECT_EQ(ctrl_->GetPictureInPictureSizeObserver().size(), 0u);
}

/**
 * @tc.name: PipSizeChange_InvokeObserver
 * @tc.desc: PipSizeChange should notify size observers.
 * @tc.type: FUNC
 */
HWTEST_F(PictureInPictureControllerBaseTest, PipSizeChange_InvokeObserver, TestSize.Level1)
{
    sptr<CounterPiPWindowSizeObserver> listener = sptr<CounterPiPWindowSizeObserver>::MakeSptr();
    ASSERT_NE(listener, nullptr);
    EXPECT_EQ(ctrl_->RegisterPiPWindowSize(listener), WMError::WM_OK);

    ctrl_->PipSizeChange(10.2, 20.8, 1.5);
    EXPECT_EQ(listener->called, 1);
    EXPECT_EQ(listener->lastSize.width, 10u);
    EXPECT_EQ(listener->lastSize.height, 21u);
    EXPECT_DOUBLE_EQ(listener->lastSize.scale, 1.5);
    EXPECT_EQ(listener->calledWithId, 1);
    EXPECT_EQ(listener->lastControllerId, ctrl_->GetControllerId());
    EXPECT_EQ(listener->lastSizeWithId.width, 10u);
    EXPECT_EQ(listener->lastSizeWithId.height, 21u);
    EXPECT_DOUBLE_EQ(listener->lastSizeWithId.scale, 1.5);
}

/**
 * @tc.name: UnregisterAllLifecycleAndControlObservers
 * @tc.desc: UnregisterAll should clear lifecycle/control observers and getters should reflect changes.
 * @tc.type: FUNC
 */
HWTEST_F(PictureInPictureControllerBaseTest, UnregisterAllLifecycleAndControlObservers, TestSize.Level1)
{
    auto life = sptr<IPiPLifeCycle>::MakeSptr();
    ASSERT_NE(life, nullptr);
    auto actionObs = sptr<IPiPActionObserver>::MakeSptr();
    ASSERT_NE(actionObs, nullptr);
    auto ctrlObs = sptr<IPiPControlObserver>::MakeSptr();
    ASSERT_NE(ctrlObs, nullptr);

    EXPECT_EQ(ctrl_->RegisterPiPLifecycle(life), WMError::WM_OK);
    EXPECT_EQ(ctrl_->RegisterPiPActionObserver(actionObs), WMError::WM_OK);
    EXPECT_EQ(ctrl_->RegisterPiPControlObserver(ctrlObs), WMError::WM_OK);

    EXPECT_EQ(ctrl_->GetPictureInPictureLifecycle().size(), 1u);
    EXPECT_EQ(ctrl_->GetPictureInPictureActionObserver().size(), 1u);
    EXPECT_EQ(ctrl_->GetPictureInPictureControlObserver().size(), 1u);

    ctrl_->UnregisterAllPiPLifecycle();
    ctrl_->UnregisterAllPiPControlObserver();
    EXPECT_EQ(ctrl_->GetPictureInPictureLifecycle().size(), 0u);
    EXPECT_EQ(ctrl_->GetPictureInPictureControlObserver().size(), 0u);

    EXPECT_EQ(ctrl_->UnregisterPiPActionObserver(actionObs), WMError::WM_OK);
    EXPECT_EQ(ctrl_->GetPictureInPictureActionObserver().size(), 0u);

    // idempotent
    ctrl_->UnregisterAllPiPLifecycle();
    ctrl_->UnregisterAllPiPControlObserver();
    EXPECT_EQ(ctrl_->GetPictureInPictureLifecycle().size(), 0u);
    EXPECT_EQ(ctrl_->GetPictureInPictureControlObserver().size(), 0u);
}

/**
 * @tc.name: RegisterPiPStart_DuplicateAndUnregisterAll
 * @tc.desc: Register/duplicate register/unregister all for start observers.
 * @tc.type: FUNC
 */
HWTEST_F(PictureInPictureControllerBaseTest, RegisterPiPStart_DuplicateAndUnregisterAll, TestSize.Level1)
{
    sptr<CounterPiPStartObserver> listener = sptr<CounterPiPStartObserver>::MakeSptr();
    ASSERT_NE(listener, nullptr);

    EXPECT_EQ(ctrl_->RegisterPiPStart(nullptr), WMError::WM_ERROR_NULLPTR);
    EXPECT_EQ(ctrl_->RegisterPiPStart(listener), WMError::WM_OK);
    EXPECT_EQ(ctrl_->RegisterPiPStart(listener), WMError::WM_OK);
    EXPECT_EQ(ctrl_->GetPictureInPictureStartObserver().size(), 1u);

    EXPECT_EQ(ctrl_->UnregisterPiPStart(nullptr), WMError::WM_ERROR_NULLPTR);
    EXPECT_EQ(ctrl_->UnregisterPiPStart(listener), WMError::WM_OK);
    EXPECT_EQ(ctrl_->GetPictureInPictureStartObserver().size(), 0u);

    EXPECT_EQ(ctrl_->RegisterPiPStart(listener), WMError::WM_OK);
    ctrl_->UnregisterAllPiPStart();
    EXPECT_EQ(ctrl_->GetPictureInPictureStartObserver().size(), 0u);
}

/**
 * @tc.name: LocateSource_WindowNullAndNotNull
 * @tc.desc: LocateSource should do nothing when window_ is null; otherwise should set transparent and update source rect.
 * @tc.type: FUNC
 */
HWTEST_F(PictureInPictureControllerBaseTest, LocateSource_WindowNullAndNotNull, TestSize.Level1)
{
    // window_ is null by default
    ctrl_->LocateSource();
    EXPECT_FALSE(ctrl_->WasUpdateSourceRectCalled());

    auto window = sptr<MockWindowForPipBase>::MakeSptr();
    ASSERT_NE(window, nullptr);
    EXPECT_CALL(*window, SetTransparent(true)).Times(1).WillOnce(Return(WMError::WM_OK));
    ctrl_->SetPipWindow(window);
    ctrl_->LocateSource();
    EXPECT_TRUE(ctrl_->WasUpdateSourceRectCalled());
}

} // namespace
} // namespace Rosen
} // namespace OHOS


