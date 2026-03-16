/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#include "param_update/param_update_helper.h"

namespace OHOS::Rosen {

ParamUpdateHelper::ParamUpdateHelper() {}

ParamUpdateHelper::~ParamUpdateHelper() {}

ParamUpdateHelper& ParamUpdateHelper::GetInstance()
{
    static ParamUpdateHelper paramUpdateHelper;
    return paramUpdateHelper;
}

void ParamUpdateHelper::InitParam() {}

void ParamUpdateHelper::UpdateParam() {}

void ParamUpdateHelper::ReloadParam() {}

void ParamUpdateHelper::SubscriberEvent() {}

void ParamUpdateHelper::UnSubscriberEvent() {}

void ParamUpdateHelper::HandleParamUpdateEvent(const AAFwk::Want& want) {}

void ParamUpdateHelper::ParamUpdateHelperSubscriber::OnReceiveEvent(const EventFwk::CommonEventData& data) {}

std::string ParamUpdateHelper::GetCloudVersionFilePath()
{
    return "";
}

std::string ParamUpdateHelper::GetCloudVersion()
{
    return "";
}

std::string ParamUpdateHelper::GetCloudParamFilePath()
{
    return "";
}

std::string ParamUpdateHelper::GetLoadedVersion()
{
    return "";
}

// param reader
std::string ParamUpdateHelper::GetVersionInfoStr(const std::string& path)
{
    return "";
}

std::set<std::string> ParamUpdateHelper::GetParamDataFromPath(const std::string& path)
{
    return {};
}

bool ParamUpdateHelper::ParseParamDataXml(const std::string& path, std::set<std::string>& bundleNames)
{
    return true;
}

void ParamUpdateHelper::ParseNodeConfig(const xmlNodePtr& currNode, std::set<std::string>& bundleNames) {}

//verify
bool ParamUpdateHelper::VerifyCloudFile(const std::string& path)
{
    return true;
}

bool ParamUpdateHelper::VerifyCertSfFile(const std::string& certFile, const std::string& verifyFile,
                                         const std::string& manifestFile)
{
    return true;
}

bool ParamUpdateHelper::VerifyFileSign(const std::string& pubKeyPath, const std::string& signPath,
                                       const std::string& digestPath)
{
    return true;
}

std::tuple<int32_t, std::string> ParamUpdateHelper::CalcFileSha256Digest(const std::string& fpath)
{
    return {};
}

int32_t ParamUpdateHelper::ForEachFileSegment(const std::string& fpath, std::function<void(char*, size_t)> executor)
{
    return 0;
}

bool ParamUpdateHelper::VerifyParamFile(const std::string& cfgDirPath, const std::string& filePathStr)
{
    return true;
}

bool ParamUpdateHelper::VerifyRsa(RSA* pubKey, const std::string& digest, const std::string& sign)
{
    return true;
}

void ParamUpdateHelper::CalcBase64(uint8_t* input, uint32_t inputLen, std::string& encodedStr) {}

bool ParamUpdateHelper::VersionStrSplit(std::string& version, std::vector<std::string>& versionVector)
{
    return true;
}

bool ParamUpdateHelper::CheckVersionStrValid(const std::string& versionStr)
{
    return true;
}

bool ParamUpdateHelper::NeedUpdateParam(const std::vector<std::string>& localVersionVec,
                                        const std::vector<std::string>& cloudVersionVec)
{
    return false;
}

std::vector<std::string> ParamUpdateHelper::SplitStringWithPattern(const std::string& str, const char& pattern)
{
    std::vector<std::string> result;
    return result;
}

void ParamUpdateHelper::TrimString(std::string& inputStr) {}

bool ParamUpdateHelper::CheckFileExist(const std::string& path)
{
    return true;
}

std::string ParamUpdateHelper::GetFileStream(const std::string& path)
{
    return "";
}
// LCOV_EXCL_STOP
}  // namespace OHOS::Rosen