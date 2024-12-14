/*
 * Copyright (c) 2022 Huawei Device Co., Ltd.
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

#include "window_property.h"
#include "wm_common_inner.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
class WindowPropertyTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    virtual void SetUp() override;
    virtual void TearDown() override;
};

void WindowPropertyTest::SetUpTestCase()
{
}

void WindowPropertyTest::TearDownTestCase()
{
}

void WindowPropertyTest::SetUp()
{
}

void WindowPropertyTest::TearDown()
{
}

namespace {
/**
 * @tc.name: MarshallingUnmarshalling01
 * @tc.desc: Marshalling Unmarshalling test01
 * @tc.type: FUNC
 */
HWTEST_F(WindowPropertyTest, MarshallingUnmarshalling01, Function | SmallTest | Level2)
{
    WindowProperty winPropSrc;
    winPropSrc.SetWindowName("MarshallingUnmarshalling01");
    Rect rect = { 1, 1, 1, 1 };
    winPropSrc.SetWindowRect(rect);
    Rect requestRect = { 1, 1, 1, 1 };
    winPropSrc.SetRequestRect(requestRect);
    winPropSrc.SetDecoStatus(true);
    winPropSrc.SetWindowType(WindowType::APP_MAIN_WINDOW_BASE);
    winPropSrc.SetWindowMode(WindowMode::WINDOW_MODE_FULLSCREEN);
    winPropSrc.SetLastWindowMode(WindowMode::WINDOW_MODE_FULLSCREEN);
    winPropSrc.SetWindowFlags(1);
    winPropSrc.SetFullScreen(true);
    winPropSrc.SetFocusable(true);
    winPropSrc.SetTouchable(true);
    winPropSrc.SetPrivacyMode(true);
    winPropSrc.SetTransparent(true);
    winPropSrc.SetAlpha(1.0);
    winPropSrc.SetBrightness(1.0);
    winPropSrc.SetDisplayId(1);
    winPropSrc.SetWindowId(2);

    Parcel parcel;
    winPropSrc.Marshalling(parcel);
    WindowProperty* winPropDst = winPropSrc.Unmarshalling(parcel);

    ASSERT_EQ(winPropDst->GetWindowName(), "MarshallingUnmarshalling01");
    ASSERT_EQ(winPropDst->GetWindowRect(), rect);
    ASSERT_EQ(winPropDst->GetRequestRect(), requestRect);
    ASSERT_EQ(winPropDst->GetDecoStatus(), true);
    ASSERT_EQ(winPropDst->GetWindowType(), WindowType::APP_MAIN_WINDOW_BASE);
    ASSERT_EQ(winPropDst->GetWindowMode(), WindowMode::WINDOW_MODE_FULLSCREEN);
    ASSERT_EQ(winPropDst->GetLastWindowMode(), WindowMode::WINDOW_MODE_FULLSCREEN);
    ASSERT_EQ(winPropDst->GetWindowFlags(), 1);
    ASSERT_EQ(winPropDst->GetFullScreen(), true);
    ASSERT_EQ(winPropDst->GetFocusable(), true);
    ASSERT_EQ(winPropDst->GetTouchable(), true);
    ASSERT_EQ(winPropDst->GetPrivacyMode(), true);
    ASSERT_EQ(winPropDst->GetTransparent(), true);
    ASSERT_EQ(winPropDst->GetAlpha(), 1.0);
    ASSERT_EQ(winPropDst->GetBrightness(), 1.0);
    ASSERT_EQ(winPropDst->GetDisplayId(), 1);
    ASSERT_EQ(winPropDst->GetWindowId(), 2);
    delete winPropDst;
}

/**
 * @tc.name: MarshallingUnmarshalling02
 * @tc.desc: Marshalling Unmarshalling test02
 * @tc.type: FUNC
 */
HWTEST_F(WindowPropertyTest, MarshallingUnmarshalling02, Function | SmallTest | Level2)
{
    WindowProperty winPropSrc;
    winPropSrc.SetWindowName("MarshallingUnmarshalling02");
    winPropSrc.SetParentId(1);
    winPropSrc.SetDecorEnable(true);
    PointInfo offset = { 1, 1 };
    winPropSrc.SetHitOffset(offset);
    winPropSrc.SetAnimationFlag(1);
    winPropSrc.SetWindowSizeChangeReason(WindowSizeChangeReason::MAXIMIZE);
    winPropSrc.SetTokenState(true);
    winPropSrc.SetCallingWindow(1);
    winPropSrc.SetTurnScreenOn(true);
    winPropSrc.SetKeepScreenOn(true);
    winPropSrc.SetWindowModeSupportType(1);
    winPropSrc.SetRequestWindowModeSupportType(1);
    winPropSrc.SetDragType(DragType::DRAG_LEFT_OR_RIGHT);

    Parcel parcel;
    winPropSrc.Marshalling(parcel);
    WindowProperty* winPropDst = winPropSrc.Unmarshalling(parcel);

    ASSERT_EQ(winPropDst->GetWindowName(), "MarshallingUnmarshalling02");
    ASSERT_EQ(winPropDst->GetParentId(), 1);
    ASSERT_EQ(winPropDst->GetDecorEnable(), true);
    ASSERT_EQ(winPropDst->GetAnimationFlag(), 1);
    ASSERT_EQ(winPropDst->GetWindowSizeChangeReason(), WindowSizeChangeReason::MAXIMIZE);
    ASSERT_EQ(winPropDst->GetTokenState(), true);
    ASSERT_EQ(winPropDst->GetCallingWindow(), 1);
    ASSERT_EQ(winPropDst->IsTurnScreenOn(), true);
    ASSERT_EQ(winPropDst->IsKeepScreenOn(), true);
    ASSERT_EQ(winPropDst->GetWindowModeSupportType(), 1);
    ASSERT_EQ(winPropDst->GetRequestWindowModeSupportType(), 1);
    ASSERT_EQ(winPropDst->GetDragType(), DragType::DRAG_LEFT_OR_RIGHT);
    delete winPropDst;
}

