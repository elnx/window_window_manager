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

#ifndef OHOS_ROSEN_RS_MODIFIER_IMPL_H
#define OHOS_ROSEN_RS_MODIFIER_IMPL_H

#include "modifier/rs_property.h"
#include "modifier_ng/geometry/rs_bounds_modifier.h"
#include "modifier_ng/geometry/rs_frame_modifier.h"

namespace OHOS {
namespace Rosen {
template<typename T>
class RSAnimatablePropertyImpl : public RSAnimatableProperty<T> {
public:
    explicit RSAnimatablePropertyImpl(PropertyId id): id_(id) {}
    void SetPropertyId(PropertyId id) { id_ = id; }
};

class RSBoundsModifierImpl : public ModifierNG::RSBoundsModifier {
public:
    explicit RSBoundsModifierImpl(ModifierId id): id_(id) {}
    void SetModifierId(ModifierId id) { id_ = id; }
};

class RSFrameModifierImpl : public ModifierNG::RSFrameModifier {
public:
    explicit RSFrameModifierImpl(ModifierId id): id_(id) {}
    void SetModifierId(ModifierId id) { id_ = id; }
};
} // namespace Rosen
} // namespace OHOS

#endif // OHOS_ROSEN_RS_MODIFIER_IMPL_H