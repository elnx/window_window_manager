import window from '@ohos.window'

function main()
{
    let ws = window.CreateWindowStage(0);
    console.log(ws.loadContent("ohos.test"));
}
