/*
 * Copyright (c) 2021-2025 Huawei Device Co., Ltd.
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
#include <securec.h>
#include "common_test_utils.h"
#include "display_manager.h"
#include "mock_display_manager_adapter.h"
#include "pixel_map.h"
#include "singleton_mocker.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
using Mocker = SingletonMocker<DisplayManagerAdapter, MockDisplayManagerAdapter>;
class ScreenshotTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    virtual void SetUp() override;
    virtual void TearDown() override;
};
void ScreenshotTest::SetUpTestCase()
{
}

void ScreenshotTest::TearDownTestCase()
{
}

void ScreenshotTest::SetUp()
{
}

void ScreenshotTest::TearDown()
{
}

namespace {
/**
 * @tc.name: GetScreenshot_default
 * @tc.desc: SetWindowRect/GetWindowRect
 * @tc.type: FUNC
 */
HWTEST_F(ScreenshotTest, GetScreenshot_default, TestSize.Level1)
{
    std::unique_ptr<Mocker> m = std::make_unique<Mocker>();
    int32_t defaultUserId = CONCURRENT_USER_ID_DEFAULT;
    EXPECT_CALL(m->Mock(), GetDefaultDisplayInfo(defaultUserId)).Times(1).WillOnce(Return(nullptr));
    EXPECT_EQ(DISPLAY_ID_INVALID, DisplayManager::GetInstance().GetDefaultDisplayId());

    EXPECT_CALL(m->Mock(), GetDisplaySnapshot(_, _, _, _)).Times(1).WillOnce(Return(nullptr));
    ASSERT_EQ(nullptr, DisplayManager::GetInstance().GetScreenshot(0));
}

HWTEST_F(ScreenshotTest, GetScreenshot_01, TestSize.Level1)
{
    std::unique_ptr<Mocker> m = std::make_unique<Mocker>();
    int32_t defaultUserId = CONCURRENT_USER_ID_DEFAULT;
    EXPECT_CALL(m->Mock(), GetDefaultDisplayInfo(defaultUserId)).Times(1).WillOnce(Return(nullptr));
    EXPECT_EQ(DISPLAY_ID_INVALID, DisplayManager::GetInstance().GetDefaultDisplayId());

    Media::InitializationOptions opt;
    opt.size.width = CommonTestUtils::TEST_IMAGE_WIDTH;
    opt.size.height = CommonTestUtils::TEST_IMAGE_HEIGHT;
    std::shared_ptr<Media::PixelMap> pixelMap = Media::PixelMap::Create(opt);
    EXPECT_CALL(m->Mock(), GetDisplaySnapshot(_, _, _, _)).Times(1).WillOnce(Return(pixelMap));
    auto screenshot = DisplayManager::GetInstance().GetScreenshot(0);
    ASSERT_NE(nullptr, screenshot);

    uint32_t width = screenshot->GetWidth();
    uint32_t height = screenshot->GetHeight();
    EXPECT_EQ(width, CommonTestUtils::TEST_IMAGE_WIDTH);
    EXPECT_EQ(height, CommonTestUtils::TEST_IMAGE_HEIGHT);
}

/**
 * @tc.name: CaptureOptionSamplingMode001
 * @tc.desc: Test CaptureOption with DEFAULT sampling mode
 * @tc.type: FUNC
 */
HWTEST_F(ScreenshotTest, CaptureOptionSamplingMode001, TestSize.Level1)
{
    CaptureOption option;
    EXPECT_EQ(option.samplingMode_, ImageSamplingMode::DEFAULT);
}

/**
 * @tc.name: CaptureOptionSamplingMode002
 * @tc.desc: Test CaptureOption with different sampling modes
 * @tc.type: FUNC
 */
