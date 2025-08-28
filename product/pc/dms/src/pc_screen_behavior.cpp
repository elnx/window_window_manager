#include "pc_screen_behavior.h"
#include "screen_session.h"
#include "screen_session_manager.h"
#include
#include
#include
#include
#include <string_ex.h>
#include <unique_fd.h>
#include <unordered_set>
#include "input_manager.h"

#include <hitrace_meter.h>
#ifdef DEVICE_STATUS_ENABLE
#include <interaction_manager.h>
#endif // DEVICE_STATUS_ENABLE
#include <hisysevent.h>
#include <input_manager.h>
#include <ipc_skeleton.h>
#include <parameter.h>
#include <parameters.h>
#include <privacy_kit.h>
#include <screen_power_utils.h>
#include <system_ability_definition.h>
#include <transaction/rs_interfaces.h>
#include <xcollie/watchdog.h>

#include "dm_common.h"
#include "fold_screen_state_internel.h"
#ifdef WM_MULTI_SCREEN_ENABLE
#include "multi_screen_change_utils.h"
#include "multi_screen_manager.h"
#include "multi_screen_power_change_manager.h"
#endif
#include "connection/screen_cast_connection.h"
#include "connection/screen_snapshot_picker_connection.h"
#include "dms_xcollie.h"
#include "mock_session_manager_service.h"
#include "param_update/param_update_helper.h"
#include "permission.h"
#include "pipeline/rs_node_map.h"
#include "publish/screen_session_publish.h"
#include "rs_adapter.h"
#include "scene_board_judgement.h"
#include "screen_cache.h"
#include "screen_rotation_property.h"
#include "screen_scene_config.h"
#include "screen_sensor_connector.h"
#include "screen_sensor_plugin.h"
#include "screen_session_dumper.h"
#include "screen_setting_helper.h"
#include "session_permission.h"
#include "surface_capture_future.h"
#include "sys_cap_util.h"
#include "window_manager_hilog.h"
#ifdef POWERMGR_DISPLAY_MANAGER_ENABLE
#include <display_power_mgr_client.h>
#endif
#ifdef FOLD_ABILITY_ENABLE
#include "fold_screen_controller/secondary_fold_sensor_manager.h"
#include "fold_screen_controller/super_fold_policy.h"
#include "fold_screen_controller/super_fold_sensor_manager.h"
#include "fold_screen_controller/super_fold_state_manager.h"
#endif
#include "screen_aod_plugin.h"
#include "wm_single_instance.h"

using namespace OHOS::Rosen;
using OHOS::sptr;
// const int32_t PRODUCT_CODE_SIZE = 4;

sptr PcScreenBehavior::GetPhysicalScreenSession(ScreenId screenId, ScreenId defScreenId, ScreenProperty property)
{
    TLOGI(WmsLogTag::DMS, "PC: Creating physical screen session %{public}lu", screenId);
    ScreenSessionConfig config = {
        .screenId = screenId,
        .rsId = screenId,
        .defaultScreenId = defScreenId,
        .property = property,
    };
    return new ScreenSession(config, ScreenSessionReason::CREATE_SESSION_FOR_REAL);
}

sptr PcScreenBehavior::GetPhysicalScreenSession(ScreenId screenId) const
{
    TLOGI(WmsLogTag::DMS, "GetPhysicalScreenSession is not supported on pc");
    return nullptr;
}
void PcScreenBehavior::FreeDisplayMirrorNodeInner(const sptr mirrorSession)
{
    if (mirrorSession == nullptr) {
        TLOGI(WmsLogTag::DMS, "mirrorSession is null");
        return;
    }
    {
        std::shared_ptr displayNode = mirrorSession->GetDisplayNode();
        if (displayNode == nullptr) {
            TLOGI(WmsLogTag::DMS, "displayNode is null");
            return;
        }
        displayNode->RemoveFromTree();
        mirrorSession->ReleaseDisplayNode();
    }
    TLOGI(WmsLogTag::DMS, "free displayNode on pc");
    RSTransactionAdapter::FlushImplicitTransaction(mirrorSession->GetRSUIContext());
}