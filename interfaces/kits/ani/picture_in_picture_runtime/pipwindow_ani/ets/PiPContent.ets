'use static'

/*
 * Copyright (c) 2026-2026 Huawei Device Co., Ltd.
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

// 【.*debug.*\n】 快速干掉注释，而且不留空行 // debug
import {Entry, Text, Column, Row, Component, Button, ClickEvent,
  Context, Builder, Stack, Color, XComponent, NodeContainer
} from '@ohos.arkui.component';
import { XComponentController, XComponentOptions } from 'arkui.component.xcomponent';
import { XComponentType } from 'arkui.component.enums';
import { State } from '@ohos.arkui.stateManagement';
import { FrameNode, NodeController } from '@ohos.arkui.node'
import { typeNode } from 'arkui.FrameNode';
import { UIContext } from '@ohos.arkui.UIContext';
import hilog from '@ohos.hilog';
import { PiPManager } from './@ohos.PiPWindow';

const DOMAIN = 0x420E;
const TAG: string = '[ANI][PiPContent]';
const ABOUT_TO_STOP = 3;

export type CallbackVoid<T> = (data: T) => void;
export type CallbackState = (state: int) => void;
export type OnCallback = CallbackVoid<typeNode.XComponent> | CallbackState;

export class XCNodeController extends NodeController {
  private mXComponent: typeNode.XComponent;
  private node: FrameNode | null = null;

  constructor(xComponent: typeNode.XComponent) {
    super();
    this.mXComponent = xComponent;
    hilog.info(DOMAIN, TAG, 'XCNodeController constructor end');  // debug
  }

  makeNode(uiContext: UIContext): FrameNode | null {
    hilog.info(DOMAIN, TAG, 'XCNodeController.makeNode start');  // debug
    this.node = new FrameNode(uiContext);
    this.node?.appendChild(this.mXComponent);
    hilog.info(DOMAIN, TAG, 'XCNodeController.makeNode end');  // debug
    return this.node;
  }

  replaceNode(newNode: typeNode.XComponent): void {
    hilog.info(DOMAIN, TAG, 'XCNodeController.replaceNode start');  // debug
    this.node?.removeChild(this.mXComponent);
    this.mXComponent = newNode;
    this.node?.appendChild(this.mXComponent);
    hilog.info(DOMAIN, TAG, 'XCNodeController.replaceNode end');  // debug
  }

  removeNode() {
    hilog.info(DOMAIN, TAG, 'XCNodeController.removeNode start');  // debug
    this.node?.removeChild(this.mXComponent);
    hilog.info(DOMAIN, TAG, 'XCNodeController.removeNode end');  // debug
  }
  aboutToDisappear() {
    hilog.info(DOMAIN, TAG, 'XCNodeController.aboutToDisappear start');  // debug
    this.node?.clearChildren();
    hilog.info(DOMAIN, TAG, 'XCNodeController.aboutToDisappear end');  // debug
  }
}

@Entry
@Component
struct PiPContent {
  private xComponentController: XComponentController = new XComponentController();
  private nodeController: NodeController | null | undefined = undefined;
  private mXCNodeController: XCNodeController | null = null;
  @State useNode: boolean = false;
  @State nodeChange: boolean = false;
  private xComponent: typeNode.XComponent | null | undefined = undefined;

  validateNode(node: typeNode.XComponent | null | undefined): boolean {
    hilog.info(DOMAIN, TAG, 'validateNode start');  // debug
    if (node === null || node === undefined) {
      hilog.info(DOMAIN, TAG, 'validateNode node is null or undefined');  // debug
      return false;
    }
    hilog.info(DOMAIN, TAG, 'validateNode second');  // debug
    let type: string | undefined = node?.getNodeType();
    hilog.info(DOMAIN, TAG, 'validateNode next');  // debug
    if (type !== 'XComponent') {
      hilog.error(DOMAIN, TAG, `node type mismatch: ${type}`);
      return false;
    }
    hilog.info(DOMAIN, TAG, 'validateNode end with true');  // debug
    return true;
  }

  UpdateNodeCallback(newNode: typeNode.XComponent):void {
    hilog.info(DOMAIN, TAG, 'runUpdateNodeCallback start');
    if (!this.validateNode(newNode)) {
      hilog.info(DOMAIN, TAG, 'runUpdateNodeCallback newnode is invalid');  // debug
      return;
    }
    if (this.useNode) {
      hilog.info(DOMAIN, TAG, 'runUpdateNodeCallback branch 1');  // debug
      PiPManager.setPipNodeType(this.xComponent!, false);
      hilog.info(DOMAIN, TAG, 'runUpdateNodeCallback setPipNodeType finish');  // debug
      this.updatePipNodeType(newNode);
      hilog.info(DOMAIN, TAG, 'runUpdateNodeCallback updatePipNodeType finish');  // debug
      this.mXCNodeController?.replaceNode(newNode);
      hilog.info(DOMAIN, TAG, 'runUpdateNodeCallback replaceNode finish');  // debug
      this.nodeChange = true;
    } else {
      hilog.info(DOMAIN, TAG, 'runUpdateNodeCallback branch 2');  // debug
      this.updatePipNodeType(newNode);
      hilog.info(DOMAIN, TAG, 'runUpdateNodeCallback updatePipNodeType finish');  // debug
      this.mXCNodeController = new XCNodeController(newNode);
      hilog.info(DOMAIN, TAG, 'runUpdateNodeCallback new XCNodeController finish');  // debug
      this.registerStateChangeListener();
      hilog.info(DOMAIN, TAG, 'runUpdateNodeCallback registerStateChangeListener finish');  // debug
      this.useNode = true;
    }
  }

  private registerUpdateNodeListener() {
    hilog.info(DOMAIN, TAG, 'registerUpdateNodeListener start');  // debug
    PiPManager.on('nodeUpdate', this.UpdateNodeCallback);
  }

  private updatePipNodeType(newNode: typeNode.XComponent) {
    hilog.info(DOMAIN, TAG, 'updatePipNodeType start');
    let parent: FrameNode | null = newNode.getParent();
    hilog.info(DOMAIN, TAG, 'updatePipNodeType newNode.getParent finish');  // debug
    if (parent === null || parent === undefined) {
      hilog.info(DOMAIN, TAG, 'updatePipNodeType parent is invalid');  // debug
      PiPManager.setPipNodeType(newNode, false);
    } else {
      hilog.info(DOMAIN, TAG, 'updatePipNodeType parent is ok');  // debug
      PiPManager.setPipNodeType(newNode, true);
      hilog.info(DOMAIN, TAG, 'updatePipNodeType setPipNodeType finish');  // debug
      parent?.removeChild(newNode);
      hilog.info(DOMAIN, TAG, 'updatePipNodeType removeChild finish');  // debug
    }
  }

  stateChangeCallback(state: int):void {
    hilog.info(DOMAIN, TAG, 'runStateChangeCallback start');  // debug
    if (state === ABOUT_TO_STOP) {
      hilog.info(DOMAIN, TAG, 'runStateChangeCallback removeNode start');  // debug
      this.mXCNodeController?.removeNode();
      hilog.info(DOMAIN, TAG, 'runStateChangeCallback removeNode end');  // debug
    }
  }

  private registerStateChangeListener() {
    hilog.info(DOMAIN, TAG, 'registerStateChangeListener start');  // debug
    PiPManager.on('stateChange', this.stateChangeCallback);
    hilog.info(DOMAIN, TAG, 'registerStateChangeListener end');  // debug
  }

  aboutToAppear(): void {
    try {
      hilog.info(DOMAIN, TAG, 'aboutToAppear start');
      this.nodeController = PiPManager.getCustomUIController();
      hilog.info(DOMAIN, TAG, 'aboutToAppear getCustomUIController finish');  // debug
      this.registerUpdateNodeListener();
      hilog.info(DOMAIN, TAG, 'aboutToAppear registerUpdateNodeListener finish');  // debug
      this.xComponent = PiPManager.getTypeNode();
      hilog.info(DOMAIN, TAG, 'aboutToAppear getTypeNode finish');  // debug
      if (!this.validateNode(this.xComponent)) {
        hilog.info(DOMAIN, TAG, 'aboutToAppear this.xComponent is invalid');  // debug
        return;
      }
      if (this.xComponent === null) {
        hilog.info(DOMAIN, TAG, 'aboutToAppear this.xComponent is null');  // debug
        return;
      }
      this.useNode = true;
      this.updatePipNodeType(this.xComponent!);
      hilog.info(DOMAIN, TAG, 'aboutToAppear updatePipNodeType finish');  // debug
      PiPManager.setTypeNodeEnabled();
      hilog.info(DOMAIN, TAG, 'aboutToAppear setTypeNodeEnabled finish');  // debug
      this.mXCNodeController = new XCNodeController(this.xComponent!);
      hilog.info(DOMAIN, TAG, 'aboutToAppear new XCNodeController finish');  // debug
      this.registerStateChangeListener();
      hilog.info(DOMAIN, TAG, 'aboutToAppear registerStateChangeListener finish');  // debug
    } catch (err) {
      hilog.error(DOMAIN, TAG, `aboutToAppear error, code:${err.code}, msg:${err.message}}`);
    }
  }

  aboutToDisappear(): void {
    hilog.info(DOMAIN, TAG, 'aboutToDisappear start');  // debug
    try {
      PiPManager.off('stateChange');
      hilog.info(DOMAIN, TAG, 'aboutToDisappear off stateChange  finish');  // debug
      PiPManager.off('nodeUpdate');
      hilog.info(DOMAIN, TAG, 'aboutToDisappear off nodeUpdate finish');  // debug
    } catch (err) {
      hilog.info(DOMAIN, TAG, 'aboutToDisappear failed');
    }
  }

  build() {
    Stack() {
      if (this.useNode || this.nodeChange) {
        this.buildNode();
      } else {
        this.buildXComponent();
      }
      if (this.nodeController !== null && this.nodeController !== undefined) {
        this.buildCustomUI();
      }
    }
    .size({ width: '100%', height: '100%' });
  }

  @Builder
  buildCustomUI() {
    hilog.info(DOMAIN, TAG, 'Builder buildCustomUI start');  // debug
    NodeContainer(this.nodeController!)
      .size({ width: '100%', height: '100%' });
  }

  @Builder
  buildXComponent() {
    hilog.info(DOMAIN, TAG, 'Builder buildXComponent start');  // debug
    XComponent({ type: XComponentType.SURFACE, controller: this.xComponentController } as XComponentOptions)
      .onLoad(() => {
        hilog.info(DOMAIN, TAG, 'Builder buildXComponent initXComponentController start');  // debug
        PiPManager.initXComponentController(this.xComponentController);
        hilog.info(DOMAIN, TAG, 'XComponent onLoad done');

      })
      .size({ width: '100%', height: '100%' })
      .backgroundColor(Color.Transparent);
  }

  @Builder
  buildNode() {
    hilog.info(DOMAIN, TAG, 'Builder buildNode start');  // debug
    NodeContainer(this.mXCNodeController!)
      .size({ width: '100%', height: '100%' })
  }
}