HWTEST_F(ScreenshotTest, CaptureOptionSamplingMode002, TestSize.Level1)
{
    CaptureOption option;
    option.samplingMode_ = ImageSamplingMode::NEAREST;
    EXPECT_EQ(option.samplingMode_, ImageSamplingMode::NEAREST);

    option.samplingMode_ = ImageSamplingMode::LINEAR;
    EXPECT_EQ(option.samplingMode_, ImageSamplingMode::LINEAR);

    option.samplingMode_ = ImageSamplingMode::LINEAR_MIPMAP;
    EXPECT_EQ(option.samplingMode_, ImageSamplingMode::LINEAR_MIPMAP);

    option.samplingMode_ = ImageSamplingMode::MITCHELL;
    EXPECT_EQ(option.samplingMode_, ImageSamplingMode::MITCHELL);

    option.samplingMode_ = ImageSamplingMode::CATMULL_ROM;
    EXPECT_EQ(option.samplingMode_, ImageSamplingMode::CATMULL_ROM);
}

/**
 * @tc.name: CaptureOptionSamplingMode003
 * @tc.desc: Test CaptureOption with all fields and sampling mode
 * @tc.type: FUNC
 */
HWTEST_F(ScreenshotTest, CaptureOptionSamplingMode003, TestSize.Level1)
{
    CaptureOption option;
    option.displayId_ = 100;
    option.scaleX_ = 0.5f;
    option.scaleY_ = 0.5f;
    option.isCaptureFullOfScreen_ = true;
    option.samplingMode_ = ImageSamplingMode::MITCHELL;

    EXPECT_EQ(option.displayId_, 100);
    EXPECT_EQ(option.scaleX_, 0.5f);
    EXPECT_EQ(option.scaleY_, 0.5f);
    EXPECT_TRUE(option.isCaptureFullOfScreen_);
    EXPECT_EQ(option.samplingMode_, ImageSamplingMode::MITCHELL);
}

/**
 * @tc.name: GetSnapshotWithOptionSamplingMode001
 * @tc.desc: Test GetSnapshotWithOption with DEFAULT sampling mode
 * @tc.type: FUNC
 */
HWTEST_F(ScreenshotTest, GetSnapshotWithOptionSamplingMode001, TestSize.Level1)
{
    std::unique_ptr<Mocker> m = std::make_unique<Mocker>();
    int32_t defaultUserId = CONCURRENT_USER_ID_DEFAULT;
    EXPECT_CALL(m->Mock(), GetDefaultDisplayInfo(defaultUserId)).Times(1).WillOnce(Return(nullptr));
    EXPECT_EQ(DISPLAY_ID_INVALID, DisplayManager::GetInstance().GetDefaultDisplayId());

    CaptureOption option;
    option.displayId_ = 0;
    option.samplingMode_ = ImageSamplingMode::DEFAULT;
    EXPECT_CALL(m->Mock(), GetDisplaySnapshotWithOption(_, _)).Times(1).WillOnce(Return(nullptr));
    ASSERT_EQ(nullptr, DisplayManager::GetInstance().GetSnapshotWithOption(option));
}

/**
 * @tc.name: GetSnapshotWithOptionSamplingMode002
 * @tc.desc: Test GetSnapshotWithOption with LINEAR sampling mode
 * @tc.type: FUNC
 */
HWTEST_F(ScreenshotTest, GetSnapshotWithOptionSamplingMode002, TestSize.Level1)
{
    std::unique_ptr<Mocker> m = std::make_unique<Mocker>();
    int32_t defaultUserId = CONCURRENT_USER_ID_DEFAULT;
    EXPECT_CALL(m->Mock(), GetDefaultDisplayInfo(defaultUserId)).Times(1).WillOnce(Return(nullptr));
    EXPECT_EQ(DISPLAY_ID_INVALID, DisplayManager::GetInstance().GetDefaultDisplayId());

    CaptureOption option;
    option.displayId_ = 0;
    option.samplingMode_ = ImageSamplingMode::LINEAR;

    Media::InitializationOptions opt;
    opt.size.width = CommonTestUtils::TEST_IMAGE_WIDTH;
    opt.size.height = CommonTestUtils::TEST_IMAGE_HEIGHT;
    std::shared_ptr<Media::PixelMap> pixelMap = Media::PixelMap::Create(opt);
    EXPECT_CALL(m->Mock(), GetDisplaySnapshotWithOption(_, _)).Times(1).WillOnce(Return(pixelMap));
    auto screenshot = DisplayManager::GetInstance().GetSnapshotWithOption(option);
    ASSERT_NE(nullptr, screenshot);
    EXPECT_EQ(screenshot->GetWidth(), CommonTestUtils::TEST_IMAGE_WIDTH);
    EXPECT_EQ(screenshot->GetHeight(), CommonTestUtils::TEST_IMAGE_HEIGHT);
}

