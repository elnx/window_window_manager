/*
 * Copyright (c) 2023-2024 Huawei Device Co., Ltd.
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

const LayeredDrawableDescriptor = requireNapi('arkui.drawableDescriptor').LayeredDrawableDescriptor;
const TITLE_ICON_SIZE = '20vp';
const TITLE_PADDING_START = '20vp';
const TITLE_ELEMENT_MARGIN_HORIZONTAL = '12vp';
const TITLE_TEXT_FONT_SIZE = '16fp';
const TITLE_TEXT_FONT_WEIGHT = '500px';
const TITLE_ROW_HEIGHT = '37vp'
export class Index extends ViewPU {
  constructor(parent, params, __localStorage, elmtId = -1) {
    super(parent, __localStorage, elmtId);
    this.__appLabel = new ObservedPropertySimplePU('', this, 'appLabel');
    this.__appTitle = new ObservedPropertySimplePU('', this, 'appTitle');
    this.__textColor = new ObservedPropertySimplePU(0x66000000, this, 'textColor');
    this.__pixelMap = new ObservedPropertyObjectPU(undefined, this, 'pixelMap');
    this.__iconOpacity = new ObservedPropertySimplePU(0.4, this, 'iconOpacity');
    this.setInitiallyProvidedValue(params);
  }
  setInitiallyProvidedValue(params) {
    if (params.textColor !== undefined) {
      this.textColor = params.textColor;
    }
    if (params.appLabel !== undefined) {
      this.appLabel = params.appLabel;
    }
    if (params.appTitle !== undefined) {
      this.appTitle = params.appTitle;
    }
    if (params.pixelMap !== undefined) {
      this.pixelMap = params.pixelMap;
    }
    if (params.iconOpacity !== undefined) {
      this.iconOpacity = params.iconOpacity;
    }
  }
  updateStateVars(params) {
  }
  purgeVariableDependenciesOnElmtId(rmElmtId) {
    this.__textColor.purgeDependencyOnElmtId(rmElmtId);
    this.__appLabel.purgeDependencyOnElmtId(rmElmtId);
    this.__appTitle.purgeDependencyOnElmtId(rmElmtId);
    this.__pixelMap.purgeDependencyOnElmtId(rmElmtId);
    this.__iconOpacity.purgeDependencyOnElmtId(rmElmtId);
  }
  aboutToBeDeleted() {
    this.__textColor.aboutToBeDeleted();
    this.__appLabel.aboutToBeDeleted();
    this.__appTitle.aboutToBeDeleted();
    this.__pixelMap.aboutToBeDeleted();
    this.__iconOpacity.aboutToBeDeleted();
    SubscriberManager.Get().delete(this.id__());
    this.aboutToBeDeletedInternal();
  }
  get textColor() {
    return this.__textColor.get();
  }
  set textColor(newValue) {
    this.__textColor.set(newValue);
  }
  get appLabel() {
    return this.__appLabel.get();
  }
  set appLabel(newValue) {
    this.__appLabel.set(newValue);
  }
  get appTitle() {
    return this.__appTitle.get();
  }
  set appTitle(newValue) {
      this.__appTitle.set(newValue);
  }
  get pixelMap() {
    return this.__pixelMap.get();
  }
  set pixelMap(newValue) {
    this.__pixelMap.set(newValue);
  }
  get iconOpacity() {
    return this.__iconOpacity.get();
  }
  set iconOpacity(newValue) {
    this.__iconOpacity.set(newValue);
  }
  onWindowFocused() {
    this.textColor = { "id": 125829186, "type": 10001, params: [], "bundleName": "", "moduleName": "" };
    this.iconOpacity = 1;
  }
  onWindowUnfocused() {
    this.textColor = { "id": 125829186, "type": 10001, params: [], "bundleName": "", "moduleName": "" };
    this.iconOpacity = 0.4;
  }
  setAppTitle(content) {
    this.appTitle = content;
  }
  setAppIcon(pixelMap) {
    this.pixelMap = pixelMap;
  }
  initialRender() {
    this.observeComponentCreation((elmtId, isInitialRender) => {
      ViewStackProcessor.StartGetAccessRecordingFor(elmtId);
      Row.create();
      Row.width('100%');
      Row.height(TITLE_ROW_HEIGHT);
      Row.justifyContent(FlexAlign.Start);
      Row.alignItems(VerticalAlign.Center);
      Row.padding({ top: 6, bottom: 6, left: 8, right: 8 });
      Row.clip(true);
      if (!isInitialRender) {
        Row.pop();
      }
      ViewStackProcessor.StopGetAccessRecording();
    });
    this.observeComponentCreation((elmtId, isInitialRender) => {
      ViewStackProcessor.StartGetAccessRecordingFor(elmtId);
      Image.create(this.pixelMap);
      Image.id('enhanceAppIcon');
      Image.height(TITLE_ICON_SIZE);
      Image.width(TITLE_ICON_SIZE);
      Image.interpolation(ImageInterpolation.Medium);
      Image.focusable(false);
      Image.margin({ left: TITLE_ELEMENT_MARGIN_HORIZONTAL, right: TITLE_ELEMENT_MARGIN_HORIZONTAL });
      Image.opacity(this.iconOpacity);
      Image.draggable(false);
      if (!isInitialRender) {
        Image.pop();
      }
      ViewStackProcessor.StopGetAccessRecording();
    });
    this.observeComponentCreation((elmtId, isInitialRender) => {
      ViewStackProcessor.StartGetAccessRecordingFor(elmtId);
      Text.create(this.appTitle ? this.appTitle : this.appLabel);
      Image.id('enhanceAppLabel');
      Text.maxLines(1);
      Text.fontSize(TITLE_TEXT_FONT_SIZE);
      Text.fontColor(this.textColor);
      Text.fontWeight(TITLE_TEXT_FONT_WEIGHT);
      Text.textOverflow({ overflow: TextOverflow.Ellipsis });
      Text.textAlign(TextAlign.Start);
      Text.layoutWeight(1.0);
      Text.opacity(this.iconOpacity);
      Text.minFontScale(0.85);
      Text.maxFontScale(1.45);
      if (!isInitialRender) {
        Text.pop();
      }
      ViewStackProcessor.StopGetAccessRecording();
    });
    Text.pop();
    Row.pop();
  }
  rerender() {
    this.updateDirtyElements();
  }
}
ViewStackProcessor.StartGetAccessRecordingFor(ViewStackProcessor.AllocateNewElmetIdForNextComponent());
loadCustomTitleBar(new Index(undefined, {}));
ViewStackProcessor.StopGetAccessRecording();

"use strict";
if (!("finalizeConstruction" in ViewPU.prototype)) {
    Reflect.set(ViewPU.prototype, "finalizeConstruction", () => { });
}
const j = '20vp';
const m = '28vp';
const o = '12vp';
const t = '8vp';
const u = '-8vp';
const a1 = '-8vp';
const b1 = '40vp';
const c1 = '40vp';
const d1 = '24vp';
const e1 = '8vp';
const f1 = '12vp';
const g1 = '10vp';
const h1 = '16fp';
const i1 = 1000;
const j1 = 2000;
const l1 = 1000;
const m1 = 'arkui_custom_max_click';
const n1 = 'arkui_custom_min_click';
const o1 = 'arkui_custom_close_click';
const q1 = 'arkui_custom_left_split_click';
const s1 = 'arkui_custom_right_split_click';
const t1 = 'arkui_custom_button_point_light_anim';
const u1 = 'arkui_custom_button_rect_change';
const v1 = 'arkui_custom_menu_width_change';
const w1 = 'scb_waterfall_window_event';
const z1 = 'arkui_color_configuration';
const a2 = 'arkui_hide_split';
const b2 = 'arkui_maximize_visibility';
const c2 = 'arkui_minimize_visibility';
const d2 = 'arkui_close_visibility';
const e2 = 'arkui_close_status';
const f2 = 'arkui_maximize_is_recover';
const g2 = 'arkui_menu_width_change';
const h2 = 'arkui_button_size_change';
const i2 = 'arkui_button_spacing_change';
const j2 = 'arkui_color_mode_locked';
const l2 = 'arkui_button_right_offset_change';
const m2 = 'scb_split_primary_visibility';
const n2 = 'scb_split_secondary_visibility';
const o2 = 'scb_waterfall_visibility';
const q2 = 'scb_change_split_button';
const s2 = 'scb_split_button_left_right';
const t2 = 'scb_split_button_top_bottom';
const u2 = 'scb_split_button_top_screen';
const v2 = {
    bundleName: '',
    moduleName: '',
    params: [],
    id: 125829923,
    type: 20000
};
const w2 = {
    bundleName: '',
    moduleName: '',
    params: [],
    id: 125829925,
    type: 20000
};
const z2 = Color.Transparent;
const a3 = {
    bundleName: '',
    moduleName: '',
    params: [],
    id: 125830991,
    type: 10001
};
const b3 = {
    bundleName: '',
    moduleName: '',
    params: [],
    id: 125834289,
    type: 10001
};
const c3 = {
    bundleName: '',
    moduleName: '',
    params: [],
    id: 125830991,
    type: 10001
};
const d3 = Color.Transparent;
const e3 = {
    bundleName: '',
    moduleName: '',
    params: [],
    id: 125830991,
    type: 10001
};
const f3 = {
    bundleName: '',
    moduleName: '',
    params: [],
    id: 125830979,
    type: 10001
};
const g3 = {
    bundleName: '',
    moduleName: '',
    params: [],
    id: 125831057,
    type: 10001
};
const h3 = {
    bundleName: '',
    moduleName: '',
    params: [],
    id: 125831024,
    type: 10001
};
const i3 = {
    bundleName: '',
    moduleName: '',
    params: [],
    id: 125830991,
    type: 10001
};
const j3 = {
    bundleName: '',
    moduleName: '',
    params: [],
    id: 125830147,
    type: 20000
};
const l3 = {
    bundleName: '',
    moduleName: '',
    params: [],
    id: 125830148,
    type: 20000
};
const m3 = {
    bundleName: '',
    moduleName: '',
    params: [],
    id: 125834302,
    type: 20000
};
const n3 = {
    bundleName: '',
    moduleName: '',
    params: [],
    id: 125834303,
    type: 20000
};
const q3 = {
    bundleName: '',
    moduleName: '',
    params: [],
    id: 125830147,
    type: 20000
};
const r3 = {
    bundleName: '',
    moduleName: '',
    params: [],
    id: 125830148,
    type: 20000
};
const s3 = {
    bundleName: '',
    moduleName: '',
    params: [],
    id: 125834304,
    type: 20000
};
const t3 = {
    bundleName: '',
    moduleName: '',
    params: [],
    id: 125833961,
    type: 10003
};
const u3 = {
    bundleName: '',
    moduleName: '',
    params: [],
    id: 125833962,
    type: 10003
};
const v3 = {
    bundleName: '',
    moduleName: '',
    params: [],
    id: 125834297,
    type: 10003
};
const w3 = {
    bundleName: '',
    moduleName: '',
    params: [],
    id: 125834298,
    type: 10003
};
const x3 = {
    bundleName: '',
    moduleName: '',
    params: [],
    id: 125834299,
    type: 10003
};
const y3 = {
    bundleName: '',
    moduleName: '',
    params: [],
    id: 125834300,
    type: 10003
};
const e6 = {
    bundleName: '',
    moduleName: '',
    params: [],
    id: 125834301,
    type: 10003
};
class z3 {
    constructor(b6, c6) {
        this.c4 = '#000000';
        this.d4 = '#FFFFFF';
        this.d4 = c6;
        this.c4 = b6;
    }
}
const a4 = new Map([
    [a3, new z3('#182431', '#e5ffffff')],
    [b3, new z3('#26000000', '#40FFFFFF')],
    [c3, new z3('#182431', '#e5ffffff')],
    [e3, new z3('#182431', '#e5ffffff')],
    [f3, new z3('#FA2A2D', '#E64548')],
    [g3, new z3('#ffffff', '#ffffff')],
    [h3, new z3('#19182431', '#19ffffff')],
    [i3, new z3('#182431', '#e5ffffff')],
]);
class b4 extends ViewPU {
    constructor(parent, params, __localStorage, elmtId = -1, paramsLambda = undefined, extraInfo) {
        super(parent, __localStorage, elmtId, extraInfo);
        if (typeof paramsLambda === "function") {
            this.paramsGenerator_ = paramsLambda;
        }
        this.e4 = new ObservedPropertyObjectPU(v2, this, "maximizeResource");
        this.f4 = new ObservedPropertyObjectPU({
            bundleName: '',
            moduleName: '',
            params: [],
            id: 125829924,
            type: 20000
        }, this, "minimizeResource");
        this.g4 = new ObservedPropertyObjectPU({
            bundleName: '',
            moduleName: '',
            params: [],
            id: 125829917,
            type: 20000
        }, this, "closeResource");
        this.h4 = new ObservedPropertyObjectPU(j3, this, "menuSplitPrimaryResource");
        this.i4 = new ObservedPropertyObjectPU(l3, this, "menuSplitSecondaryResource");
        this.j4 = new ObservedPropertyObjectPU(s3, this, "waterfallResource");
        this.l4 = new ObservedPropertyObjectPU(z2, this, "maximizeBackgroundColor");
        this.m4 = new ObservedPropertyObjectPU(z2, this, "minimizeBackgroundColor");
        this.n4 = new ObservedPropertyObjectPU(z2, this, "closeBackgroundColor");
        this.o4 = new ObservedPropertyObjectPU(this.getResourceColor(a3), this, "maximizeFillColor");
        this.q4 = new ObservedPropertyObjectPU(this.getResourceColor(a3), this, "minimizeFillColor");
        this.r4 = new ObservedPropertyObjectPU(this.getResourceColor(a3), this, "closeFillColor");
        this.s4 = new ObservedPropertySimplePU(1.0, this, "maximizeScale");
        this.t4 = new ObservedPropertySimplePU(1.0, this, "minimizeScale");
        this.u4 = new ObservedPropertySimplePU(1.0, this, "closeScale");
        this.v4 = new ObservedPropertySimplePU(Visibility.Visible, this, "rowVisibility");
        this.w4 = new ObservedPropertySimplePU(Visibility.Visible, this, "maximizeVisibility");
        this.x4 = new ObservedPropertySimplePU(Visibility.Visible, this, "minimizeVisibility");
        this.y4 = new ObservedPropertySimplePU(Visibility.Visible, this, "closeVisibility");
        this.z4 = new ObservedPropertySimplePU(Visibility.Visible, this, "splitPrimaryVisibility");
        this.a5 = new ObservedPropertySimplePU(Visibility.Visible, this, "splitSecondaryVisibility");
        this.b5 = new ObservedPropertySimplePU(Visibility.Hidden, this, "waterfallVisibility");
        this.c5 = new ObservedPropertySimplePU(true, this, "closeStatus");
        this.d5 = new ObservedPropertySimplePU(false, this, "isShowMenu");
        this.e5 = new ObservedPropertyObjectPU(t3, this, "splitPrimaryTitle");
        this.f5 = new ObservedPropertyObjectPU(u3, this, "splitSecondaryTitle");
        this.g5 = new ObservedPropertyObjectPU(e6, this, "waterfallTitle");
        this.h5 = new ObservedPropertyObjectPU(this.getResourceColor(i3), this, "splitFillColor");
        this.i5 = new ObservedPropertyObjectPU(Color.Transparent, this, "leftSplitBackgroundColor");
        this.j5 = new ObservedPropertyObjectPU(Color.Transparent, this, "rightSplitBackgroundColor");
        this.k5 = new ObservedPropertyObjectPU(Color.Transparent, this, "waterfallBackgroundColor");
        this.l5 = new ObservedPropertySimplePU(1.0, this, "rowOpacity");
        this.m5 = new ObservedPropertySimplePU('224vp', this, "menuWidth");
        this.n5 = new ObservedPropertySimplePU(12, this, "buttonSpacing");
        this.o5 = new ObservedPropertySimplePU(28, this, "buttonSize");
        this.p5 = new ObservedPropertySimplePU(20, this, "buttonRightOffset");
        this.colorConfigurationLocked = false;
        this.isFocused = true;
        this.isDark = false;
        this.isHoverShowMenu = false;
        this.showMenuTimeoutId = -1;
        this.menuDisappearTimeoutId = -1;
        this.hideSplit = false;
        this.setInitiallyProvidedValue(params);
        this.finalizeConstruction();
    }
    setInitiallyProvidedValue(params) {
        if (params.maximizeResource !== undefined) {
            this.maximizeResource = params.maximizeResource;
        }
        if (params.minimizeResource !== undefined) {
            this.minimizeResource = params.minimizeResource;
        }
        if (params.closeResource !== undefined) {
            this.closeResource = params.closeResource;
        }
        if (params.menuSplitPrimaryResource !== undefined) {
            this.menuSplitPrimaryResource = params.menuSplitPrimaryResource;
        }
        if (params.menuSplitSecondaryResource !== undefined) {
            this.menuSplitSecondaryResource = params.menuSplitSecondaryResource;
        }
        if (params.waterfallResource !== undefined) {
            this.waterfallResource = params.waterfallResource;
        }
        if (params.maximizeBackgroundColor !== undefined) {
            this.maximizeBackgroundColor = params.maximizeBackgroundColor;
        }
        if (params.minimizeBackgroundColor !== undefined) {
            this.minimizeBackgroundColor = params.minimizeBackgroundColor;
        }
        if (params.closeBackgroundColor !== undefined) {
            this.closeBackgroundColor = params.closeBackgroundColor;
        }
        if (params.maximizeFillColor !== undefined) {
            this.maximizeFillColor = params.maximizeFillColor;
        }
        if (params.minimizeFillColor !== undefined) {
            this.minimizeFillColor = params.minimizeFillColor;
        }
        if (params.closeFillColor !== undefined) {
            this.closeFillColor = params.closeFillColor;
        }
        if (params.maximizeScale !== undefined) {
            this.maximizeScale = params.maximizeScale;
        }
        if (params.minimizeScale !== undefined) {
            this.minimizeScale = params.minimizeScale;
        }
        if (params.closeScale !== undefined) {
            this.closeScale = params.closeScale;
        }
        if (params.rowVisibility !== undefined) {
            this.rowVisibility = params.rowVisibility;
        }
        if (params.maximizeVisibility !== undefined) {
            this.maximizeVisibility = params.maximizeVisibility;
        }
        if (params.minimizeVisibility !== undefined) {
            this.minimizeVisibility = params.minimizeVisibility;
        }
        if (params.closeVisibility !== undefined) {
            this.closeVisibility = params.closeVisibility;
        }
        if (params.splitPrimaryVisibility !== undefined) {
            this.splitPrimaryVisibility = params.splitPrimaryVisibility;
        }
        if (params.splitSecondaryVisibility !== undefined) {
            this.splitSecondaryVisibility = params.splitSecondaryVisibility;
        }
        if (params.waterfallVisibility !== undefined) {
            this.waterfallVisibility = params.waterfallVisibility;
        }
        if (params.closeStatus !== undefined) {
            this.closeStatus = params.closeStatus;
        }
        if (params.isShowMenu !== undefined) {
            this.isShowMenu = params.isShowMenu;
        }
        if (params.splitPrimaryTitle !== undefined) {
            this.splitPrimaryTitle = params.splitPrimaryTitle;
        }
        if (params.splitSecondaryTitle !== undefined) {
            this.splitSecondaryTitle = params.splitSecondaryTitle;
        }
        if (params.waterfallTitle !== undefined) {
            this.waterfallTitle = params.waterfallTitle;
        }
        if (params.splitFillColor !== undefined) {
            this.splitFillColor = params.splitFillColor;
        }
        if (params.leftSplitBackgroundColor !== undefined) {
            this.leftSplitBackgroundColor = params.leftSplitBackgroundColor;
        }
        if (params.rightSplitBackgroundColor !== undefined) {
            this.rightSplitBackgroundColor = params.rightSplitBackgroundColor;
        }
        if (params.waterfallBackgroundColor !== undefined) {
            this.waterfallBackgroundColor = params.waterfallBackgroundColor;
        }
        if (params.rowOpacity !== undefined) {
            this.rowOpacity = params.rowOpacity;
        }
        if (params.menuWidth !== undefined) {
            this.menuWidth = params.menuWidth;
        }
        if (params.buttonSpacing !== undefined) {
            this.buttonSpacing = params.buttonSpacing;
        }
        if (params.buttonSize !== undefined) {
            this.buttonSize = params.buttonSize;
        }
        if (params.buttonRightOffset !== undefined) {
            this.buttonRightOffset = params.buttonRightOffset;
        }
        if (params.colorConfigurationLocked !== undefined) {
            this.colorConfigurationLocked = params.colorConfigurationLocked;
        }
        if (params.isFocused !== undefined) {
            this.isFocused = params.isFocused;
        }
        if (params.isDark !== undefined) {
            this.isDark = params.isDark;
        }
        if (params.isHoverShowMenu !== undefined) {
            this.isHoverShowMenu = params.isHoverShowMenu;
        }
        if (params.showMenuTimeoutId !== undefined) {
            this.showMenuTimeoutId = params.showMenuTimeoutId;
        }
        if (params.menuDisappearTimeoutId !== undefined) {
            this.menuDisappearTimeoutId = params.menuDisappearTimeoutId;
        }
        if (params.hideSplit !== undefined) {
            this.hideSplit = params.hideSplit;
        }
    }
    updateStateVars(params) {
    }
    purgeVariableDependenciesOnElmtId(rmElmtId) {
        this.e4.purgeDependencyOnElmtId(rmElmtId);
        this.f4.purgeDependencyOnElmtId(rmElmtId);
        this.g4.purgeDependencyOnElmtId(rmElmtId);
        this.h4.purgeDependencyOnElmtId(rmElmtId);
        this.i4.purgeDependencyOnElmtId(rmElmtId);
        this.j4.purgeDependencyOnElmtId(rmElmtId);
        this.l4.purgeDependencyOnElmtId(rmElmtId);
        this.m4.purgeDependencyOnElmtId(rmElmtId);
        this.n4.purgeDependencyOnElmtId(rmElmtId);
        this.o4.purgeDependencyOnElmtId(rmElmtId);
        this.q4.purgeDependencyOnElmtId(rmElmtId);
        this.r4.purgeDependencyOnElmtId(rmElmtId);
        this.s4.purgeDependencyOnElmtId(rmElmtId);
        this.t4.purgeDependencyOnElmtId(rmElmtId);
        this.u4.purgeDependencyOnElmtId(rmElmtId);
        this.v4.purgeDependencyOnElmtId(rmElmtId);
        this.w4.purgeDependencyOnElmtId(rmElmtId);
        this.x4.purgeDependencyOnElmtId(rmElmtId);
        this.y4.purgeDependencyOnElmtId(rmElmtId);
        this.z4.purgeDependencyOnElmtId(rmElmtId);
        this.a5.purgeDependencyOnElmtId(rmElmtId);
        this.b5.purgeDependencyOnElmtId(rmElmtId);
        this.c5.purgeDependencyOnElmtId(rmElmtId);
        this.d5.purgeDependencyOnElmtId(rmElmtId);
        this.e5.purgeDependencyOnElmtId(rmElmtId);
        this.f5.purgeDependencyOnElmtId(rmElmtId);
        this.g5.purgeDependencyOnElmtId(rmElmtId);
        this.h5.purgeDependencyOnElmtId(rmElmtId);
        this.i5.purgeDependencyOnElmtId(rmElmtId);
        this.j5.purgeDependencyOnElmtId(rmElmtId);
        this.k5.purgeDependencyOnElmtId(rmElmtId);
        this.l5.purgeDependencyOnElmtId(rmElmtId);
        this.m5.purgeDependencyOnElmtId(rmElmtId);
        this.n5.purgeDependencyOnElmtId(rmElmtId);
        this.o5.purgeDependencyOnElmtId(rmElmtId);
        this.p5.purgeDependencyOnElmtId(rmElmtId);
    }
    aboutToBeDeleted() {
        this.e4.aboutToBeDeleted();
        this.f4.aboutToBeDeleted();
        this.g4.aboutToBeDeleted();
        this.h4.aboutToBeDeleted();
        this.i4.aboutToBeDeleted();
        this.j4.aboutToBeDeleted();
        this.l4.aboutToBeDeleted();
        this.m4.aboutToBeDeleted();
        this.n4.aboutToBeDeleted();
        this.o4.aboutToBeDeleted();
        this.q4.aboutToBeDeleted();
        this.r4.aboutToBeDeleted();
        this.s4.aboutToBeDeleted();
        this.t4.aboutToBeDeleted();
        this.u4.aboutToBeDeleted();
        this.v4.aboutToBeDeleted();
        this.w4.aboutToBeDeleted();
        this.x4.aboutToBeDeleted();
        this.y4.aboutToBeDeleted();
        this.z4.aboutToBeDeleted();
        this.a5.aboutToBeDeleted();
        this.b5.aboutToBeDeleted();
        this.c5.aboutToBeDeleted();
        this.d5.aboutToBeDeleted();
        this.e5.aboutToBeDeleted();
        this.f5.aboutToBeDeleted();
        this.g5.aboutToBeDeleted();
        this.h5.aboutToBeDeleted();
        this.i5.aboutToBeDeleted();
        this.j5.aboutToBeDeleted();
        this.k5.aboutToBeDeleted();
        this.l5.aboutToBeDeleted();
        this.m5.aboutToBeDeleted();
        this.n5.aboutToBeDeleted();
        this.o5.aboutToBeDeleted();
        this.p5.aboutToBeDeleted();
        SubscriberManager.Get().delete(this.id__());
        this.aboutToBeDeletedInternal();
    }
    get maximizeResource() {
        return this.e4.get();
    }
    set maximizeResource(newValue) {
        this.e4.set(newValue);
    }
    get minimizeResource() {
        return this.f4.get();
    }
    set minimizeResource(newValue) {
        this.f4.set(newValue);
    }
    get closeResource() {
        return this.g4.get();
    }
    set closeResource(newValue) {
        this.g4.set(newValue);
    }
    get menuSplitPrimaryResource() {
        return this.h4.get();
    }
    set menuSplitPrimaryResource(newValue) {
        this.h4.set(newValue);
    }
    get menuSplitSecondaryResource() {
        return this.i4.get();
    }
    set menuSplitSecondaryResource(newValue) {
        this.i4.set(newValue);
    }
    get waterfallResource() {
        return this.j4.get();
    }
    set waterfallResource(newValue) {
        this.j4.set(newValue);
    }
    get maximizeBackgroundColor() {
        return this.l4.get();
    }
    set maximizeBackgroundColor(newValue) {
        this.l4.set(newValue);
    }
    get minimizeBackgroundColor() {
        return this.m4.get();
    }
    set minimizeBackgroundColor(newValue) {
        this.m4.set(newValue);
    }
    get closeBackgroundColor() {
        return this.n4.get();
    }
    set closeBackgroundColor(newValue) {
        this.n4.set(newValue);
    }
    get maximizeFillColor() {
        return this.o4.get();
    }
    set maximizeFillColor(newValue) {
        this.o4.set(newValue);
    }
    get minimizeFillColor() {
        return this.q4.get();
    }
    set minimizeFillColor(newValue) {
        this.q4.set(newValue);
    }
    get closeFillColor() {
        return this.r4.get();
    }
    set closeFillColor(newValue) {
        this.r4.set(newValue);
    }
    get maximizeScale() {
        return this.s4.get();
    }
    set maximizeScale(newValue) {
        this.s4.set(newValue);
    }
    get minimizeScale() {
        return this.t4.get();
    }
    set minimizeScale(newValue) {
        this.t4.set(newValue);
    }
    get closeScale() {
        return this.u4.get();
    }
    set closeScale(newValue) {
        this.u4.set(newValue);
    }
    get rowVisibility() {
        return this.v4.get();
    }
    set rowVisibility(newValue) {
        this.v4.set(newValue);
    }
    get maximizeVisibility() {
        return this.w4.get();
    }
    set maximizeVisibility(newValue) {
        this.w4.set(newValue);
    }
    get minimizeVisibility() {
        return this.x4.get();
    }
    set minimizeVisibility(newValue) {
        this.x4.set(newValue);
    }
    get closeVisibility() {
        return this.y4.get();
    }
    set closeVisibility(newValue) {
        this.y4.set(newValue);
    }
    get splitPrimaryVisibility() {
        return this.z4.get();
    }
    set splitPrimaryVisibility(newValue) {
        this.z4.set(newValue);
    }
    get splitSecondaryVisibility() {
        return this.a5.get();
    }
    set splitSecondaryVisibility(newValue) {
        this.a5.set(newValue);
    }
    get waterfallVisibility() {
        return this.b5.get();
    }
    set waterfallVisibility(newValue) {
        this.b5.set(newValue);
    }
    get closeStatus() {
        return this.c5.get();
    }
    set closeStatus(newValue) {
        this.c5.set(newValue);
    }
    get isShowMenu() {
        return this.d5.get();
    }
    set isShowMenu(newValue) {
        this.d5.set(newValue);
    }
    get splitPrimaryTitle() {
        return this.e5.get();
    }
    set splitPrimaryTitle(newValue) {
        this.e5.set(newValue);
    }
    get splitSecondaryTitle() {
        return this.f5.get();
    }
    set splitSecondaryTitle(newValue) {
        this.f5.set(newValue);
    }
    get waterfallTitle() {
        return this.g5.get();
    }
    set waterfallTitle(newValue) {
        this.g5.set(newValue);
    }
    get splitFillColor() {
        return this.h5.get();
    }
    set splitFillColor(newValue) {
        this.h5.set(newValue);
    }
    get leftSplitBackgroundColor() {
        return this.i5.get();
    }
    set leftSplitBackgroundColor(newValue) {
        this.i5.set(newValue);
    }
    get rightSplitBackgroundColor() {
        return this.j5.get();
    }
    set rightSplitBackgroundColor(newValue) {
        this.j5.set(newValue);
    }
    get waterfallBackgroundColor() {
        return this.k5.get();
    }
    set waterfallBackgroundColor(newValue) {
        this.k5.set(newValue);
    }
    get rowOpacity() {
        return this.l5.get();
    }
    set rowOpacity(newValue) {
        this.l5.set(newValue);
    }
    get menuWidth() {
        return this.m5.get();
    }
    set menuWidth(newValue) {
        this.m5.set(newValue);
    }
    get buttonSpacing() {
        return this.n5.get();
    }
    set buttonSpacing(newValue) {
        this.n5.set(newValue);
    }
    get buttonSize() {
        return this.o5.get();
    }
    set buttonSize(newValue) {
        this.o5.set(newValue);
    }
    get buttonRightOffset() {
        return this.p5.get();
    }
    set buttonRightOffset(newValue) {
        this.p5.set(newValue);
    }
    onWindowFocused() {
        this.rowOpacity = 1.0;
        this.isFocused = true;
    }
    onWindowUnfocused() {
        this.rowOpacity = 0.4;
        this.isFocused = false;
    }
    parseBoolean(value) {
        if (value === 'true') {
            return true;
        }
        return false;
    }
    setCustomCallback(eventName, param) {
        if (eventName === z1) {
            this.onColorConfigurationUpdate(this.parseBoolean(param));
        }
        else if (eventName === a2) {
            this.setHideSplit(this.parseBoolean(param));
        }
        else if (eventName === b2) {
            this.setMaximizeVisibility(this.parseBoolean(param));
        }
        else if (eventName === c2) {
            this.setMinimizeVisibility(this.parseBoolean(param));
        }
        else if (eventName === d2) {
            this.setCloseVisibility(this.parseBoolean(param));
        }
        else if (eventName === m2) {
            this.setSplitPrimaryVisibility(this.parseBoolean(param));
        }
        else if (eventName === n2) {
            this.setSplitSecondaryVisibility(this.parseBoolean(param));
        }
        else if (eventName === o2) {
            this.setWaterfallVisibility(this.parseBoolean(param));
        }
        else if (eventName === e2) {
            this.setCloseStatus(this.parseBoolean(param));
        }
        else if (eventName === f2) {
            this.setMaximizeIsRecover(this.parseBoolean(param));
        }
        else if (eventName === g2) {
            this.setMenuWidth(param);
        }
        else if (eventName === i2) {
            this.setButtonSpacing(param);
        }
        else if (eventName === j2) {
            this.setColorModeLocked(param);
        }
        else if (eventName === l2) {
            this.setButtonRightOffset(param);
        }
        else if (eventName === h2) {
            this.setButtonButtonSize(param);
        }
        else if (eventName == q2) {
            this.onChangeSplitButton(param);
        }
    }
    setButtonSpacing(param) {
        this.buttonSpacing = parseInt(param);
    }
    setButtonButtonSize(param) {
        this.buttonSize = parseInt(param);
    }
    setButtonRightOffset(param) {
        this.buttonRightOffset = parseInt(param);
    }
    setColorModeLocked(param) {
        const colorMode = parseInt(param);
        if (colorMode === -1) {
            this.colorConfigurationLocked = false;
            return;
        }
        this.isDark = (colorMode === 0);
        this.colorConfigurationLocked = true;
        this.maximizeFillColor = this.getResourceColor(a3);
        this.minimizeFillColor = this.getResourceColor(a3);
        this.closeFillColor = this.getResourceColor(a3);
    }
    getResourceColor(resource) {
        if (this.colorConfigurationLocked && a4.has(resource)) {
            const a6 = a4.get(resource);
            if (a6) {
                return this.isDark ? a6.d4 : a6.c4;
            }
        }
        return resource;
    }
    onMaximizeButtonClick() {
        ContainerModal.callNative(m1);
        this.onCancelMenuTimer();
    }
    onMinimizeButtonClick() {
        ContainerModal.callNative(n1);
    }
    onCloseButtonClick() {
        ContainerModal.callNative(o1);
    }
    onMenuLeftSplitClick() {
        ContainerModal.callNative(q1);
    }
    onMenuRightSplitClick() {
        ContainerModal.callNative(s1);
    }
    addButtonPointLightAnim() {
        ContainerModal.callNative(t1);
    }
    onAreaChangeEvent(oldValue, newValue) {
        ContainerModal.callNative(u1);
    }
    onMenuWidthChange() {
        ContainerModal.callNative(v1, "125833961");
    }
    onContainerModalEvent(eventName, value) {
        ContainerModal.callNative(eventName, value);
    }
    setHideSplit(z5) {
        this.hideSplit = z5;
    }
    onColorConfigurationUpdate(y5) {
        if (this.colorConfigurationLocked) {
            return;
        }
        this.isDark = y5;
        this.maximizeBackgroundColor = z2;
        this.maximizeFillColor = a3;
        this.minimizeBackgroundColor = z2;
        this.minimizeFillColor = a3;
        this.closeBackgroundColor = z2;
        this.closeFillColor = a3;
    }
    setMaximizeVisibility(x5) {
        this.maximizeVisibility = x5 ? Visibility.None : Visibility.Visible;
    }
    setMinimizeVisibility(w5) {
        this.minimizeVisibility = w5 ? Visibility.None : Visibility.Visible;
    }
    setCloseVisibility(v5) {
        this.closeVisibility = v5 ? Visibility.None : Visibility.Visible;
    }
    setSplitPrimaryVisibility(u5) {
        this.splitPrimaryVisibility = u5 ? Visibility.None : Visibility.Visible;
    }
    setSplitSecondaryVisibility(t5) {
        this.splitSecondaryVisibility = t5 ? Visibility.None : Visibility.Visible;
    }
    setWaterfallVisibility(s5) {
        this.waterfallVisibility = s5 ? Visibility.None : Visibility.Visible;
    }
    setCloseStatus(isEnabled) {
        this.closeStatus = isEnabled;
    }
    setMaximizeIsRecover(r5) {
        if (r5) {
            this.maximizeResource = w2;
        }
        else {
            this.maximizeResource = v2;
        }
    }
    setMenuWidth(width) {
        this.menuWidth = (80 + parseInt(width)) + 'vp';
    }
    setRowVisibility() {
        if (this.maximizeVisibility === Visibility.None && this.minimizeVisibility === Visibility.None &&
            this.closeVisibility === Visibility.None) {
            this.rowVisibility = Visibility.None;
        }
        else {
            this.rowVisibility = Visibility.Visible;
        }
    }
    onHoverMaximizeButton(isHover) {
        if (isHover) {
            this.maximizeBackgroundColor = this.getResourceColor(b3);
            this.maximizeFillColor = this.getResourceColor(c3);
        }
        else {
            this.maximizeBackgroundColor = z2;
            this.maximizeFillColor = this.getResourceColor(a3);
        }
    }
    onHoverMinimizeButton(isHover) {
        if (isHover) {
            this.minimizeBackgroundColor = this.getResourceColor(b3);
            this.minimizeFillColor = this.getResourceColor(c3);
        }
        else {
            this.minimizeBackgroundColor = z2;
            this.minimizeFillColor = this.getResourceColor(c3);
        }
    }
    onHoverCloseButton(isHover) {
        if (isHover) {
            this.closeBackgroundColor = this.getResourceColor(f3);
            this.closeFillColor = this.getResourceColor(g3);
        }
        else {
            this.closeBackgroundColor = d3;
            this.closeFillColor = this.getResourceColor(e3);
        }
    }
    onShowMenuWithTimer() {
        if (!this.hideSplit && this.isFocused) {
            this.showMenuTimeoutId = setTimeout(() => {
                this.isShowMenu = true;
                this.menuDisappearTimer(j1);
            }, i1);
        }
    }
    onCancelMenuTimer() {
        if (this.showMenuTimeoutId !== -1) {
            clearTimeout(this.showMenuTimeoutId);
        }
    }
    onChangeSplitButton(buttonType) {
        if (buttonType === s2) {
            this.menuSplitPrimaryResource = j3;
            this.menuSplitSecondaryResource = l3;
            this.splitPrimaryTitle = t3;
            this.splitSecondaryTitle = u3;
        }
        else if (buttonType === t2) {
            this.menuSplitPrimaryResource = m3;
            this.menuSplitSecondaryResource = n3;
            this.splitPrimaryTitle = v3;
            this.splitSecondaryTitle = w3;
        }
        else if (buttonType === u2) {
            this.menuSplitPrimaryResource = q3;
            this.menuSplitSecondaryResource = r3;
            this.splitPrimaryTitle = x3;
            this.splitSecondaryTitle = y3;
        }
    }
    aboutToAppear() {
    }
    MenuBuilder(parent = null) {
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            Column.create();
            Column.width(this.menuWidth);
            Column.onHover((isHover, event) => {
                if (isHover) {
                    this.cancelMenuDisappearTimer();
                }
                else {
                    this.menuDisappearTimer(l1);
                }
            });
        }, Column);
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            Row.create();
            Row.borderRadius('4vp');
            Row.width('100%');
            Row.backgroundColor(ObservedObject.GetRawObject(this.leftSplitBackgroundColor));
            Row.visibility(this.splitPrimaryVisibility);
            Row.margin({
                top: '0vp',
                bottom: '2vp',
                left: '4vp',
                right: '4vp'
            });
            Row.justifyContent(FlexAlign.Start);
            Row.onClick(() => {
                this.onMenuLeftSplitClick();
            });
            Row.onHover((isHover, event) => {
                if (isHover) {
                    this.leftSplitBackgroundColor = this.getResourceColor(h3);
                }
                else {
                    this.leftSplitBackgroundColor = Color.Transparent;
                }
            });
        }, Row);
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            Image.create(this.menuSplitPrimaryResource);
            Image.width(d1);
            Image.height(d1);
            Image.fillColor(ObservedObject.GetRawObject(this.splitFillColor));
            Image.margin({
                top: e1,
                bottom: e1,
                left: f1,
                right: f1
            });
        }, Image);
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            Text.create(this.splitPrimaryTitle);
            Text.fontSize(h1);
            Text.textAlign(TextAlign.Start);
            Text.maxLines(1);
            Text.margin({ top: g1, bottom: g1, right: f1 });
        }, Text);
        Text.pop();
        Row.pop();
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            Row.create();
            Row.borderRadius('4vp');
            Row.width('100%');
            Row.backgroundColor(ObservedObject.GetRawObject(this.rightSplitBackgroundColor));
            Row.visibility(this.splitSecondaryVisibility);
            Row.margin({
                top: '2vp',
                bottom: '0vp',
                left: '4vp',
                right: '4vp'
            });
            Row.justifyContent(FlexAlign.Start);
            Row.onClick(() => {
                this.onMenuRightSplitClick();
            });
            Row.onHover((isHover, event) => {
                if (isHover) {
                    this.rightSplitBackgroundColor = this.getResourceColor(h3);
                }
                else {
                    this.rightSplitBackgroundColor = Color.Transparent;
                }
            });
        }, Row);
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            Image.create(this.menuSplitSecondaryResource);
            Image.width(d1);
            Image.height(d1);
            Image.fillColor(ObservedObject.GetRawObject(this.splitFillColor));
            Image.margin({
                top: e1,
                bottom: e1,
                left: f1,
                right: f1
            });
        }, Image);
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            Text.create(this.splitSecondaryTitle);
            Text.fontSize(h1);
            Text.textAlign(TextAlign.Start);
            Text.maxLines(1);
            Text.margin({ top: g1, bottom: g1, right: f1 });
        }, Text);
        Text.pop();
        Row.pop();
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            Row.create();
            Row.borderRadius('4vp');
            Row.width('100%');
            Row.backgroundColor(ObservedObject.GetRawObject(this.waterfallBackgroundColor));
            Row.visibility(this.waterfallVisibility);
            Row.margin({
                top: '2vp',
                bottom: '0vp',
                left: '4vp',
                right: '4vp'
            });
            Row.justifyContent(FlexAlign.Start);
            Row.onClick(() => {
                this.onContainerModalEvent(w1, "");
            });
            Row.onHover((isHover, event) => {
                if (isHover) {
                    this.waterfallBackgroundColor = this.getResourceColor(h3);
                }
                else {
                    this.waterfallBackgroundColor = Color.Transparent;
                }
            });
        }, Row);
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            Image.create(this.waterfallResource);
            Image.width(d1);
            Image.height(d1);
            Image.fillColor(ObservedObject.GetRawObject(this.splitFillColor));
            Image.margin({
                top: e1,
                bottom: e1,
                left: f1,
                right: f1
            });
        }, Image);
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            Text.create(this.waterfallTitle);
            Text.fontSize(h1);
            Text.textAlign(TextAlign.Start);
            Text.maxLines(1);
            Text.margin({ top: g1, bottom: g1, right: f1 });
        }, Text);
        Text.pop();
        Row.pop();
        Column.pop();
    }
    menuDisappearTimer(x4) {
        this.cancelMenuDisappearTimer();
        this.menuDisappearTimeoutId = setTimeout(() => {
            this.isShowMenu = false;
        }, x4);
    }
    cancelMenuDisappearTimer() {
        if (this.menuDisappearTimeoutId !== -1) {
            clearTimeout(this.menuDisappearTimeoutId);
        }
    }
    initialRender() {
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            Row.create();
            Row.justifyContent(FlexAlign.End);
            Row.visibility(this.rowVisibility);
            Row.height('100%');
            Row.width('100%');
            Row.opacity(this.rowOpacity);
            Row.hitTestBehavior(HitTestMode.Transparent);
            Row.onAppear(() => {
                this.addButtonPointLightAnim();
            });
        }, Row);
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            Row.create();
            Row.id('containerModalButtonRowId');
            Row.height('100%');
            Row.padding({ left: o, right: this.buttonRightOffset + 'vp' });
            Row.onAreaChange((oldValue, newValue) => {
                this.onAreaChangeEvent(oldValue, newValue);
            });
        }, Row);
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            Button.createWithChild();
            Button.id('EnhanceMaximizeBtn');
            Button.backgroundColor(ObservedObject.GetRawObject(this.maximizeBackgroundColor));
            Button.width(this.buttonSize + 'vp');
            Button.height(this.buttonSize + 'vp');
            Button.type(ButtonType.Normal);
            Button.borderRadius('4vp');
            Button.margin({ right: this.buttonSpacing + 'vp' });
            Button.responseRegion({
                x: u,
                y: a1,
                width: b1,
                height: c1
            });
            Button.visibility(this.maximizeVisibility);
            Button.bindMenu(this.isShowMenu, { builder: this.MenuBuilder.bind(this) }, {
                placement: Placement.BottomRight, aboutToDisappear: () => {
                    this.isShowMenu = false;
                    this.cancelMenuDisappearTimer();
                }
            });
            Gesture.create(GesturePriority.Low);
            GestureGroup.create(GestureMode.Exclusive);
            LongPressGesture.create({ repeat: false });
            LongPressGesture.onAction(() => {
                this.onMenuWidthChange();
                this.isShowMenu = true;
            });
            LongPressGesture.pop();
            TapGesture.create();
            TapGesture.onAction(() => {
                this.onMaximizeButtonClick();
            });
            TapGesture.pop();
            GestureGroup.pop();
            Gesture.pop();
            Button.onHover((isHover, event) => {
                this.onHoverMaximizeButton(isHover);
                if (isHover) {
                    this.onMenuWidthChange();
                    this.onShowMenuWithTimer();
                }
                else {
                    this.onCancelMenuTimer();
                }
                this.getUIContext()?.animateTo({ duration: 0 }, () => {
                    if (isHover) {
                        this.maximizeScale = 1.1;
                    }
                    else {
                        this.maximizeScale = 1.0;
                    }
                });
            });
        }, Button);
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            Image.create(this.maximizeResource);
            Image.width(j);
            Image.height(j);
            Image.fillColor(ObservedObject.GetRawObject(this.maximizeFillColor));
            Image.draggable(false);
            Image.interpolation(ImageInterpolation.High);
            Image.scale({ x: this.maximizeScale, y: this.maximizeScale });
        }, Image);
        Button.pop();
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            Button.createWithChild();
            Button.id('EnhanceMinimizeBtn');
            Button.backgroundColor(ObservedObject.GetRawObject(this.minimizeBackgroundColor));
            Button.width(this.buttonSize + 'vp');
            Button.height(this.buttonSize + 'vp');
            Button.type(ButtonType.Normal);
            Button.borderRadius('4vp');
            Button.margin({ right: this.buttonSpacing + 'vp' });
            Button.responseRegion({
                x: u,
                y: a1,
                width: b1,
                height: c1
            });
            Button.visibility(this.minimizeVisibility);
            Gesture.create(GesturePriority.Low);
            TapGesture.create();
            TapGesture.onAction(() => {
                this.onMinimizeButtonClick();
            });
            TapGesture.pop();
            Gesture.pop();
            Button.onHover((isHover, event) => {
                this.onHoverMinimizeButton(isHover);
                this.getUIContext()?.animateTo({ duration: 0 }, () => {
                    if (isHover) {
                        this.minimizeScale = 1.1;
                    }
                    else {
                        this.minimizeScale = 1.0;
                    }
                });
            });
        }, Button);
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            Image.create(this.minimizeResource);
            Image.width(j);
            Image.height(j);
            Image.fillColor(ObservedObject.GetRawObject(this.minimizeFillColor));
            Image.draggable(false);
            Image.interpolation(ImageInterpolation.High);
            Image.scale({ x: this.minimizeScale, y: this.minimizeScale });
        }, Image);
        Button.pop();
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            Button.createWithChild();
            Button.id('EnhanceCloseBtn');
            Button.backgroundColor(ObservedObject.GetRawObject(this.closeBackgroundColor));
            Button.width(this.buttonSize + 'vp');
            Button.height(this.buttonSize + 'vp');
            Button.type(ButtonType.Normal);
            Button.borderRadius('4vp');
            Button.responseRegion({
                x: u,
                y: a1,
                width: b1,
                height: c1
            });
            Button.visibility(this.closeVisibility);
            Gesture.create(GesturePriority.Low);
            TapGesture.create();
            TapGesture.onAction(() => {
                this.onCloseButtonClick();
            });
            TapGesture.pop();
            Gesture.pop();
            Button.onHover((isHover, event) => {
                this.onHoverCloseButton(isHover);
                this.getUIContext()?.animateTo({ duration: 0 }, () => {
                    if (isHover) {
                        this.closeScale = 1.1;
                    }
                    else {
                        this.closeScale = 1.0;
                    }
                });
            });
        }, Button);
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            Image.create(this.closeResource);
            Image.width(j);
            Image.height(j);
            Image.fillColor(ObservedObject.GetRawObject(this.closeFillColor));
            Image.draggable(false);
            Image.interpolation(ImageInterpolation.High);
            Image.scale({ x: this.closeScale, y: this.closeScale });
        }, Image);
        Button.pop();
        Row.pop();
        Row.pop();
    }
    rerender() {
        this.updateDirtyElements();
    }
    static getEntryName() {
        return "custombutton";
    }
}

ViewStackProcessor.StartGetAccessRecordingFor(ViewStackProcessor.AllocateNewElmetIdForNextComponent());
loadCustomTitleButton(new b4(undefined, {}));
ViewStackProcessor.StopGetAccessRecording();
