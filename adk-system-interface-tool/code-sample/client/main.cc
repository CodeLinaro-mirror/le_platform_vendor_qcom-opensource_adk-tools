/*
 * Copyright (c) 2019, The Linux Foundation. All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are
 * met:
 *   * Redistributions of source code must retain the above copyright
 *     notice, this list of conditions and the following disclaimer.
 *   * Redistributions in binary form must reproduce the above
 *     copyright notice, this list of conditions and the following
 *     disclaimer in the documentation and/or other materials provided
 *     with the distribution.
 *   * Neither the name of The Linux Foundation nor the names of its
 *     contributors may be used to endorse or promote products derived
 *     from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED "AS IS" AND ANY EXPRESS OR IMPLIED
 * WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
 * MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NON-INFRINGEMENT
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS
 * BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR
 * BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE
 * OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN
 * IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include <cassert>
#include <chrono>
#include <csignal>
#include <cstring>
#include <functional>
#include <string>
#include <unordered_map>
#include <unordered_set>

#include "autogen/adk_system_interface.h"
#include "autogen/attribute_classes.h"
#include "autogen/attribute_strings.h"

using namespace adk;

bool startAdkSystemInterface() {
    g_print("startAdkSystemInterface\n");

    // ignore SIGPIPE
    struct sigaction action;
    action.sa_handler = SIG_IGN;
    sigemptyset(&action.sa_mask);
    action.sa_flags = 0;
    sigaction(SIGPIPE, &action, nullptr);

    // block signals we will want to "sigwait" on.
    // (needs to be set before we create any thread or the app will be killed
    // if we receive another a second signal while processing the first)
    sigset_t sig_set;
    sigemptyset(&sig_set);
    sigaddset(&sig_set, SIGHUP);
    sigaddset(&sig_set, SIGINT);
    sigaddset(&sig_set, SIGTERM);
    pthread_sigmask(SIG_BLOCK, &sig_set, nullptr);

    AdkSystemInterface &adk_si = AdkSystemInterface::getInstance();

    if (!adk_si.init("adk_system_interface_sample")) {
        return false;
    }

    std::unordered_map<std::string, std::unordered_set<std::string>>
        properties_obj_id_map;
    std::shared_ptr<PropertiesHandler> properties_handler =
        adk_si.getPropertiesHandler();

    properties_handler->setObjIdMapChangedListener(
        [&properties_obj_id_map](const std::unordered_map<std::string, std::unordered_set<std::string>> &obj_id_map) -> void {
            properties_obj_id_map = obj_id_map;
            for (auto &prop_it : obj_id_map) {
                std::string prop_name = prop_it.first;
                for (auto &obj_id : prop_it.second) {
                    g_print(
                        "ObjIdMapChangedListenerCb: prop_name - %s, "
                        "obj_path - %s \n",
                        prop_name.c_str(), obj_id.c_str());
                }
            }
        });

    properties_handler->setPropertiesChangedListener(
        [&properties_handler](PropertiesAttr prop_attr, const std::string &obj_path) -> void {
            g_print("main::propertiesChangedCb \n");
            g_print("main::propertiesChangedCb obj_path : %s\n", obj_path.c_str());

            std::unordered_set<std::string> changed_properties = prop_attr.getChangedProperties();
            if (changed_properties.find(std::string(adk::kHdmiDDPDrcmode)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb hdmi Dynamic Range Control %d \n",
                    std::vector<int32_t>(prop_attr.getHdmiDDPDrcmode()));
            }
            if (changed_properties.find(std::string(adk::kHdmiDDPDualMono)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb hdmi ddp dual mono %d \n",
                    static_cast<int>(prop_attr.getHdmiDDPDualMono()));
            }
            if (changed_properties.find(std::string(adk::kHdmiDecChConfig)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb hdmi Decode Channel Configuration %d \n",
                    static_cast<int>(prop_attr.getHdmiDecChConfig()));
            }
            if (changed_properties.find(std::string(adk::kHdmiDDPCustomChMap)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb hdmi ddp custom channel map %d \n",
                    static_cast<int>(prop_attr.getHdmiDDPCustomChMap()));
            }
            if (changed_properties.find(std::string(adk::kHdmiDDPLfe)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb hdmi ddp lfe status %d \n",
                    static_cast<int>(prop_attr.getHdmiDDPLfe()));
            }
            if (changed_properties.find(std::string(adk::kHdmiDDPAudioCodingMode)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb hdmi ddp AudioCodingMode status %d \n",
                    static_cast<int>(prop_attr.getHdmiDDPAudioCodingMode()));
            }
            if (changed_properties.find(std::string(adk::kHdmiDDPStreamType)) != changed_properties.end()) {
                std::string stream_type = prop_attr.getHdmiDDPStreamType();
                g_print("main::propertiesChangedCb hdmi ddp StreamType status %s \n",
                    stream_type.c_str());
            }
            if (changed_properties.find(std::string(adk::kHdmiDecSamplFreq)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb hdmi DecSamplFreq status %d \n",
                    static_cast<int>(prop_attr.getHdmiDecSamplFreq()));
            }
            if (changed_properties.find(std::string(adk::kHdmiPCMsamplingRate)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb hdmi pcm sampling rate status %d \n",
                    static_cast<int>(prop_attr.getHdmiPCMsamplingRate()));
            }
            if (changed_properties.find(std::string(adk::kHdmiPCMChConfig)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb hdmi pcm ChConfig status %s \n",
                    (prop_attr.getHdmiPCMChConfig()));
            }
            if (changed_properties.find(std::string(adk::kHdmiMATFbbch)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb hdmi mat fbbch status %d \n",
                    static_cast<int>(prop_attr.getHdmiMATFbbch()));
            }
            if (changed_properties.find(std::string(adk::kHdmiMATTrueHdSync)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb hdmi mat TrueHdSync status %d \n",
                    static_cast<int>(prop_attr.getHdmiMATTrueHdSync()));
            }
            if (changed_properties.find(std::string(adk::kHdmiMATStreamtype)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb hdmi mat strea type status %s \n",
                    (prop_attr.getHdmiMATStreamtype()));
            }
            if (changed_properties.find(std::string(adk::kHdmiMATFbach)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb hdmi mat Fbach status %d \n",
                    static_cast<int>(prop_attr.getHdmiMATFbach()));
            }
            if (changed_properties.find(std::string(adk::kSpdifDDPDrcmode)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb hdmi Dynamic Range Control %d \n",
                    std::vector<int32_t>(prop_attr.getSpdifDDPDrcmode()));
            }
            if (changed_properties.find(std::string(adk::kSpdifDecChConfig)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif Decode Channel Configuration %d \n",
                    static_cast<int>(prop_attr.getSpdifDecChConfig()));
            }
            if (changed_properties.find(std::string(adk::kSpdifDDPDualMono)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif ddp dual mono %d \n",
                    static_cast<int>(prop_attr.getSpdifDDPDualMono()));
            }
            if (changed_properties.find(std::string(adk::kSpdifDDPCustomChMap)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif ddp custom channel map %d \n",
                    static_cast<int>(prop_attr.getSpdifDDPCustomChMap()));
            }
            if (changed_properties.find(std::string(adk::kSpdifDDPLfe)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif ddp lfe status %d \n",
                    static_cast<int>(prop_attr.getSpdifDDPLfe()));
            }
            if (changed_properties.find(std::string(adk::kSpdifDDPAudioCodingMode)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb hdmi Spdif AudioCodingMode status %d \n",
                    static_cast<int>(prop_attr.getSpdifDDPAudioCodingMode()));
            }
            if (changed_properties.find(std::string(adk::kSpdifDDPStreamType)) != changed_properties.end()) {
                std::string stream_type = prop_attr.getSpdifDDPStreamType();
                g_print("main::propertiesChangedCb hdmi Spdif StreamType status %s \n",
                    stream_type.c_str());
            }
            if (changed_properties.find(std::string(adk::kSpdifDecSamplFreq)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif DecSamplFreq status %d \n",
                    static_cast<int>(prop_attr.getSpdifDecSamplFreq()));
            }
            if (changed_properties.find(std::string(adk::kSpdifPCMsamplingRate)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif pcm sampling rate status %d \n",
                    static_cast<int>(prop_attr.getSpdifPCMsamplingRate()));
            }
            if (changed_properties.find(std::string(adk::kSpdifPCMChConfig)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif pcm ChConfig status %s \n",
                    (prop_attr.getSpdifPCMChConfig()));
            }
            if (changed_properties.find(std::string(adk::kSpdifMATFbbch)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif mat fbbch status %d \n",
                    static_cast<int>(prop_attr.getSpdifMATFbbch()));
            }
            if (changed_properties.find(std::string(adk::kSpdifMATTrueHdSync)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif mat TrueHdSync status %d \n",
                    static_cast<int>(prop_attr.getSpdifMATTrueHdSync()));
            }
            if (changed_properties.find(std::string(adk::kSpdifMATStreamtype)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif mat strea type status %s \n",
                    (prop_attr.getSpdifMATStreamtype()));
            }
            if (changed_properties.find(std::string(adk::kSpdifMATFbach)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif mat Fbach status %d \n",
                    static_cast<int>(prop_attr.getSpdifMATFbach()));
            }
        });

    std::unordered_map<std::string, std::unordered_set<std::string>>
        methods_obj_id_map;
    std::shared_ptr<MethodsHandler> methods_handler = adk_si.getMethodsHandler();

    methods_handler->setObjIdMapChangedListener(
        [&methods_obj_id_map](const std::unordered_map<std::string, std::unordered_set<std::string>> &obj_id_map) -> void {
            methods_obj_id_map = obj_id_map;
            for (auto &prop_it : obj_id_map) {
                std::string prop_name = prop_it.first;
                for (auto &obj_id : prop_it.second) {
                    g_print(
                        "ObjIdMapChangedListenerCb: prop_name - %s, "
                        "obj_path - %s \n",
                        prop_name.c_str(), obj_id.c_str());
                }
            }
        });

    std::shared_ptr<SignalsHandler> signals_handler = adk_si.getSignalsHandler();

    signals_handler->setHdmiDetectedFormatListener(
        [&signals_handler, &properties_handler, &methods_handler](const std::string &detected_format, const std::string &obj_path) -> void {
            g_print("Hdmi format detected on %s obj_path \n", obj_path.c_str());
            g_print("Hdmi Detected Format : %s \n", detected_format.c_str());

            if (detected_format == "DDP") {
                ErrorCode result = ADK_SI_OK;
                uint32_t prop_value;
                std::tie(result, prop_value) = properties_handler->readHdmiDDPCustomChMap();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DDP Custom Channel Map Signal -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                int32_t value;
                std::tie(result, value) = properties_handler->readHdmiDDPLfe();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DDP Lfe Status Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readHdmiDDPDualMono();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DDP Dual Mono Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readHdmiDDPAudioCodingMode();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DDP Audio Coding Config Signal -> %d \n", static_cast<int>(value));
                }
                std::string stream_type;
                std::tie(result, stream_type) = properties_handler->readHdmiDDPStreamType();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DDP Stream Type Signal -> %s \n", stream_type.c_str());
                }
                std::string format = "DDP";
                methods_handler->hdmiDecodeRestart(format);
            } else if (detected_format == "DD") {
                ErrorCode result = ADK_SI_OK;
                uint32_t prop_value;
                std::tie(result, prop_value) = properties_handler->readHdmiDDPCustomChMap();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DD Custom Channel Map Signal -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                std::tie(result, prop_value) = properties_handler->readHdmiDecSamplFreq();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DD Decode Sample Frequency Signal -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                int32_t value;
                std::tie(result, value) = properties_handler->readHdmiDDPLfe();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DD Lfe Status Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readHdmiDDPDualMono();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DD Dual Mono Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readHdmiDDPAudioCodingMode();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DD Audio Coding Config Signal -> %d \n", static_cast<int>(value));
                }
                std::string stream_type;
                std::tie(result, stream_type) = properties_handler->readHdmiDDPStreamType();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DD Stream Type Signal -> %s \n", stream_type.c_str());
                }
                std::string format = "DD";
                methods_handler->hdmiDecodeRestart(format);

                std::vector<int32_t> valued(1);
                valued[0] = 1;
                g_print("DRC Value Before -> %d Next Value %d \n", valued[0], valued);
                result = properties_handler->updateHdmiDDPDrcmode(valued);
                // if (result == ADK_SI_OK) {
                g_print("DRC Value Result -> %d \n", result);
                // }
            } else if (detected_format == "PCM") {
                ErrorCode result = ADK_SI_OK;
                uint32_t prop_value;
                std::tie(result, prop_value) = properties_handler->readHdmiPCMsamplingRate();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi PCM Sampling Rate-> %lu \n", static_cast<unsigned long>(prop_value));
                }
                std::string props_value;
                std::tie(result, props_value) = properties_handler->readHdmiPCMChConfig();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi PCM ChConfig Signal -> %s \n", props_value.c_str());
                }
                std::string format = "PCM";
                methods_handler->hdmiDecodeRestart(format);
            } else if ((detected_format == "MAT") || (detected_format == "THD CH") || (detected_format == "THD ATMOS")) {
                ErrorCode result = ADK_SI_OK;
                uint32_t prop_value;
                std::tie(result, prop_value) = properties_handler->readHdmiMATFbbch();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi MAT Fbbch Signal -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                std::tie(result, prop_value) = properties_handler->readHdmiMATFbach();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi MAT Fbach Signal -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                std::tie(result, prop_value) = properties_handler->readHdmiMATTrueHdSync();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi MAT TrueHDSync Signal -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                std::string props_value;
                std::tie(result, props_value) = properties_handler->readHdmiMATStreamtype();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi MAT Stream type Signal -> %s \n", props_value.c_str());
                }
                std::string format = detected_format;
                methods_handler->hdmiDecodeRestart(format);
            } else {
                g_print("*********PCM Zero Packet************\n");
                g_print("Hdmi format detected on %s obj_path \n", obj_path.c_str());
                g_print("Hdmi Detected Format : %s \n", detected_format.c_str());
            }
        });

    signals_handler->setSpdifDetectedFormatListener(
        [&signals_handler, &properties_handler, &methods_handler](const std::string &detected_format, const std::string &obj_path) -> void {
            g_print("Spdif format detected on %s obj_path \n", obj_path.c_str());
            g_print("Spdif detected format : %s \n", detected_format.c_str());

            if (detected_format == "DDP") {
                ErrorCode result = ADK_SI_OK;
                uint32_t prop_value;
                std::tie(result, prop_value) = properties_handler->readSpdifDDPCustomChMap();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DDP Custom Channel Map Signal -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                int32_t value;
                std::tie(result, value) = properties_handler->readSpdifDDPLfe();
                if (result == ADK_SI_OK) {
                    g_print("Spdif Lfe Status Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readSpdifDDPDualMono();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DDP Dual Mono Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readSpdifDDPAudioCodingMode();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DDP Audio Coding Config Signal -> %d \n", static_cast<int>(value));
                }
                std::string stream_type;
                std::tie(result, stream_type) = properties_handler->readSpdifDDPStreamType();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DDP Stream Type Signal -> %s \n", stream_type.c_str());
                }
                std::string format = "DDP";
                methods_handler->hdmiDecodeRestart(format);
            } else if (detected_format == "DD") {
                ErrorCode result = ADK_SI_OK;
                uint32_t prop_value;
                std::tie(result, prop_value) = properties_handler->readSpdifDDPCustomChMap();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DD Custom Channel Map Signal -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                std::tie(result, prop_value) = properties_handler->readSpdifDecSamplFreq();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DD Decode Sample Frequency Signal -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                int32_t value;
                std::tie(result, value) = properties_handler->readSpdifDDPLfe();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DD Lfe Status Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readSpdifDDPDualMono();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DD Dual Mono Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readSpdifDDPAudioCodingMode();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DD Audio Coding Config Signal -> %d \n", static_cast<int>(value));
                }
                std::string stream_type;
                std::tie(result, stream_type) = properties_handler->readSpdifDDPStreamType();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DD Stream Type Signal -> %s \n", stream_type.c_str());
                }
                std::string format = "DD";
                methods_handler->hdmiDecodeRestart(format);
            } else if (detected_format == "PCM") {
                ErrorCode result = ADK_SI_OK;
                uint32_t prop_value;
                std::tie(result, prop_value) = properties_handler->readSpdifPCMsamplingRate();
                if (result == ADK_SI_OK) {
                    g_print("Spdif PCM Sampling Rate-> %lu \n", static_cast<unsigned long>(prop_value));
                }
                std::string props_value;
                std::tie(result, props_value) = properties_handler->readSpdifPCMChConfig();
                if (result == ADK_SI_OK) {
                    g_print("Spdif PCM ChConfig Signal -> %s \n", props_value.c_str());
                }
                std::string format = "PCM";
                methods_handler->hdmiDecodeRestart(format);
            } else if ((detected_format == "MAT") || (detected_format == "THD CH") || (detected_format == "THD ATMOS")) {
                ErrorCode result = ADK_SI_OK;
                uint32_t prop_value;
                std::tie(result, prop_value) = properties_handler->readSpdifMATFbbch();
                if (result == ADK_SI_OK) {
                    g_print("Spdif MAT Fbbch Signal -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                std::tie(result, prop_value) = properties_handler->readSpdifMATFbach();
                if (result == ADK_SI_OK) {
                    g_print("Spdif MAT Fbach Signal -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                std::tie(result, prop_value) = properties_handler->readSpdifMATTrueHdSync();
                if (result == ADK_SI_OK) {
                    g_print("Spdif MAT TrueHDSync Signal -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                std::string props_value;
                std::tie(result, props_value) = properties_handler->readSpdifMATStreamtype();
                if (result == ADK_SI_OK) {
                    g_print("Spdif MAT TrueHDSync Signal -> %s \n", props_value.c_str());
                }
                std::string format = detected_format;
                methods_handler->hdmiDecodeRestart(format);
            } else {
                g_print("*********PCM Zero Packet************\n");
                g_print("Spdif format detected on %s obj_path \n", obj_path.c_str());
                g_print("Spdif Detected Format : %s \n", detected_format.c_str());
            }
        });

    ErrorCode result = ADK_SI_OK;
    uint32_t prop_value;
    std::tie(result, prop_value) = properties_handler->readHdmiDDPCustomChMap();
    if (result == ADK_SI_OK) {
        g_print("HDMI DDP Custom ChMap %lu \n", static_cast<unsigned long>(prop_value));
    }
    int32_t value;
    std::tie(result, value) = properties_handler->readHdmiDDPLfe();
    if (result == ADK_SI_OK) {
        g_print("HDMI DDP Lfe %d \n", static_cast<int>(value));
    }
    std::tie(result, value) = properties_handler->readHdmiDDPDualMono();
    if (result == ADK_SI_OK) {
        g_print("HDMI DualMono %d \n", static_cast<int>(value));
    }

    CreateSourceIn in_arg;
    in_arg.setEncoding("pcm");
    in_arg.setRate(48000);
    in_arg.setFormat("s24le");
    in_arg.setChannelMap("front-left,front-right");
    result = methods_handler->createSource(in_arg, "org/pulseaudio/ext/qahw/port/hdmi_in");

    g_print("CreateSource result %d \n", result);
    //std::string format = "DDP";
    // methods_handler->hdmiDecodeRestart(format);
    // Run mainloop

    std::string dsd_path = "Native";
    result = methods_handler->hdmiDsdPath(dsd_path);
    siginfo_t sig_info;
    int sig;
    do {
        int tries = 0;
        do {
            sig = sigwaitinfo(&sig_set, &sig_info);
            if (sig < 0) {
                if (errno == EINTR) {
                    // spurious wakeup, ignore
                    continue;
                }
                g_print("Error on sigwaitinfo errno %d %s, retrying \n", errno,
                    strerror(errno));
                tries++;
                std::this_thread::sleep_for(std::chrono::seconds(1));
            } else {
                break;
            }
        } while (tries < 5);
        if (sig < 0) {
            g_print("Error waiting signal, exiting \n");
            return false;
        }
    } while ((sig != SIGTERM) && (sig != SIGINT) && (sig != SIGHUP));
    g_print("exit signal wait \n");

    return true;
}

int main() {
    return startAdkSystemInterface() ? 0 : 1;
}