/**
 * @tc.name: GetSnapshotWithOptionSamplingMode003
 * @tc.desc: Test GetSnapshotWithOption with MITCHELL sampling mode and custom scale
 * @tc.type: FUNC
 */
HWTEST_F(ScreenshotTest, GetSnapshotWithOptionSamplingMode003, TestSize.Level1)
{
    std::unique_ptr<Mocker> m = std::make_unique<Mocker>();
    int32_t defaultUserId = CONCURRENT_USER_ID_DEFAULT;
    EXPECT_CALL(m->Mock(), GetDefaultDisplayInfo(defaultUserId)).Times(1).WillOnce(Return(nullptr));
    EXPECT_EQ(DISPLAY_ID_INVALID, DisplayManager::GetInstance().GetDefaultDisplayId());

    CaptureOption option;
    option.displayId_ = 0;
    option.scaleX_ = 0.8f;
    option.scaleY_ = 0.8f;
    option.samplingMode_ = ImageSamplingMode::MITCHELL;

    Media::InitializationOptions opt;
    opt.size.width = CommonTestUtils::TEST_IMAGE_WIDTH;
    opt.size.height = CommonTestUtils::TEST_IMAGE_HEIGHT;
    std::shared_ptr<Media::PixelMap> pixelMap = Media::PixelMap::Create(opt);
    EXPECT_CALL(m->Mock(), GetDisplaySnapshotWithOption(_, _)).Times(1).WillOnce(Return(pixelMap));
    auto screenshot = DisplayManager::GetInstance().GetSnapshotWithOption(option);
    ASSERT_NE(nullptr, screenshot);
}

/**
 * @tc.name: GetSnapshotWithOptionSamplingMode004
 * @tc.desc: Test GetSnapshotWithOption with CATMULL_ROM sampling mode
 * @tc.type: FUNC
 */
HWTEST_F(ScreenshotTest, GetSnapshotWithOptionSamplingMode004, TestSize.Level1)
{
    std::unique_ptr<Mocker> m = std::make_unique<Mocker>();
    int32_t defaultUserId = CONCURRENT_USER_ID_DEFAULT;
    EXPECT_CALL(m->Mock(), GetDefaultDisplayInfo(defaultUserId)).Times(1).WillOnce(Return(nullptr));
    EXPECT_EQ(DISPLAY_ID_INVALID, DisplayManager::GetInstance().GetDefaultDisplayId());

    CaptureOption option;
    option.displayId_ = 0;
    option.samplingMode_ = ImageSamplingMode::CATMULL_ROM;

    Media::InitializationOptions opt;
    opt.size.width = CommonTestUtils::TEST_IMAGE_WIDTH;
    opt.size.height = CommonTestUtils::TEST_IMAGE_HEIGHT;
    std::shared_ptr<Media::PixelMap> pixelMap = Media::PixelMap::Create(opt);
    EXPECT_CALL(m->Mock(), GetDisplaySnapshotWithOption(_, _)).Times(1).WillOnce(Return(pixelMap));
    auto screenshot = DisplayManager::GetInstance().GetSnapshotWithOption(option);
    ASSERT_NE(nullptr, screenshot);
}
}
} // namespace Rosen
} // namespace OHOS
