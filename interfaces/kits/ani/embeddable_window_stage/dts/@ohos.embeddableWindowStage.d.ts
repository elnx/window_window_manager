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

interface BusinessError<T = void> {
  code: number;
  message: string;
}
interface Callback<T> {
  (data: T): void;
}
interface AsyncCallback<T, E = void> {
  (err: BusinessError<E>, data: T): void;
}

declare interface EmbeddableWindowStage {

  on(type: string, callback: Callback<string>): number;
  off(type: string, callback: Callback<string>): number;

  loadContent(url:string): void;
  getMainWindow(asyncCallback: AsyncCallback<void>): number;

  getMainWindowSync(): number;
  createSubWindow(windowName: string, asyncCallback: AsyncCallback<void>): number;
  getSubWindow(asyncCallback: AsyncCallback<void>): number;
}

export default EmbeddableWindowStage;