/**
 * @tc.name: MarshallingUnmarshalling03
 * @tc.desc: Marshalling Unmarshalling test03
 * @tc.type: FUNC
 */
HWTEST_F(WindowPropertyTest, MarshallingUnmarshalling03, Function | SmallTest | Level2)
{
    WindowProperty winPropSrc;
    winPropSrc.SetWindowName("MarshallingUnmarshalling03");
    winPropSrc.SetStretchable(true);
    winPropSrc.SetAccessTokenId(1);
    winPropSrc.SetZoomTransform(true);
    winPropSrc.SetDisplayZoomState(true);
    AbilityInfo info = { "1", "1", 1 };
    winPropSrc.SetAbilityInfo(info);
    winPropSrc.SetSnapshotSkip(true);
    winPropSrc.SetTextFieldPositionY(1.0);
    winPropSrc.SetTextFieldHeight(1.0);

    Parcel parcel;
    winPropSrc.Marshalling(parcel);
    WindowProperty* winPropDst = winPropSrc.Unmarshalling(parcel);

    ASSERT_EQ(winPropDst->GetWindowName(), "MarshallingUnmarshalling03");
    ASSERT_EQ(winPropDst->GetStretchable(), true);
    ASSERT_EQ(winPropDst->GetAccessTokenId(), 1);
    ASSERT_EQ(winPropDst->GetZoomTransform(), true);
    ASSERT_EQ(winPropDst->GetDisplayZoomState(), true);
    ASSERT_EQ(winPropDst->GetSnapshotSkip(), true);
    ASSERT_EQ(winPropDst->GetTextFieldPositionY(), 1.0);
    ASSERT_EQ(winPropDst->GetTextFieldHeight(), 1.0);
    delete winPropDst;
}

/**
 * @tc.name: CopyFrom01
 * @tc.desc: CopyFrom test
 * @tc.type: FUNC
 */
HWTEST_F(WindowPropertyTest, CopyFrom01, Function | SmallTest | Level2)
{
    const sptr<WindowProperty> winPropSrc = new WindowProperty();
    ASSERT_NE(winPropSrc, nullptr);
    winPropSrc->SetWindowName("CopyFrom01");
    Rect rect = { 1, 1, 1, 1 };
    winPropSrc->SetWindowRect(rect);
    Rect requestRect = { 1, 1, 1, 1 };
    winPropSrc->SetRequestRect(requestRect);
    winPropSrc->SetDecoStatus(true);
    winPropSrc->SetWindowType(WindowType::APP_MAIN_WINDOW_BASE);
    winPropSrc->SetWindowMode(WindowMode::WINDOW_MODE_FULLSCREEN);
    winPropSrc->SetLastWindowMode(WindowMode::WINDOW_MODE_FULLSCREEN);
    winPropSrc->SetWindowFlags(1);
    winPropSrc->SetFullScreen(true);
    winPropSrc->SetFocusable(true);
    winPropSrc->SetTouchable(true);
    winPropSrc->SetPrivacyMode(true);
    winPropSrc->SetTransparent(true);
    winPropSrc->SetAlpha(1.0);
    winPropSrc->SetBrightness(1.0);
    winPropSrc->SetDisplayId(1);
    winPropSrc->SetWindowId(2);

    WindowProperty winPropDst;
    winPropDst.CopyFrom(winPropSrc);

    ASSERT_EQ(winPropDst.GetWindowName(), "CopyFrom01");
    ASSERT_EQ(winPropDst.GetWindowRect(), rect);
    ASSERT_EQ(winPropDst.GetRequestRect(), requestRect);
    ASSERT_EQ(winPropDst.GetDecoStatus(), true);
    ASSERT_EQ(winPropDst.GetWindowType(), WindowType::APP_MAIN_WINDOW_BASE);
    ASSERT_EQ(winPropDst.GetWindowMode(), WindowMode::WINDOW_MODE_FULLSCREEN);
    ASSERT_EQ(winPropDst.GetLastWindowMode(), WindowMode::WINDOW_MODE_FULLSCREEN);
    ASSERT_EQ(winPropDst.GetWindowFlags(), 1);
    ASSERT_EQ(winPropDst.GetFullScreen(), true);
    ASSERT_EQ(winPropDst.GetFocusable(), true);
    ASSERT_EQ(winPropDst.GetTouchable(), true);
    ASSERT_EQ(winPropDst.GetPrivacyMode(), true);
    ASSERT_EQ(winPropDst.GetTransparent(), true);
    ASSERT_EQ(winPropDst.GetAlpha(), 1.0);
    ASSERT_EQ(winPropDst.GetBrightness(), 1.0);
    ASSERT_EQ(winPropDst.GetDisplayId(), 1);
    ASSERT_EQ(winPropDst.GetWindowId(), 2);
}

