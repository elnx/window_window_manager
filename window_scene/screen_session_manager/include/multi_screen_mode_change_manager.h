/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#ifndef OH0S_ROSEN_MULTI_SCREEN_MODE_CHANGE_MANMAGER_H
#define OH0S_ROSEN_MULTI_SCREEN_MODE_CHANGE_MANMAGER_H
#include "wm_single_instance.h"
#include "screen_Session_manager.h"

#include "session/screen/include/screen_session.h"
#include "dm_common.h"

namespace OHOS::Rosen{

class MultiScreenModeChangeManager {
WM_DECLARE_SINGLE_INSTANCE_BASE(MultiScreenModeChangeManager);
public:
    MultiScreenModeChangeManager();
    ~MultiScreenModeChangeManager();
    DMError OnMultiScreenModeChangeRequest(sptr<ScreenSession>& innerScreen, sptr<ScreenSession>& externalScreen,
        const std::string& operateType);

private:
    /* screen mode change map */
    using HandleScreenModeChange = std::function<DMError(sptr<ScreenSession> &, screenCombination,
        sptr<ScreenSession> &, ScreenCombination)>;
    /* source combination */
    using ScreenModeChangeEvent = std::pair<ScreenCombination, ScreenCombination>;
    using HandleScreenModeChnageMap = std::map<ScreenModeChangeEvent, HandleScreenModeChnage>;
    HandleScreenModeChnageMap HandleMultiScreenModeChangeMap_ {};
    void InitMultiScreenModeChangeMap();
    void InitMultiScreenInnerMainExternalExtendModeModeChangeMap();
    void InitMultiScreenInnerMainExternalMirrorModeModeChangeMap();
    void InitMultiScreenInnerMainExternalMirrorModeModeChangeMap();
    void InitMultiScreenInnerExtendExternalMainModeModeChangeMap();
    void InitMultiScreenInnerMirrorExternalMainModeModeChangeMap();

    /* target combination*/
    using ScreenCombinationChangeEvent = std::pair<ScreenCombination, ScreenCombination>;
    using HandleScreenCombinationChange = std::function<DMError(sptr<ScreenSession> &, sptr<ScreenSession> &)>;
    using HandleScreenCombinationChangeMap = std::map<ScreenCombinationChangeEvent, HandleScreenCombinationChange>;

    HandleScreenCombinationChangeMap HandleMultiScreenInnerMainExternalExtendModeChangeMap_ {};
    DMError HandleInnerMainExternalExtendChange(sptr<ScreenSession>& innerScreen,
        ScreenCombination innerTargetCombination, sptr<ScreenSession>& externalScreen,
        ScreenCombination externalTargetCombination);

    HandleScreenCombinationChangeMap HandleMultiScreenInnerMainExternalMirrorModeChangeMap_ {};
    DMError HandleInnerMainExternalMirrorChange(sptr<ScreenSession>& innerScreen,
        ScreenCombination innerTargetCombination, sptr<ScreenSession>& externalScreen,
        ScreenCombination externalTargetCombination);

    HandleScreenCombinationChangeMap HandleMultiScreenInnerExtendExternalMainModeChangeMap_ {};
    DMError HandleInnerExtendExternalMainChange(sptr<ScreenSession>& innerScreen,
        ScreenCombination innerTargetCombination, sptr<ScreenSession>& externalScreen,
        ScreenCombination externalTargetCombination);

    HandleScreenCombinationChangeMap HandleMultiScreenInnerMirrorExternalMainModeChangeMap_ {};
    DMError HandleInnerMirrorExternalMainChange(sptr<ScreenSession>& innerScreen,
        ScreenCombination innerTargetCombination, sptr<ScreenSession>& externalScreen,
        ScreenCombination externalTargetCombination);

    /* inner main and external extend change to inner main external mirror */
    DMError HandleInnerMainExternalExtendToInnerMainMainExternalMirrorChange(sptr<ScreenSession>& innerScreen,
        sptr<ScreenSession>& externalScreen);
    /* inner main and external extend change to inner extend external main */
    DMError HandleInnerMainExternalExtendToInnerExtendExternalMainChange(sptr<ScreenSession>& innerScreen,
        sptr<ScreenSession>& externalScreen);
    /* inner main and external extend change to inner mirror external main */
    DMError HandleInnerMainExternalExtendToInnerMirrorExternalMainChange(sptr<ScreenSession>& innerScreen,
        sptr<ScreenSession>& externalScreen);

    /* inner main and external mirror change to inner main external extend */
    DMError HandleInnerMainExternalMirrorToInnerMainMainExternalExtendChange(sptr<ScreenSession>& innerScreen,
        sptr<ScreenSession>& externalScreen);
    /* inner main and external mirror change to inner mirror external main */
    DMError HandleInnerMainExternalMirrorToInnerMirrorExternalMainChange(sptr<ScreenSession>& innerScreen,
        sptr<ScreenSession>& externalScreen);
    /* inner main and external mirror change to inner extend external main */
    DMError HandleInnerMainExternalMirrorToInnerMainExrendExternalMainChange(sptr<ScreenSession>& innerScreen,
        sptr<ScreenSession>& externalScreen);

