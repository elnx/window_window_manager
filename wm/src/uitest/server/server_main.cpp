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

#include <chrono>
#include <unistd.h>
#include <memory>
#include <iostream>
#include <fstream>
#include <getopt.h>
#include <dirent.h>
#include <sys/stat.h>
#include <typeinfo>
#include <cstring>
#include <vector>
#include <functional>
#include <atomic>
#include <mutex>
#include <ctime>
#include <condition_variable>
#include <cmath>
#include <string>
#include <vector>
#include <cmath>
#include <fcntl.h>
#include "ipc_transactor.h"
#include "system_ui_controller.h"
#include "input_manager.h"
#include "i_input_event_consumer.h"
#include "pointer_event.h"
#include "ui_driver.h"
#include "ui_record.h"
#include "ui_input.h"
#include "ui_model.h"
#include "extension_executor.h"
#include "window_manager_hilog.h"
#include "oh_window.h"

using namespace std;
using namespace std::chrono;

namespace OHOS::uitest {
    const std::string HELP_MSG =
    "usage: uitest <command> [options]                                                                          \n"
    "help                                                                                    print help messages\n"
    "screenCap                                                                        capture the current screen\n"
    "  -p <savePath>                                                                      specifies the savePath\n"
    "dumpLayout                                                               get the current layout information\n"
    "  -p <savePath>                                                                      specifies the savePath\n"
    "  -i                                                                     not merge windows and filter nodes\n"
    "  -a                                                                                include font attributes\n"
    "  -b <bundleName>                                            specifies the bundleName of the target window.\n"
    "  -w <windowId>                                               specifies the window id of the target window.\n"
    "  -m <true/false>          whether merge windows, true means to merge, set it ture when not use this option\n"
    "start-daemon <token>                                                                 start the test process\n"
    "uiRecord                                                                            recording Ui Operations\n"
    "  record                                                    wirte location coordinates of events into files\n"
    "  read                                                                    print file content to the console\n"
    "uiInput                                                                     inject Ui simulation operations\n"
    "  help                                                                                  print uiInput usage\n"
    "  dircFling  <direction> [velocity] [stepLength]      direction ranges from 0,1,2,3 (left, right, up, down)\n"
    "  click/doubleClick/longClick <x> <y>                                       click on the target coordinates\n"
    "  swipe/drag <from_x> <from_y> <to_x> <to_y> [velocity]      velocity ranges from 200 to 40000, default 600\n"
    "  fling <from_x> <from_y> <to_x> <to_y> [velocity] [stepLength]   velocity ranges from 200 to 40000, default 600\n"
    "  keyEvent <keyID/Back/Home/Power>                                                          inject keyEvent\n"
    "  keyEvent <keyID_0> <keyID_1> [keyID_2]                                           keyID_2 default to None \n"
    "  inputText <x> <y> <text>                                         inputText at the target coordinate point\n"
    "  text <text>                                           input text at the location where is already focused\n"
    "--version                                                                        print current tool version\n";

    const std::string VERSION = "5.1.1.2";
    struct option g_longoptions[] = {
        {nullptr, required_argument, nullptr, 'p'},
        {nullptr, no_argument, nullptr, 'i'},
        {nullptr, no_argument, nullptr, 'a'},
        {nullptr, required_argument, nullptr, 'b'},
        {nullptr, required_argument, nullptr, 'w'},
        {nullptr, required_argument, nullptr, 'm'},
        {nullptr, 0, nullptr, 0}};
    /* *Print to the console of this shell process. */
    static inline void PrintToConsole(string_view message)
    {
        // std::cout << message << std::endl;
        TLOGE(WmsLogTag::DEFAULT, " %{public}s", message.data());
    }

    static int32_t GetParam(int32_t argc, char *argv[], string_view optstring, string_view usage,
        map<char, string> &params)
    {
        int opt;
        while ((opt = getopt_long(argc, argv, optstring.data(), g_longoptions, nullptr)) != -1) {
            switch (opt) {
                case '?':
                    PrintToConsole(usage);
                    return EXIT_FAILURE;
                case 'i':
                    params.insert(pair<char, string>(opt, "true"));
                    break;
                case 'a':
                    params.insert(pair<char, string>(opt, "true"));
                    break;
                case 'm':
                    if (strcmp(optarg, "true") && strcmp(optarg, "false")) {
                        PrintToConsole("Invalid params");
                        PrintToConsole(usage);
                        return EXIT_FAILURE;
                    }
                    params.insert(pair<char, string>(opt, optarg));
                    break;
                default:
                    params.insert(pair<char, string>(opt, optarg));
                    break;
            }
        }
        return EXIT_SUCCESS;
    }

