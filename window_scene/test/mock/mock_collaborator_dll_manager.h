#ifndef MOCK_COLLABORATOR_DLL_MANAGER_H
#define MOCK_COLLABORATOR_DLL_MANAGER_H
 
#include <cstdint>
 
#include "want.h"
#include "session_info.h"
 
namespace OHOS::Rosen {
class MockCollaboratorDllManager {
public:
    static void MockPreHandleStartAbility(int32_t callerTypeForAnco);
};
}  // namespace OHOS::Rosen
 
#endif  // MOCK_COLLABORATOR_DLL_MANAGER_H