/**
 * @tc.name: CopyFrom02
 * @tc.desc: CopyFrom test
 * @tc.type: FUNC
 */
HWTEST_F(WindowPropertyTest, CopyFrom02, Function | SmallTest | Level2)
{
    const sptr<WindowProperty> winPropSrc = new WindowProperty();
    ASSERT_NE(winPropSrc, nullptr);
    winPropSrc->SetWindowName("CopyFrom02");
    winPropSrc->SetParentId(1);
    winPropSrc->SetDecorEnable(true);
    PointInfo offset = { 1, 1 };
    winPropSrc->SetHitOffset(offset);
    winPropSrc->SetAnimationFlag(1);
    winPropSrc->SetWindowSizeChangeReason(WindowSizeChangeReason::MAXIMIZE);
    winPropSrc->SetTokenState(true);
    winPropSrc->SetCallingWindow(1);
    winPropSrc->SetTurnScreenOn(true);
    winPropSrc->SetKeepScreenOn(true);
    winPropSrc->SetWindowModeSupportType(1);
    winPropSrc->SetRequestWindowModeSupportType(1);
    winPropSrc->SetDragType(DragType::DRAG_LEFT_OR_RIGHT);

    WindowProperty winPropDst;
    winPropDst.CopyFrom(winPropSrc);

    ASSERT_EQ(winPropDst.GetWindowName(), "CopyFrom02");
    ASSERT_EQ(winPropDst.GetParentId(), 1);
    ASSERT_EQ(winPropDst.GetDecorEnable(), true);
    ASSERT_EQ(winPropDst.GetAnimationFlag(), 1);
    ASSERT_EQ(winPropDst.GetWindowSizeChangeReason(), WindowSizeChangeReason::MAXIMIZE);
    ASSERT_EQ(winPropDst.GetTokenState(), true);
    ASSERT_EQ(winPropDst.GetCallingWindow(), 1);
    ASSERT_EQ(winPropDst.IsTurnScreenOn(), true);
    ASSERT_EQ(winPropDst.IsKeepScreenOn(), true);
    ASSERT_EQ(winPropDst.GetWindowModeSupportType(), 1);
    ASSERT_EQ(winPropDst.GetRequestWindowModeSupportType(), 1);
    ASSERT_EQ(winPropDst.GetDragType(), DragType::DRAG_LEFT_OR_RIGHT);
}

/**
 * @tc.name: CopyFrom03
 * @tc.desc: CopyFrom test
 * @tc.type: FUNC
 */
HWTEST_F(WindowPropertyTest, CopyFrom03, Function | SmallTest | Level2)
{
    const sptr<WindowProperty> winPropSrc = new WindowProperty();
    ASSERT_NE(winPropSrc, nullptr);
    winPropSrc->SetWindowName("CopyFrom03");
    winPropSrc->SetStretchable(true);
    winPropSrc->SetAccessTokenId(1);
    winPropSrc->SetZoomTransform(true);
    winPropSrc->SetDisplayZoomState(true);
    AbilityInfo info = { "1", "1", 1 };
    winPropSrc->SetAbilityInfo(info);
    winPropSrc->SetSnapshotSkip(true);
    winPropSrc->SetTextFieldPositionY(1.0);
    winPropSrc->SetTextFieldHeight(1.0);

    WindowProperty winPropDst;
    winPropDst.CopyFrom(winPropSrc);

    ASSERT_EQ(winPropDst.GetWindowName(), "CopyFrom03");
    ASSERT_EQ(winPropDst.GetStretchable(), true);
    ASSERT_EQ(winPropDst.GetAccessTokenId(), 1);
    ASSERT_EQ(winPropDst.GetZoomTransform(), true);
    ASSERT_EQ(winPropDst.GetDisplayZoomState(), true);
    ASSERT_EQ(winPropDst.GetSnapshotSkip(), true);
    ASSERT_EQ(winPropDst.GetTextFieldPositionY(), 1.0);
    ASSERT_EQ(winPropDst.GetTextFieldHeight(), 1.0);
}

/**
 * @tc.name: Read
 * @tc.desc: Read test
 * @tc.type: FUNC
 */
