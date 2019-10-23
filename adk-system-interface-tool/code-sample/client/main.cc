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
            if (changed_properties.find(std::string(adk::kHdmiDDPDualMono)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb hdmi ddp dual mono %d \n",
                    static_cast<int>(prop_attr.getHdmiDDPDualMono()));
            }
            if (changed_properties.find(std::string(adk::kHdmiDDPCustomChMap)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb hdmi ddp custom channel map %d \n",
                    static_cast<int>(prop_attr.getHdmiDDPCustomChMap()));
            }
            if (changed_properties.find(std::string(adk::kHdmiDDPLfe)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb hdmi ddp lfe status %d \n",
                    static_cast<int>(prop_attr.getHdmiDDPLfe()));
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
        [&signals_handler, &properties_handler](const std::string &detected_format, const std::string &obj_path) -> void {
            g_print("Hdmi format detected on %s obj_path \n", obj_path.c_str());
            g_print("Hdmi Detected Format : %s \n", detected_format.c_str());

            if (detected_format == "DDP") {
                ErrorCode result = ADK_SI_OK;
                uint32_t prop_value;
                std::tie(result, prop_value) = properties_handler->readHdmiDDPCustomChMap();
                if (result == ADK_SI_OK) {
                    g_print("Signal Hdmi ddp custom channel map %lu \n", static_cast<unsigned long>(prop_value));
                }
                int32_t value;
                std::tie(result, value) = properties_handler->readHdmiDDPLfe();
                if (result == ADK_SI_OK) {
                    g_print("Signal Hdmi ddp lfe status %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readHdmiDDPDualMono();
                if (result == ADK_SI_OK) {
                    g_print("Signal Hdmi ddp dual mono %d \n", static_cast<int>(value));
                }
            }
        });

    signals_handler->setSpdifDetectedFormatListener(
        [&signals_handler](const std::string &detected_format, const std::string &obj_path) -> void {
            g_print("Spdif format detected on %s obj_path \n", obj_path.c_str());
            g_print("Spdif detected format : %s \n", detected_format.c_str());
        });

    ErrorCode result = ADK_SI_OK;
    uint32_t prop_value;
    std::tie(result, prop_value) = properties_handler->readHdmiDDPCustomChMap();
    if (result == ADK_SI_OK) {
        g_print("Hdmi ddp custom channel map %lu \n", static_cast<unsigned long>(prop_value));
    }
    int32_t value;
    std::tie(result, value) = properties_handler->readHdmiDDPLfe();
    if (result == ADK_SI_OK) {
        g_print("Hdmi ddp lfe status %d \n", static_cast<int>(value));
    }
    std::tie(result, value) = properties_handler->readHdmiDDPDualMono();
    if (result == ADK_SI_OK) {
        g_print("Hdmi ddp dual mono %d \n", static_cast<int>(value));
    }

    std::string format = "DDP";
    methods_handler->hdmiDecodeRestart(format);
    // Run mainloop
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