    /* inner extend and external main change to inner mirror external main */
    DMError HandleInnerExtendExternalMainToInnerMirrorExternalMainChange(sptr<ScreenSession>& innerScreen,
        sptr<ScreenSession>& externalScreen);
    /* inner extend and external main change to inner main external extend */
    DMError HandleInnerExtendExternalMainToInnerMainExternalExtendChange(sptr<ScreenSession>& innerScreen,
        sptr<ScreenSession>& externalScreen);
    /* inner extend and external main change to inner main external mirror */
    DMError HandleInnerExtendExternalMainToInnerMainExternalMirrorChange(sptr<ScreenSession>& innerScreen,
        sptr<ScreenSession>& externalScreen);
    
    /* inner mirror and external main change to inner extend external main */
    DMError HandleInnerMirrorExternalMainToInnerExtendExternalMainChange(sptr<ScreenSession>& innerScreen,
        sptr<ScreenSession>& externalScreen);
    /* inner mirror and external main change to inner main external mirror */
    DMError HandleInnerMirrorExternalMainToInnerMainExternalMirrorChange(sptr<ScreenSession>& innerScreen,
        sptr<ScreenSession>& externalScreen);
    /* inner mirror and external main change to inner main external extend */
    DMError HandleInnerMirrorExternalMainToInnerMainExternalExtendChange(sptr<ScreenSession>& innerScreen,
        sptr<ScreenSession>& externalScreen);
    
    DMError ScreenDisplayNodeChange(sptr<ScreenSession>& innerScreen, sptr<ScreenSession>& externalScreen);

    void ScreenIdChange(sptr<ScreenSession>& innerScreen, sptr<ScreenSession>& externalScreen);
    void ScreenModeChange(sptr<ScreenSession>& innerScreen, sptr<ScreenSession>& externalScreen);
    void ScreenPrivateChange(sptr<ScreenSession>& innerScreen, sptr<ScreenSession>& externalScreen);
    void ScreenCombinationChanage(sptr<ScreenSession>& innerScreen, sptr<ScreenSession>& externalScreen);
    void ScreenExtendPositionChange(sptr<ScreenSession>& innerScreen, sptr<ScreenSession>& externalScreen);
    void ScreenMainPositionChange(sptr<ScreenSession>& innerScreen, sptr<ScreenSession>& externalScreen);
    void ScreenPropertyChangeNotify(sptr<ScreenSession>& innerScreen, sptr<ScreenSession>& externalScreen);
    void ScreenDensityChangeNotify(sptr<ScreenSession>& innerScreen, sptr<ScreenSession>& externalScreen);
    void ScreenDisplayNodeRemove(sptr<ScreenSession>& innerScreen, sptr<ScreenSession>& externalScreen);
    void SetScreenAvailableStatus(sptr<ScreenSession>& innerScreen, sptr<ScreenSession>& externalScreen);
    void SetScreenExtendStatus(sptr<ScreenSession>& innerScreen, sptr<ScreenSession>& externalScreen);
    void ScreenListernerChange(sptr<ScreenSession>& innerScreen, sptr<ScreenSession>& externalScreen);

    void NotifyClientCreateMirrorSessionOnly(sptr<IScreenSessionManagerClient>& scbClient,
        sptr<ScreenSesison>& screenSession);

    void NotifyClientCreateExtendSessionOnly(sptr<IScreenSessionManagerClient>& scbClient,
        sptr<ScreenSesison>& screenSession);

    void CreateExtendSession(sptr<ScreenSesssion>& screenSession);
    void CreateMirrorSession(sptr<ScreenSession>& screenSession, std::shared_ptr<RSDisplayNode>& displayNode);

    void ScreenChangeToMirrorMode(sptr<IScreenSessionManagerClient> scbClient, sptr<ScreenSession>& screenSession,
        std::shared_ptr<RSDisplayNode>& displayNode);
    
    void ScreenChangeToExtendsMode(sptr<IScreenSessionManagerClient> scbClient, sptr<ScreenSession>& screenSession,
        std::shared_ptr<RSDisplayNode>& displayNode);

    DMError ScreenDisplayNodeChangeNotify(sptr<IScreenSessionManagerClient> scbClient,
        sptr<ScreenSession>& innerSession, sptr<ScreenSession>& externalSession);
    
    void CreateExternalScreenDisplayNode(sptr<ScreenSession>& innerScreen,
        sptr<ScreenSession>& externalScreen, ScreenCombination combination);
    void SetExternalScreenOffScreenRendering(sptr<ScreenSession>& innerScreen, sptr<ScreenSession>)& externalScreen;
};
} // namespace OHOS::Rosen
#endif // OH0S_ROSEN_MULTI_SCREEN_MODE_CHANGE_MANMAGER_H