    static void DumpLayoutImpl(const DumpOption &option, bool initController, ApiCallErr &err)
    {
        TLOGE(WmsLogTag::DEFAULT, "DumpLayoutImpl");
        ofstream fout;
        fout.open(option.savePath_, ios::out | ios::binary);
        if (!fout) {
            err = ApiCallErr(ERR_INVALID_INPUT, "Error path:" + string(option.savePath_) + strerror(errno));
            return;
        }
        if (initController) {
            UiDriver::RegisterController(make_unique<SysUiController>());
        }
        auto driver = UiDriver();
        auto data = nlohmann::json();
        driver.DumpUiHierarchy(data, option, err);
        if (err.code_ != NO_ERROR) {
            fout.close();
            return;
        }
        fout << data.dump(-1, ' ', false, nlohmann::detail::error_handler_t::replace);
        fout.close();
        return;
    }

    static int32_t DumpLayout(int32_t argc, char *argv[])
    {
        TLOGE(WmsLogTag::DEFAULT, "DumpLayout");
        TLOGE(WmsLogTag::DEFAULT, "DumpLayout %{public}s", argv[1]);
        DumpOption option;
        auto ts = to_string(GetCurrentMicroseconds());
        auto savePath = "/data/storage/el1/base/layout_" + ts + ".json";
        map<char, string> params;
        if (GetParam(argc, argv, "p:w:b:m:ia", HELP_MSG, params) == EXIT_FAILURE) {
            return EXIT_FAILURE;
        }
        auto iter = params.find('p');
        option.savePath_ = (iter != params.end()) ? iter->second : savePath;
        auto iter2 = params.find('w');
        option.windowId_ = (iter2 != params.end()) ? iter2->second : "";
        auto iter3 = params.find('b');
        option.bundleName_ = (iter3 != params.end()) ? iter3->second : "";
        option.listWindows_ = params.find('i') != params.end();
        option.addExternAttr_ = params.find('a') != params.end();
        auto iter4 = params.find('m');
        option.notMergeWindow_ = (iter4 != params.end()) ? iter4->second == "false" : false;
        if (option.listWindows_ && option.addExternAttr_) {
            PrintToConsole("The -a and -i options cannot be used together.");
            return EXIT_FAILURE;
        }
        auto err = ApiCallErr(NO_ERROR);
        DumpLayoutImpl(option, true, err);
        if (err.code_ == NO_ERROR) {
            PrintToConsole("DumpLayout saved to:" + option.savePath_);
            return EXIT_SUCCESS;
        } else if (err.code_ != ERR_INITIALIZE_FAILED) {
            PrintToConsole("DumpLayout failed:" + err.message_);
            return EXIT_FAILURE;
        }
        // Cannot connect to AAMS, broadcast request to running uitest-daemon if any
        err = ApiCallErr(NO_ERROR);
        auto cmd = OHOS::AAFwk::Want();
        cmd.SetParam("savePath", string(option.savePath_));
        cmd.SetParam("listWindows", option.listWindows_);
        cmd.SetParam("addExternAttr", option.addExternAttr_);
        cmd.SetParam("bundleName", string(option.bundleName_));
        cmd.SetParam("windowId", string(option.windowId_));
        cmd.SetParam("mergeWindow", option.notMergeWindow_);
        ApiTransactor::SendBroadcastCommand(cmd, err);
        if (err.code_ == NO_ERROR) {
            PrintToConsole("DumpLayout saved to:" + option.savePath_);
            return EXIT_SUCCESS;
        } else {
            PrintToConsole("DumpLayout failed:" + err.message_);
            return EXIT_FAILURE;
        }
    }

    static int32_t ScreenCap(int32_t argc, char *argv[])
    {
        auto ts = to_string(GetCurrentMicroseconds());
        auto savePath = "/data/local/tmp/screenCap_" + ts + ".png";
        map<char, string> params;
        static constexpr string_view usage = "USAGE: uitest screenCap -p <path>";
        if (GetParam(argc, argv, "p:", usage, params) == EXIT_FAILURE) {
            return EXIT_FAILURE;
        }
        auto iter = params.find('p');
        if (iter != params.end()) {
            savePath = iter->second;
        }
        auto controller = SysUiController();
        stringstream errorRecv;
        auto fd = open(savePath.c_str(), O_RDWR | O_CREAT, 0666);
        if (!controller.TakeScreenCap(fd, errorRecv)) {
            PrintToConsole("ScreenCap failed: " + errorRecv.str());
            return EXIT_FAILURE;
        }
        PrintToConsole("ScreenCap saved to " + savePath);
        (void) close(fd);
        return EXIT_SUCCESS;
    }

    static string TranslateToken(string_view raw)
    {
        if (raw.find_first_of('@') != string_view::npos) {
            return string(raw);
        }
        return "default";
    }
    