HWTEST_F(WindowPropertyTest, Read, Function | SmallTest | Level2)
{
    WindowProperty winPropSrc;
    winPropSrc.SetPrivacyMode(true);
    winPropSrc.SetTransparent(true);

    Parcel parcel;
    winPropSrc.Marshalling(parcel);

    WindowProperty winPropDst;
    winPropDst.Read(parcel, PropertyChangeAction::ACTION_UPDATE_RECT);
    winPropDst.Read(parcel, PropertyChangeAction::ACTION_UPDATE_MODE);
    winPropDst.Read(parcel, PropertyChangeAction::ACTION_UPDATE_FLAGS);
    winPropDst.Read(parcel, PropertyChangeAction::ACTION_UPDATE_OTHER_PROPS);
    winPropDst.Read(parcel, PropertyChangeAction::ACTION_UPDATE_FOCUSABLE);
    winPropDst.Read(parcel, PropertyChangeAction::ACTION_UPDATE_TOUCHABLE);
    winPropDst.Read(parcel, PropertyChangeAction::ACTION_UPDATE_CALLING_WINDOW);
    winPropDst.Read(parcel, PropertyChangeAction::ACTION_UPDATE_ORIENTATION);
    winPropDst.Read(parcel, PropertyChangeAction::ACTION_UPDATE_TURN_SCREEN_ON);
    winPropDst.Read(parcel, PropertyChangeAction::ACTION_UPDATE_KEEP_SCREEN_ON);
    winPropDst.Read(parcel, PropertyChangeAction::ACTION_UPDATE_SET_BRIGHTNESS);
    winPropDst.Read(parcel, PropertyChangeAction::ACTION_UPDATE_MODE_SUPPORT_INFO);
    winPropDst.Read(parcel, PropertyChangeAction::ACTION_UPDATE_TOUCH_HOT_AREA);
    winPropDst.Read(parcel, PropertyChangeAction::ACTION_UPDATE_TRANSFORM_PROPERTY);
    winPropDst.Read(parcel, PropertyChangeAction::ACTION_UPDATE_ANIMATION_FLAG);
    winPropDst.Read(parcel, PropertyChangeAction::ACTION_UPDATE_PRIVACY_MODE);
    winPropDst.Read(parcel, PropertyChangeAction::ACTION_UPDATE_SYSTEM_PRIVACY_MODE);

    ASSERT_EQ(false, winPropDst.GetPrivacyMode());
    ASSERT_EQ(false, winPropDst.GetTransparent());
}

/**
 * @tc.name: Write
 * @tc.desc: Write test
 * @tc.type: FUNC
 */
HWTEST_F(WindowPropertyTest, Write, Function | SmallTest | Level2)
{
    Parcel parcel;
    WindowProperty winPropDst;
    ASSERT_EQ(true, winPropDst.Write(parcel, PropertyChangeAction::ACTION_UPDATE_RECT));
    ASSERT_EQ(true, winPropDst.Write(parcel, PropertyChangeAction::ACTION_UPDATE_MODE));
    ASSERT_EQ(true, winPropDst.Write(parcel, PropertyChangeAction::ACTION_UPDATE_FLAGS));
    ASSERT_EQ(true, winPropDst.Write(parcel, PropertyChangeAction::ACTION_UPDATE_OTHER_PROPS));
    ASSERT_EQ(true, winPropDst.Write(parcel, PropertyChangeAction::ACTION_UPDATE_FOCUSABLE));
    ASSERT_EQ(true, winPropDst.Write(parcel, PropertyChangeAction::ACTION_UPDATE_TOUCHABLE));
    ASSERT_EQ(true, winPropDst.Write(parcel, PropertyChangeAction::ACTION_UPDATE_CALLING_WINDOW));
    ASSERT_EQ(true, winPropDst.Write(parcel, PropertyChangeAction::ACTION_UPDATE_ORIENTATION));
    ASSERT_EQ(true, winPropDst.Write(parcel, PropertyChangeAction::ACTION_UPDATE_TURN_SCREEN_ON));
    ASSERT_EQ(true, winPropDst.Write(parcel, PropertyChangeAction::ACTION_UPDATE_KEEP_SCREEN_ON));
    ASSERT_EQ(true, winPropDst.Write(parcel, PropertyChangeAction::ACTION_UPDATE_SET_BRIGHTNESS));
    ASSERT_EQ(true, winPropDst.Write(parcel, PropertyChangeAction::ACTION_UPDATE_MODE_SUPPORT_INFO));
    ASSERT_EQ(true, winPropDst.Write(parcel, PropertyChangeAction::ACTION_UPDATE_TOUCH_HOT_AREA));
    ASSERT_EQ(true, winPropDst.Write(parcel, PropertyChangeAction::ACTION_UPDATE_TRANSFORM_PROPERTY));
    ASSERT_EQ(true, winPropDst.Write(parcel, PropertyChangeAction::ACTION_UPDATE_ANIMATION_FLAG));
}

/**
 * @tc.name: SetAbilityInfo
 * @tc.desc: Test SetAbilityInfo and GetAbilityInfo
 * @tc.type: FUNC
 */
