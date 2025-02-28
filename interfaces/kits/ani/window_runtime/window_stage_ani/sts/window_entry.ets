import window from '@ohos.window'
import { BusinessError } from '@ohos.window'

loadLibrary("windowstageani_kit.z")

function main()
{
    let ws = window.CreateWindowStage(0);
    console.println("main");
    let callback = (err: BusinessError) => {
      if (err.code) {
        console.error(`Failed to load the content. Cause code: ${err.code}, message: ${err.message}`);
        return;
      }
      console.info('Succeeded in loading the content.');
    }
    ws.loadContent("ohos.test", callback);
    window.getWindowDecorHeight();
    window.setWindowBackgroundColorSync("0xFFFFFF");
    window.setImmersiveModeEnabledState(false);
    window.setWindowDecorVisible(false);
    window.setWindowDecorHeight(100);
    window.getWindowProperties();
    console.log(ws.loadContent("ohos.test ok"));
}