    static int32_t StartDaemon(string_view token, int32_t argc, char *argv[])
    {
        if (token.empty()) {
            LOG_E("Empty transaction token");
            return EXIT_FAILURE;
        }
        auto transalatedToken = TranslateToken(token);
        if (daemon(0, 0) != 0) {
            LOG_E("Failed to daemonize current process");
            return EXIT_FAILURE;
        }
        TLOGE(WmsLogTag::DEFAULT, "Server starting up");
        UiDriver::RegisterController(make_unique<SysUiController>());
        // accept remopte dump request during deamon running (initController=false)
        ApiTransactor::SetBroadcastCommandHandler([] (const OHOS::AAFwk::Want &cmd, ApiCallErr &err) {
            DumpOption option {cmd.GetStringParam("savePath"), cmd.GetBoolParam("listWindows", false),
                cmd.GetBoolParam("addExternAttr", false), cmd.GetStringParam("bundleName"),
                cmd.GetStringParam("windowId"), cmd.GetBoolParam("mergeWindow", true)};
            DumpLayoutImpl(option, false, err);
        });
        if (token == "singleness") {
            ExecuteExtension(VERSION, argc, argv);
            TLOGE(WmsLogTag::DEFAULT, "Server exit");
            ApiTransactor::UnsetBroadcastCommandHandler();
            return 0;
        }
        ApiTransactor apiTransactServer(true);
        auto &apiServer = FrontendApiServer::Get();
        auto apiHandler = std::bind(&FrontendApiServer::Call, &apiServer, placeholders::_1, placeholders::_2);
        auto cbHandler = std::bind(&ApiTransactor::Transact, &apiTransactServer, placeholders::_1, placeholders::_2);
        apiServer.SetCallbackHandler(cbHandler); // used for callback from server to client
        if (!apiTransactServer.InitAndConnectPeer(transalatedToken, apiHandler)) {
            LOG_E("Failed to initialize server");
            ApiTransactor::UnsetBroadcastCommandHandler();
            return EXIT_FAILURE;
        }
        mutex mtx;
        unique_lock<mutex> lock(mtx);
        condition_variable condVar;
        apiTransactServer.SetDeathCallback([&condVar]() {
            condVar.notify_one();
        });
        TLOGE(WmsLogTag::DEFAULT, "UiTest-daemon running, pid=%{public}d", getpid());
        condVar.wait(lock);
        TLOGE(WmsLogTag::DEFAULT, "Server exit");
        apiTransactServer.Finalize();
        ApiTransactor::UnsetBroadcastCommandHandler();
        return 0;
    }

    static int32_t UiRecord(int32_t argc, char *argv[])
    {
        static constexpr string_view usage = "USAGE: uitest uiRecord <read|record>";
        if (!(argc == INDEX_THREE || argc == INDEX_FOUR)) {
            PrintToConsole("Missing parameter. \n");
            PrintToConsole(usage);
            return EXIT_FAILURE;
        }
        std::string opt = argv[TWO];
        std::string modeOpt;
        if (argc == INDEX_FOUR) {
            modeOpt = argv[THREE];
        }
        if (opt == "record") {
            auto controller = make_unique<SysUiController>();
            ApiCallErr error = ApiCallErr(NO_ERROR);
            if (!controller->ConnectToSysAbility(error)) {
                PrintToConsole(error.message_);
                return EXIT_FAILURE;
            }
            UiDriver::RegisterController(move(controller));
            return UiDriverRecordStart(modeOpt);
        } else if (opt == "read") {
            EventData::ReadEventLine();
            return OHOS::ERR_OK;
        } else {
            PrintToConsole("Illegal argument: " + opt);
            PrintToConsole(usage);
            return EXIT_FAILURE;
        }
    }