HWTEST_F(WindowPropertyTest, SetAbilityInfo, Function | SmallTest | Level2)
{
    WindowProperty winPropDst;
    AbilityInfo info;
    info.bundleName_ = "testBundleName";
    info.abilityName_ = "testAbilityName";
    winPropDst.SetAbilityInfo(info);
    ASSERT_EQ("testBundleName", winPropDst.GetAbilityInfo().bundleName_);
    ASSERT_EQ("testAbilityName", winPropDst.GetAbilityInfo().abilityName_);
}

/**
 * @tc.name: ResumeLastWindowMode
 * @tc.desc: Test ResumeLastWindowMode
 * @tc.type: FUNC
 */
HWTEST_F(WindowPropertyTest, ResumeLastWindowMode, Function | SmallTest | Level2)
{
    WindowProperty winPropDst;
    winPropDst.windowModeSupportType_ = WindowModeSupport::WINDOW_MODE_SUPPORT_PIP;
    winPropDst.lastMode_ = WindowMode::WINDOW_MODE_PIP;
    winPropDst.mode_ = WindowMode::WINDOW_MODE_UNDEFINED;
    winPropDst.ResumeLastWindowMode();
    ASSERT_EQ(WindowMode::WINDOW_MODE_PIP, winPropDst.mode_);

    winPropDst.windowModeSupportType_ = WindowModeSupport::WINDOW_MODE_SUPPORT_SPLIT_SECONDARY;
    winPropDst.lastMode_ = WindowMode::WINDOW_MODE_PIP;
    winPropDst.mode_ = WindowMode::WINDOW_MODE_UNDEFINED;
    winPropDst.ResumeLastWindowMode();
    ASSERT_EQ(WindowMode::WINDOW_MODE_UNDEFINED, winPropDst.mode_);

    winPropDst.windowModeSupportType_ = WindowModeSupport::WINDOW_MODE_SUPPORT_FLOATING;
    winPropDst.lastMode_ = WindowMode::WINDOW_MODE_PIP;
    winPropDst.mode_ = WindowMode::WINDOW_MODE_UNDEFINED;
    winPropDst.ResumeLastWindowMode();
    ASSERT_EQ(WindowMode::WINDOW_MODE_FLOATING, winPropDst.mode_);
}

/**
 * @tc.name: AddWindowFlag001
 * @tc.desc: AddWindowFlag test
 * @tc.type: FUNC
 */
HWTEST_F(WindowPropertyTest, AddWindowFlag001, Function | SmallTest | Level2)
{
    WindowProperty winPropSrc;
    int resultValue = 0;
    WindowFlag flag = WindowFlag::WINDOW_FLAG_NEED_AVOID;
    std::function<void()> func = [&]() {
        winPropSrc.AddWindowFlag(flag);
        resultValue = 1;
    };
    func();
    ASSERT_EQ(resultValue, 1);
}

/**
 * @tc.name: GetRequestRect001
 * @tc.desc: GetRequestRect test
 * @tc.type: FUNC
 */
HWTEST_F(WindowPropertyTest, GetRequestRect001, Function | SmallTest | Level2)
{
    WindowProperty winPropSrc;
    Rect requestRect { 0, 0, 0, 0 };
    winPropSrc.SetRequestRect(requestRect);
    Rect res = winPropSrc.GetRequestRect();
    ASSERT_EQ(res, requestRect);
}

/**
 * @tc.name: GetWindowSizeChangeReason001
 * @tc.desc: GetWindowSizeChangeReason test
 * @tc.type: FUNC
 */
HWTEST_F(WindowPropertyTest, GetWindowSizeChangeReason001, Function | SmallTest | Level2)
{
    WindowProperty winPropSrc;
    WindowSizeChangeReason reason = WindowSizeChangeReason::UNDEFINED;
    winPropSrc.SetWindowSizeChangeReason(reason);
    WindowSizeChangeReason res = winPropSrc.GetWindowSizeChangeReason();
    ASSERT_EQ(res, reason);
}

/**
 * @tc.name: GetFullScreen001
 * @tc.desc: GetFullScreen test
 * @tc.type: FUNC
 */
HWTEST_F(WindowPropertyTest, GetFullScreen001, Function | SmallTest | Level2)
{
    WindowProperty winPropSrc;
    bool isFullScreen = true;
    winPropSrc.SetFullScreen(isFullScreen);
    bool res = winPropSrc.GetFullScreen();
    ASSERT_EQ(res, isFullScreen);
}

/**
 * @tc.name: GetFocusable001
 * @tc.desc: GetFocusable test
 * @tc.type: FUNC
 */
HWTEST_F(WindowPropertyTest, GetFocusable001, Function | SmallTest | Level2)
{
    WindowProperty winPropSrc;
    bool isFocusable = true;
    winPropSrc.SetFocusable(isFocusable);
    bool res = winPropSrc.GetFocusable();
    ASSERT_EQ(res, isFocusable);
}

/**
 * @tc.name: GetTouchable001
 * @tc.desc: GetTouchable test
 * @tc.type: FUNC
 */
