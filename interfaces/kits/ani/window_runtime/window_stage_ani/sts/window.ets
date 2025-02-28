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
export class BusinessError extends Error {
  code: number;
}

namespace window {

export class WindowStageInternal implements WindowStage {
    setNativeObj(nativeObj: long):void {
        this.nativeObj = nativeObj;
        console.println(nativeObj);
    }

    private nativeObj : long;

    public native loadContent(path: string): int;

    public loadContent(path: string, callback: (err: BusinessError) => void): void {
        console.println("loadContent");
        let ret = this.loadContent(path);
    }
    public loadContentByName(name: string, callback: (err: BusinessError) => void): void {
        let ret = this.loadContent(name);
    }

}

export interface WindowStage {
//    loadContent(path: string, storage: LocalStorage, callback: AsyncCallback): void;
//    loadContent(path: string, storage?: LocalStorage): Promise<void>;
    loadContent(path: string, callback: (err: BusinessError) => void): void;
//    loadContentByName(name: string, storage: LocalStorage, callback: AsyncCallback): void;
//    loadContentByName(name: string, storage?: LocalStorage): Promise<void>;
    loadContentByName(name: string, callback: (err: BusinessError) => void): void;
}

export native function CreateWindowStage(scene: long): WindowStageInternal;
export function CreateWindowStageApi(scene: long): WindowStage { return CreateWindowStage(scene); }
}

export default window;