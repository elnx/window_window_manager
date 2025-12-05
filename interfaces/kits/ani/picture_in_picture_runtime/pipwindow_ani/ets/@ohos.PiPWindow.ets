/*
 * Copyright (c) 2025-2025 Huawei Device Co., Ltd.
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

// import type { AsyncCallback, Callback } from '@ohos.base';
// import { FrameNode } from '@ohos.arkui.node';
// import hilog from '@ohos.hilog';
import { BusinessError } from '@ohos.base';
import { XComponentController } from '@ohos.arkui.component';
import { LocalStorage } from '@ohos.arkui.stateManagement';
import { typeNode, NodeController } from '@ohos.arkui.node';
import common from '@ohos.app.ability.common';

export type CallbackVoid<T> = (data: T) => void;
export type CallbackState = (state: int) => void;
export type OnCallback = CallbackVoid<typeNode.XComponent> | CallbackState;

export namespace PiPWindow {
  static { loadLibrary('pipwindowani_kit.z') };
  console.info('[ani][ets]PiPWindow load pipwindowani_kit.z finish');

  export native function isPiPEnabled(): boolean;

  let nativeObj: long;
  export function setNativeObj(nativeObject: long): void {
    nativeObj = nativeObject;
  }
  
  export interface PiPController {
    startPiP(): Promise<void>;
    stopPiP(): Promise<void>;
  }
  
  export enum PiPTemplateType {
    VIDEO_PLAY,
    VIDEO_CALL,
    VIDEO_MEETING,
    VIDEO_LIVE,
  }

  export type PiPControlGroup = VideoPlayControlGroup | VideoCallControlGroup | VideoMeetingControlGroup | VideoLiveControlGroup;

  export enum VideoPlayControlGroup {
    VIDEO_PREVIOUS_NEXT = 101,
    FAST_FORWARD_BACKWARD = 102,
  }

  export enum VideoCallControlGroup {
    MICROPHONE_SWITCH = 201,
    HANG_UP_BUTTON = 202,
    CAMERA_SWITCH = 203,
    MUTE_SWITCH = 204,
  }

  export enum VideoMeetingControlGroup {
    HANG_UP_BUTTON = 301,
    CAMERA_SWITCH = 302,
    MUTE_SWITCH = 303,
    MICROPHONE_SWITCH = 304,
  }

  export enum VideoLiveControlGroup {
    VIDEO_PLAY_PAUSE = 401,
    MUTE_SWITCH = 402,
  }

  export interface PiPWindowSize {
    width: int,
    height: int,
    scale: int
  }

  export interface PiPConfiguration {
    context: common.BaseContext;
    componentController: XComponentController;
    navigationId?: string;
    templateType?: PiPTemplateType;
    contentWidth?: int;
    contentHeight?: int;
    controlGroups?: Array<PiPControlGroup>;
    customUIController?: NodeController;
    localStorage?: LocalStorage;
    defaultWindowSizeType?: int;
  }
  
  export native function createSync(nativeObj: long, config: PiPConfiguration, contentNode?: typeNode.XComponent): PiPController;

  function create(config: PiPConfiguration): Promise<PiPController> {
    return new Promise<PiPController>((resolve: (value: PiPController) => void, reject: (error: BusinessError) => void ) => {
        taskpool.execute((): PiPController => {
            return createSync(nativeObj, config, undefined);
        }).then((ret: NullishType) => {
            resolve(ret as PiPController);
        }).catch((err: NullishType) => {
            reject(err as BusinessError);
        });
    });
  }

  function create(config: PiPConfiguration, contentNode: typeNode.XComponent): Promise<PiPController> {
    return new Promise<PiPController>((resolve: (value: PiPController) => void, reject: (error: BusinessError) => void ) => {
        taskpool.execute((): PiPController => {
            return createSync(nativeObj, config, contentNode);
        }).then((ret: NullishType) => {
            resolve(ret as PiPController);
        }).catch((err: NullishType) => {
            reject(err as BusinessError);
        });
    });
  }

  export native function pipControllerFinalizerCallback(nativeObj: long): void;
  let pipControllerFinalizerRegister = new FinalizationRegistry<long>(pipControllerFinalizerCallback);
  export class PiPControllerInternal implements PiPController {
    private nativeObj: long;
    public setNativeObj(nativeObject: long): void {
      if (this.nativeObj) {
        pipControllerFinalizerRegister.unregister(this);
      }
      pipControllerFinalizerRegister.register(this, nativeObj, this);
      this.nativeObj = nativeObject;
    }

    public native startPiPNative(nativeObj: long): void;
    public native stopPiPNative(nativeObj: long): void;

    public startPiP(): Promise<void> {
        return new Promise<void>((resolve: (value: undefined) => void, reject: (error: BusinessError) => void): void => {
            taskpool.execute((): void => {
                this.startPiPNative(this.nativeObj);
            }).then((ret: NullishType) :void => {
                resolve(undefined);
            }).catch((err: NullishType) :void => {
                reject(err as BusinessError);
            });
        });
    }

    public stopPiP(): Promise<void> {
        return new Promise<void>((resolve: (value: undefined) => void, reject: (error: BusinessError) => void): void => {
            taskpool.execute((): void => {
                this.stopPiPNative(this.nativeObj);
            }).then((ret: NullishType) :void => {
                resolve(undefined);
            }).catch((err: NullishType) :void => {
                reject(err as BusinessError);
            });
        });
    }
  }  // class PiPControllerInternal
}  // namespace PiPWindow


export namespace PiPManager {
  static { loadLibrary('pipwindowani_kit.z') };
  console.info('[ani][ets]PiPManager load pipwindowani_kit.z finish');

  let nativeObj: long;
  export function setNativeObj(nativeObject: long): void {
    nativeObj = nativeObject;
  }

  export native function InitXComponentController(nativeObj: long, xComponentController: XComponentController): void;
  export native function GetCustomUIController(nativeObj: long): NodeController;
  export native function GetTypeNode(nativeObj: long): typeNode.XComponent;
  export native function RegisterCallback(nativeObj: long, type: string, callback: OnCallback): void;
  export native function UnregisterCallback(nativeObj: long, type: string): void;
  export native function SetTypeNodeEnabled(nativeObj: long): void;
  export native function SetPipNodeType(nativeObj: long, typeNode: typeNode.XComponent, markPip: boolean): void;

  export function initXComponentController(xComponentController: XComponentController): void {
    return InitXComponentController(nativeObj, xComponentController);
  }

  export function getCustomUIController(): NodeController {
    return GetCustomUIController(nativeObj);
  }

  export function getTypeNode(): typeNode.XComponent {
    return GetTypeNode(nativeObj);
  }

  export function setTypeNodeEnabled(): void {
    return SetTypeNodeEnabled(nativeObj);
  }

  export function setPipNodeType(typeNode: typeNode.XComponent, markPip: boolean): void {
    return SetPipNodeType(nativeObj, typeNode, markPip);
  }

  export function on(type: string, callback: OnCallback): void {
    return RegisterCallback(nativeObj, type, callback);
  }

  export function off(type: string): void {
    return UnregisterCallback(nativeObj, type);
  }
}  // namespace PiPManager