HWTEST_F(WindowPropertyTest, GetTouchable001, Function | SmallTest | Level2)
{
    WindowProperty winPropSrc;
    bool isTouchable = true;
    winPropSrc.SetTouchable(isTouchable);
    bool res = winPropSrc.GetFocusable();
    ASSERT_EQ(res, isTouchable);
}

/**
 * @tc.name: GetCallingWindow001
 * @tc.desc: GetCallingWindow test
 * @tc.type: FUNC
 */
HWTEST_F(WindowPropertyTest, GetCallingWindow001, Function | SmallTest | Level2)
{
    WindowProperty winPropSrc;
    uint32_t windowId = 1;
    winPropSrc.SetCallingWindow(windowId);
    uint32_t res = winPropSrc.GetCallingWindow();
    ASSERT_EQ(res, windowId);
}

/**
 * @tc.name: GetPrivacyMode001
 * @tc.desc: GetPrivacyMode test
 * @tc.type: FUNC
 */
HWTEST_F(WindowPropertyTest, GetPrivacyMode001, Function | SmallTest | Level2)
{
    WindowProperty winPropSrc;
    bool isPrivate = true;
    winPropSrc.SetPrivacyMode(isPrivate);
    bool res = winPropSrc.GetPrivacyMode();
    ASSERT_EQ(res, isPrivate);
}

/**
 * @tc.name: GetSystemPrivacyMode001
 * @tc.desc: GetSystemPrivacyMode test
 * @tc.type: FUNC
 */
HWTEST_F(WindowPropertyTest, GetSystemPrivacyMode001, Function | SmallTest | Level2)
{
    WindowProperty winPropSrc;
    bool isSystemPrivate = true;
    winPropSrc.SetSystemPrivacyMode(isSystemPrivate);
    bool res = winPropSrc.GetSystemPrivacyMode();
    ASSERT_EQ(res, isSystemPrivate);
}

/**
 * @tc.name: GetSnapshotSkip001
 * @tc.desc: GetSnapshotSkip test
 * @tc.type: FUNC
 */
HWTEST_F(WindowPropertyTest, GetSnapshotSkip001, Function | SmallTest | Level2)
{
    WindowProperty winPropSrc;
    bool isSkip = true;
    winPropSrc.SetSnapshotSkip(isSkip);
    bool res = winPropSrc.GetSnapshotSkip();
    ASSERT_EQ(res, isSkip);
}

/**
 * @tc.name: GetAlpha011
 * @tc.desc: GetAlpha test
 * @tc.type: FUNC
 */
HWTEST_F(WindowPropertyTest, GetAlpha001, Function | SmallTest | Level2)
{
    WindowProperty winPropSrc;
    float alpha = 1;
    winPropSrc.SetAlpha(alpha);
    float res = winPropSrc.GetAlpha();
    ASSERT_EQ(res, alpha);
}

/**
 * @tc.name: GetBrightness001
 * @tc.desc: GetBrightness test
 * @tc.type: FUNC
 */
HWTEST_F(WindowPropertyTest, GetBrightness001, Function | SmallTest | Level2)
{
    WindowProperty winPropSrc;
    float brightness = 1;
    winPropSrc.SetBrightness(brightness);
    float res = winPropSrc.GetBrightness();
    ASSERT_EQ(res, brightness);
}

/**
 * @tc.name: IsTurnScreenOn001
 * @tc.desc: IsTurnScreenOn test
 * @tc.type: FUNC
 */
HWTEST_F(WindowPropertyTest, IsTurnScreenOn001, Function | SmallTest | Level2)
{
    WindowProperty winPropSrc;
    bool turnScreenOn = true;
    winPropSrc.SetTurnScreenOn(turnScreenOn);
    bool res = winPropSrc.IsTurnScreenOn();
    ASSERT_EQ(res, turnScreenOn);
}

/**
 * @tc.name: IsKeepScreenOn001
 * @tc.desc: IsKeepScreenOn test
 * @tc.type: FUNC
 */
HWTEST_F(WindowPropertyTest, IsKeepScreenOn001, Function | SmallTest | Level2)
{
    WindowProperty winPropSrc;
    bool keepScreenOn = true;
    winPropSrc.SetKeepScreenOn(keepScreenOn);
    bool res = winPropSrc.IsKeepScreenOn();
    ASSERT_EQ(res, keepScreenOn);
}

/**
 * @tc.name: GetWindowFlags001
 * @tc.desc: GetWindowFlags test
 * @tc.type: FUNC
 */
HWTEST_F(WindowPropertyTest, GetWindowFlags001, Function | SmallTest | Level2)
{
    WindowProperty winPropSrc;
    uint32_t flags = 1;
    winPropSrc.SetWindowFlags(flags);
    uint32_t res = winPropSrc.GetWindowFlags();
    ASSERT_EQ(res, flags);
}

/**
 * @tc.name: GetSystemBarProperty001
 * @tc.desc: GetSystemBarProperty test
 * @tc.type: FUNC
 */
