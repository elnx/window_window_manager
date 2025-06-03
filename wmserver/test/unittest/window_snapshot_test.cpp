/*
 * Copyright (c) 2021-2022 Huawei Device Co., Ltd.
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
#include "snapshot_controller.h"
#include "wm_common.h"
#include "iremote_object_mocker.h"
#include "common_test_utils.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
class WindowSnapshotTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    virtual void SetUp() override;
    virtual void TearDown() override;
};

void WindowSnapshotTest::SetUpTestCase()
{
}

void WindowSnapshotTest::TearDownTestCase()
{
}

void WindowSnapshotTest::SetUp()
{
}

void WindowSnapshotTest::TearDown()
{
}

namespace {
/**
 * @tc.name: GetSnapshot
 * @tc.desc: GetSnapshot when parameter abilityToken is nullptr
 * @tc.type: FUNC
 */
HWTEST_F(WindowSnapshotTest, GetSnapshot01, TestSize.Level1)
{
    sptr<WindowRoot> root = nullptr;
    std::shared_ptr<AppExecFwk::EventHandler> handler = nullptr;
    sptr<SnapshotController> snapshotController_ = new SnapshotController(root, handler);
    std::shared_ptr<OHOS::Media::PixelMap> pixelMap;
    int32_t result = 0;
    snapshotController_->GetSnapshot(nullptr, pixelMap, result);
    ASSERT_EQ(static_cast<int32_t>(WMError::WM_ERROR_NULLPTR), result);
}

/**
 * @tc.name: GetSnapshot
 * @tc.desc: GetSnapshot when parameter abilityToken is nullptr
 * @tc.type: FUNC
 */
HWTEST_F(WindowSnapshotTest, GetSnapshot02, TestSize.Level1)
{
    sptr<WindowRoot> root = nullptr;
    std::shared_ptr<AppExecFwk::EventHandler> handler = nullptr;
    sptr<IRemoteObject> iRemoteObjectMocker = new IRemoteObjectMocker();

    sptr<SnapshotController> snapshotController_ = new SnapshotController(root, handler);
    std::shared_ptr<OHOS::Media::PixelMap> pixelMap;
    int32_t result = 0;
    snapshotController_->GetSnapshot(iRemoteObjectMocker, pixelMap, result);
    ASSERT_EQ(static_cast<int32_t>(WMError::WM_ERROR_NULLPTR), result);
}

/**
 * @tc.name: GetSnapshot
 * @tc.desc: GetSnapshot when parameter abilityToken is nullptr
 * @tc.type: FUNC
 */
HWTEST_F(WindowSnapshotTest, GetSnapshot03, TestSize.Level1)
{
    auto runner = AppExecFwk::EventRunner::Create("TestRunner");
    auto handler = std::make_shared<AppExecFwk::EventHandler>(runner);
    sptr<WindowRoot> root = nullptr;
    sptr<IRemoteObject> iRemoteObjectMocker = new IRemoteObjectMocker();
    
    sptr<SnapshotController> snapshotController_ = new SnapshotController(root, handler);
    std::shared_ptr<OHOS::Media::PixelMap> pixelMap;
    int32_t result = 0;
    snapshotController_->GetSnapshot(iRemoteObjectMocker, pixelMap, result);
    ASSERT_EQ(static_cast<int32_t>(WMError::WM_ERROR_NULLPTR), result);
}

/**
 * @tc.name: GetSnapshot
 * @tc.desc: GetSnapshot when parameter abilityToken is nullptr
 * @tc.type: FUNC
 */
HWTEST_F(WindowSnapshotTest, GetSnapshot04, TestSize.Level1)
{
    auto runner = AppExecFwk::EventRunner::Create("TestRunner");
    auto handler = std::make_shared<AppExecFwk::EventHandler>(runner);

    sptr<WindowRoot> root = new WindowRoot([](Event event, const sptr<IRemoteObject>& remoteObject) {});
    sptr<WindowProperty> property = new WindowProperty();
    sptr<WindowNode> node = new WindowNode();
    node->SetWindowProperty(property);
    root->windowNodeMap_.insert(std::make_pair(0, node));

    sptr<IRemoteObject> iRemoteObjectMocker = new IRemoteObjectMocker();
    node->abilityToken_ = iRemoteObjectMocker;

    sptr<SnapshotController> snapshotController = new SnapshotController(root, handler);
    std::shared_ptr<OHOS::Media::PixelMap> pixelMap;
    int32_t result = 0;
    snapshotController->GetSnapshot(iRemoteObjectMocker, pixelMap, result);
    ASSERT_EQ(static_cast<int32_t>(WMError::WM_ERROR_NULLPTR), result);

    sptr<IRemoteObject> iRemoteObjectMockerInvalid = new IRemoteObjectMocker();
    std::shared_ptr<OHOS::Media::PixelMap> pixelMap2;
    int32_t result2 = 0;
    snapshotController->GetSnapshot(iRemoteObjectMockerInvalid, pixelMap2, result2);
    ASSERT_EQ(static_cast<int32_t>(WMError::WM_ERROR_NULLPTR), result2);
}

/**
 * @tc.name: GetSnapshot
 * @tc.desc: GetSnapshot when parameter abilityToken is nullptr
 * @tc.type: FUNC
 */
HWTEST_F(WindowSnapshotTest, GetSnapshot05, TestSize.Level1)
{
    auto runner = AppExecFwk::EventRunner::Create("TestRunner");
    auto handler = std::make_shared<AppExecFwk::EventHandler>(runner);

    sptr<WindowRoot> root = new WindowRoot([](Event event, const sptr<IRemoteObject>& remoteObject) {});
    sptr<WindowNode> node = new WindowNode();
    sptr<WindowProperty> property = sptr<WindowProperty>::MakeSptr();
    EXPECT_NE(property, nullptr);
    node->SetWindowProperty(property);
    root->windowNodeMap_.insert(std::make_pair(0, node));

    sptr<IRemoteObject> iRemoteObjectMocker = new IRemoteObjectMocker();
    node->abilityToken_ = iRemoteObjectMocker;
    node->SetSnapshot(CommonTestUtils::CreatePixelMap());

    sptr<SnapshotController> snapshotController = new SnapshotController(root, handler);
    std::shared_ptr<OHOS::Media::PixelMap> pixelMap;
    int32_t result = 0;
    snapshotController->GetSnapshot(iRemoteObjectMocker, pixelMap, result);
    ASSERT_EQ(static_cast<int32_t>(WMError::WM_OK), result);
}
}
} // namespace Rosen
} // namespace OHOS