    static int32_t UiInput(int32_t argc, char *argv[])
    {
        if ((size_t)argc < INDEX_FOUR) {
            // std::cout << "Missing parameter. \n" << std::endl;
            TLOGE(WmsLogTag::DEFAULT, "Missing parameter. \n");
            PrintInputMessage();
            return EXIT_FAILURE;
        }
        if ((string)argv[THREE] == "help") {
            PrintInputMessage();
            return OHOS::ERR_OK;
        }
        auto controller = make_unique<SysUiController>();
        UiDriver::RegisterController(move(controller));
        return UiActionInput(argc, argv);
    }


//     template <UiAttr kAttr, typename T> static unique_ptr<WidgetSelector> GenericOnAttrBuilder(char *argv[])
//     {
//         // always create and return a new selector
//         auto selector = make_unique<WidgetSelector>();
//         string testValue = "";
//         if constexpr (std::is_same<string, T>::value) {
//             testValue = ReadCallArg<string>(in, INDEX_ZERO);
//         } else if constexpr (std::is_same<bool, T>::value) { // bool testValue can be defaulted to true
//             testValue = ReadCallArg<bool>(in, INDEX_ZERO, true) ? "true" : "false";
//         } else {
//             testValue = to_string(ReadCallArg<T>(in, INDEX_ZERO));
//         }
//         auto matchPattern = ReadCallArg<uint8_t>(in, INDEX_ONE, ValueMatchPattern::EQ); // match pattern argument
//         if (matchPattern == ValueMatchPattern::REG_EXP || matchPattern == ValueMatchPattern::REG_EXP_ICASE) {
//             out.exception_.code_ = NO_ERROR;
//             out.exception_ = CheckRegExp(testValue);
//         }
//         if (out.exception_.code_ != NO_ERROR) {
//             return;
//         }
//         auto matcher = WidgetMatchModel(kAttr, testValue, static_cast<ValueMatchPattern>(matchPattern));
//         selector->AddMatcher(matcher);
//         return selector;
//     }
    int32_t FindComponentByText(int32_t argc, char *argv[], UiDriver &driver, UiOpArgs uiOpArgs)
    {
        std::string key = argv[INDEX_THREE];
        auto selector = make_unique<WidgetSelector>();
        auto matchPattern = atoi(argv[INDEX_FOUR]); // match pattern argument
        auto matcher = WidgetMatchModel(UiAttr::TEXT, key, static_cast<ValueMatchPattern>(matchPattern));
        selector->AddMatcher(matcher);
        vector<unique_ptr<Widget>> recv;
        auto err = ApiCallErr(NO_ERROR);
        driver.FindWidgets(*selector, recv, err);
        for (auto &widget : recv) {
            TLOGE(WmsLogTag::DEFAULT, " FindComponentByText %{public}s", widget->ToStr().c_str());
        }
        TLOGE(WmsLogTag::DEFAULT, " FindComponentByText");
        return EXIT_SUCCESS;
    }

    int32_t UiFindInput(int32_t argc, char *argv[])
    {
        // 1 uitest 2 uiInput 3 TouchOp 4 5 from_point 6 7 to_point 8 velocity
        auto driver = UiDriver();
        UiOpArgs uiOpArgs;
        string opt(argv[2]);
        if (opt == "text") {
            return FindComponentByText(argc, argv, driver, uiOpArgs);
        } else {
            // std::cout << "Invalid parameters. \n" << std::endl;
            TLOGE(WmsLogTag::DEFAULT, "Invalid parameters. \n");
            PrintInputMessage();
            return EXIT_FAILURE;
        }
    }

    static int32_t UiFind(int32_t argc, char *argv[])
    {
        if ((size_t)argc < INDEX_FOUR) {
            // std::cout << "Missing parameter. \n" << std::endl;
            TLOGE(WmsLogTag::DEFAULT, "Missing parameter. \n");
            PrintInputMessage();
            return EXIT_FAILURE;
        }
        if ((string)argv[THREE] == "help") {
            PrintInputMessage();
            return OHOS::ERR_OK;
        }
        auto controller = make_unique<SysUiController>();
        UiDriver::RegisterController(move(controller));
        return UiFindInput(argc, argv);
    }

    static int32_t main(int32_t argc, char *argv[])
    {
        if ((size_t)argc < INDEX_TWO) {
            PrintToConsole("Missing argument");
            PrintToConsole(HELP_MSG);
            return (EXIT_FAILURE);
        }
        string command(argv[1]);
        if (command == "dumpLayout") {
            return (DumpLayout(argc, argv));
        } else if (command == "start-daemon") {
            string_view token = argc < 3 ? "" : argv[2];
            return (StartDaemon(token, argc - THREE, argv + THREE));
        } else if (command == "screenCap") {
            return (ScreenCap(argc, argv));
        } else if (command == "uiRecord") {
            return (UiRecord(argc, argv));
        } else if (command == "uiInput") {
            return (UiInput(argc, argv));
        } else if (command == "uiFind") {
            return (UiFind(argc, argv));
        } else if (command == "--version") {
            PrintToConsole(VERSION);
            return (EXIT_SUCCESS);
        } else if (command == "help") {
            PrintToConsole(HELP_MSG);
            return (EXIT_SUCCESS);
        } else {
            PrintToConsole("Illegal argument: " + command);
            PrintToConsole(HELP_MSG);
            return (EXIT_FAILURE);
        }
    }
}

int32_t OH_WindowManager_Main(int32_t argc, char *argv[])
{
    TLOGE(WmsLogTag::DEFAULT, "OH_WindowManager_Main %{public}s", argv[1]);
    return OHOS::uitest::main(argc, argv);
}