HWTEST_F(WindowPropertyTest, GetSystemBarProperty001, Function | SmallTest | Level2)
{
    WindowProperty winPropSrc;
    SystemBarProperty property;
    WindowType type = WindowType::WINDOW_TYPE_STATUS_BAR;
    winPropSrc.SetSystemBarProperty(type, property);
    std::unordered_map<WindowType, SystemBarProperty> res = winPropSrc.GetSystemBarProperty();
    ASSERT_EQ(res[type], property);
}

/**
 * @tc.name: GetStretchable001
 * @tc.desc: GetHitOffset test
 * @tc.type: FUNC
 */
HWTEST_F(WindowPropertyTest, GetStretchable001, Function | SmallTest | Level2)
{
    WindowProperty winPropSrc;
    bool stretchable = true;
    winPropSrc.SetStretchable(stretchable);
    bool res = winPropSrc.GetStretchable();
    ASSERT_EQ(res, stretchable);
}

/**
 * @tc.name: GetAnimationFlag001
 * @tc.desc: GetAnimationFlag test
 * @tc.type: FUNC
 */
HWTEST_F(WindowPropertyTest, GetAnimationFlag001, Function | SmallTest | Level2)
{
    WindowProperty winPropSrc;
    uint32_t animationFlag = 1;
    winPropSrc.SetAnimationFlag(animationFlag);
    uint32_t res = winPropSrc.GetAnimationFlag();
    ASSERT_EQ(res, animationFlag);
}

/**
 * @tc.name: GetWindowModeSupportType001
 * @tc.desc: GetWindowModeSupportType test
 * @tc.type: FUNC
 */
HWTEST_F(WindowPropertyTest, GetWindowModeSupportType001, Function | SmallTest | Level2)
{
    WindowProperty winPropSrc;
    uint32_t windowModeSupportType = 1;
    winPropSrc.SetWindowModeSupportType(windowModeSupportType);
    uint32_t res = winPropSrc.GetWindowModeSupportType();
    ASSERT_EQ(res, windowModeSupportType);
}

/**
 * @tc.name: GetRequestWindowModeSupportType001
 * @tc.desc: GetRequestWindowModeSupportType test
 * @tc.type: FUNC
 */
HWTEST_F(WindowPropertyTest, GetRequestWindowModeSupportType001, Function | SmallTest | Level2)
{
    WindowProperty winPropSrc;
    uint32_t requestWindowModeSupportType = 1;
    winPropSrc.SetRequestWindowModeSupportType(requestWindowModeSupportType);
    uint32_t res = winPropSrc.GetRequestWindowModeSupportType();
    ASSERT_EQ(res, requestWindowModeSupportType);
}

/**
 * @tc.name: GetTokenState001
 * @tc.desc: GetTokenState test
 * @tc.type: FUNC
 */
HWTEST_F(WindowPropertyTest, GetTokenState001, Function | SmallTest | Level2)
{
    WindowProperty winPropSrc;
    bool hasToken = true;
    winPropSrc.SetTokenState(hasToken);
    bool res = winPropSrc.GetTokenState();
    ASSERT_EQ(res, hasToken);
}

/**
 * @tc.name: GetDragType001
 * @tc.desc: GetDragType test
 * @tc.type: FUNC
 */
HWTEST_F(WindowPropertyTest, GetDragType001, Function | SmallTest | Level2)
{
    WindowProperty winPropSrc;
    DragType dragType = DragType::DRAG_UNDEFINED;
    winPropSrc.SetDragType(dragType);
    DragType res = winPropSrc.GetDragType();
    ASSERT_EQ(res, dragType);
}

/**
 * @tc.name: GetOriginRect001
 * @tc.desc: GetOriginRect test
 * @tc.type: FUNC
 */
HWTEST_F(WindowPropertyTest, GetOriginRect001, Function | SmallTest | Level2)
{
    WindowProperty winPropSrc;
    Rect rect = { 0, 0, 0, 0 };
    winPropSrc.SetOriginRect(rect);
    Rect res = winPropSrc.GetOriginRect();
    ASSERT_EQ(res, rect);
}

/**
 * @tc.name: SetTouchHotAreas001
 * @tc.desc: SetTouchHotAreas test
 * @tc.type: FUNC
 */
HWTEST_F(WindowPropertyTest, SetTouchHotAreas001, Function | SmallTest | Level2)
{
    WindowProperty winPropSrc;
    std::vector<Rect> rects;
    winPropSrc.SetTouchHotAreas(rects);
    winPropSrc.GetTouchHotAreas(rects);
    ASSERT_EQ(rects, winPropSrc.touchHotAreas_);
}

/**
 * @tc.name: SetAspectRatio001
 * @tc.desc: SetAspectRatio test
 * @tc.type: FUNC
 */
HWTEST_F(WindowPropertyTest, SetAspectRatio001, Function | SmallTest | Level2)
{
    WindowProperty winPropSrc;
    float ratio = 1;
    winPropSrc.SetAspectRatio(ratio);
    float res = winPropSrc.GetAspectRatio();
    ASSERT_EQ(res, ratio);
}

