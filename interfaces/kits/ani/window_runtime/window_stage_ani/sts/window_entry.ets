import window from '@ohos.window'

function main()
{
    new window.WindowStageInternal();
    let ws = window.CreateWindowStage(0);
    console.log(ws.loadContent("ohos.test"));
}

