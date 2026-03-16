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

const window = requireInternal('window');
const hilog = requireInternal('hilog');
const HILOG_DOMAIN = 0x04207;
const HILOG_TAG = 'WMSFocus';

@ObservedV2
class WindowFocusEnv implements IEnvironmentValue<boolean> {
  @Trace isFocused: boolean;
  #win: window.Window;

  #focusChangeCallback = (windowEventType: window.WindowEventType) => {
    this.isFocused = windowEventType == window.WindowEventType.WINDOW_ACTIVE;
  };

  constructor(context: UIContext) {
    try {
      this.#win = window.findWindow(context.getWindowName());
      this.#win.on('windowEvent', this.#focusChangeCallback);
    } catch (error) {
      hilog.error(HILOG_DOMAIN, HILOG_TAG, `[env] focus env constructor failed, ${error.message}`);
    }
  }
  
  get value(): boolean {
    return this.isFocused;
  }

  update() {}

  destroy(): void {
    try {
      this.#win.off('windowEvent', this.#focusChangeCallback);
    } catch (error) {
      hilog.error(HILOG_DOMAIN, HILOG_TAG, `[env] focus env destroy failed, ${error.message}`);
    }
  }
}

@ObservedV2
class WindowHighlightEnv implements IEnvironmentValue<boolean> {
  @Trace isHighLighted: boolean;
  #win: window.Window;

  #highlightChangeCallback = (isHighLighted: boolean) => {
    this.isHighLighted = isHighLighted;
  };

  constructor(context: UIContext) {
    try {
      this.#win = window.findWindow(context.getWindowName());
      this.isHighLighted = this.#win.isWindowHighlighted();
      this.#win.on('windowHighlightChange', this.#highlightChangeCallback);
    } catch (error) {
      hilog.error(HILOG_DOMAIN, HILOG_TAG, `[env] highlight env constructor failed, ${error.message}`);
    }
  }

  get value(): boolean {
    return this.isHighLighted;
  }

  update() {}

  destroy(): void {
    try {
      this.#win.off('windowHighlightChange', this.#highlightChangeCallback);
    } catch (error) {
      hilog.error(HILOG_DOMAIN, HILOG_TAG, `[env] highlight env destroy failed, ${error.message}`);
    }
  }
}

export default {
  WindowFocusEnv,
  WindowHighlightEnv
}