/**
 * @tc.name: SetMaximizeMode001
 * @tc.desc: SetMaximizeMode test
 * @tc.type: FUNC
 */
HWTEST_F(WindowPropertyTest, SetMaximizeMode001, Function | SmallTest | Level2)
{
    WindowProperty winPropSrc;
    MaximizeMode maximizeMode = { MaximizeMode::MODE_RECOVER };
    winPropSrc.SetMaximizeMode(maximizeMode);
    MaximizeMode res = winPropSrc.GetMaximizeMode();
    ASSERT_EQ(res, maximizeMode);
}

/**
 * @tc.name: GetAccessTokenId001
 * @tc.desc: GetAccessTokenId test
 * @tc.type: FUNC
 */
HWTEST_F(WindowPropertyTest, GetAccessTokenId001, Function | SmallTest | Level2)
{
    WindowProperty winPropSrc;
    uint32_t accessTokenId = 1;
    winPropSrc.SetAccessTokenId(accessTokenId);
    uint32_t res = winPropSrc.GetAccessTokenId();
    ASSERT_EQ(res, accessTokenId);
}

/**
 * @tc.name: SetWindowGravity001
 * @tc.desc: SetWindowGravity test
 * @tc.type: FUNC
 */
HWTEST_F(WindowPropertyTest, GetAccessTokenId001, Function | SmallTest | Level2)
{
    WindowProperty winPropSrc;
    WindowGravity gravity = WindowGravity::WINDOW_GRAVITY_FLOAT;
    uint32_t percent = 1;
    winPropSrc.SetWindowGravity(gravity, percent);
    winPropSrc.GetWindowGravity(gravity, percent);
    ASSERT_EQ(gravity, winPropSrc.windowGravity_);
    ASSERT_EQ(percent, winPropSrc.windowGravitySizePercent_);
}

/**
 * @tc.name: Write001
 * @tc.desc: Write test
 * @tc.type: FUNC
 */
HWTEST_F(WindowPropertyTest, Write001, Function | SmallTest | Level2)
{
    WindowProperty winPropDst;
    Parcel parcel;
    ASSERT_EQ(true, winPropDst.Write(parcel, PropertyChangeAction::ACTION_UPDATE_PRIVACY_MODE));
    ASSERT_EQ(true, winPropDst.Write(parcel, PropertyChangeAction::ACTION_UPDATE_SYSTEM_PRIVACY_MODE));
    ASSERT_EQ(true, winPropDst.Write(parcel, PropertyChangeAction::ACTION_UPDATE_SNAPSHOT_SKIP));
    ASSERT_EQ(true, winPropDst.Write(parcel, PropertyChangeAction::ACTION_UPDATE_ASPECT_RATIO));
    ASSERT_EQ(true, winPropDst.Write(parcel, PropertyChangeAction::ACTION_UPDATE_MAXIMIZE_STATE));
}

/**
 * @tc.name: Read001
 * @tc.desc: Read test
 * @tc.type: FUNC
 */
HWTEST_F(WindowPropertyTest, Read001, Function | SmallTest | Level2)
{
    WindowProperty winPropSrc;
    winPropSrc.SetPrivacyMode(true);
    winPropSrc.SetTransparent(true);

    Parcel parcel;
    winPropSrc.Marshalling(parcel);

    WindowProperty winPropDst;
    winPropDst.Read(parcel, PropertyChangeAction::ACTION_UPDATE_SNAPSHOT_SKIP);
    winPropDst.Read(parcel, PropertyChangeAction::ACTION_UPDATE_ASPECT_RATIO);
    winPropDst.Read(parcel, PropertyChangeAction::ACTION_UPDATE_MAXIMIZE_STATE);

    ASSERT_EQ(false, winPropDst.GetPrivacyMode());
    ASSERT_EQ(false, winPropDst.GetTransparent());
}

/**
 * @tc.name: GetTextFieldPositionY001
 * @tc.desc: GetTextFieldPositionY test
 * @tc.type: FUNC
 */
HWTEST_F(WindowPropertyTest, GetTextFieldPositionY001, Function | SmallTest | Level2)
{
    WindowProperty winPropSrc;
    double textFieldPositionY = 1;
    winPropSrc.SetTextFieldPositionY(textFieldPositionY);
    double res = winPropSrc.GetTextFieldPositionY();
    ASSERT_EQ(res, textFieldPositionY);
}

/**
 * @tc.name: GetTextFieldHeight001
 * @tc.desc: GetTextFieldHeight test
 * @tc.type: FUNC
 */
HWTEST_F(WindowPropertyTest, GetTextFieldHeight001, Function | SmallTest | Level2)
{
    WindowProperty winPropSrc;
    double textFieldHeight = 1;
    winPropSrc.SetTextFieldHeight(textFieldHeight);
    double res = winPropSrc.GetTextFieldHeight();
    ASSERT_EQ(res, textFieldHeight);
}
}
} // namespace Rosen
} // namespace OHOS