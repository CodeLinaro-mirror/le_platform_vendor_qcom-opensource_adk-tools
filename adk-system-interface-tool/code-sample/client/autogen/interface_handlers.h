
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

#ifndef AUTOGEN_INTERNAL_API_INTERFACE_HANDLERS_H_
#define AUTOGEN_INTERNAL_API_INTERFACE_HANDLERS_H_

#include <gio/gio.h>
#include <glib.h>
#include <functional>
#include <memory>
#include <mutex>
#include <string>
#include <tuple>
#include <unordered_map>
#include <vector>

// #include "adk_ipc.h"
#include "attribute_classes.h"
#include "internal_api/dbus.h"

namespace adk {
class PropertiesHandler {
 public:
    explicit PropertiesHandler(Dbus *dbus);
    ~PropertiesHandler() = default;

        std::tuple<ErrorCode, uint32_t> readSpdifMATFbbch(
            );

            std::tuple<ErrorCode, int32_t> readSpdifDDPStreamType(
            );

            std::tuple<ErrorCode, uint32_t> readHdmiDecChConfig(
            );

        ErrorCode updateHdmiDecChConfig(
        uint32_t hdmi_dec_ch_config);

            std::tuple<ErrorCode, int32_t> readHdmiDDPLfe(
            );

            std::tuple<ErrorCode, uint32_t> readHdmiMATFbach(
            );

            std::tuple<ErrorCode, uint32_t> readSpdifDecChConfig(
            );

        ErrorCode updateSpdifDecChConfig(
        uint32_t spdif_dec_ch_config);

            std::tuple<ErrorCode, uint32_t> readSpdifDDPCustomChMap(
            );

            std::tuple<ErrorCode, uint32_t> readHdmiMATTrueHdSync(
            );

            std::tuple<ErrorCode, uint32_t> readHdmiPCMsamplingRate(
            );

            std::tuple<ErrorCode, uint32_t> readHdmiDDPCustomChMap(
            );

            std::tuple<ErrorCode, uint32_t> readSpdifMATTrueHdSync(
            );

            std::tuple<ErrorCode, int32_t> readHdmiDDPStreamType(
            );

            std::tuple<ErrorCode, uint32_t> readHdmiDecSamplFreq(
            );

            std::tuple<ErrorCode, int32_t> readHdmiDDPAudioCodingMode(
            );

            std::tuple<ErrorCode, int32_t> readSpdifDDPAudioCodingMode(
            );

            std::tuple<ErrorCode, std::string> readSpdifPCMChConfig(
            );

            std::tuple<ErrorCode, std::string> readHdmiPCMChConfig(
            );

            std::tuple<ErrorCode, int32_t> readSpdifDDPLfe(
            );

            std::tuple<ErrorCode, int32_t> readSpdifDDPDualMono(
            );

            std::tuple<ErrorCode, int32_t> readHdmiDDPDualMono(
            );

            std::tuple<ErrorCode, std::vector<int32_t>> readHdmiDDPDrcmode(
            );

        ErrorCode updateHdmiDDPDrcmode(
        std::vector<int32_t> hdmi_ddpdrcmode);

            std::tuple<ErrorCode, uint32_t> readSpdifPCMsamplingRate(
            );

            std::tuple<ErrorCode, std::string> readHdmiMATStreamtype(
            );

            std::tuple<ErrorCode, uint32_t> readSpdifDecSamplFreq(
            );

            std::tuple<ErrorCode, uint32_t> readHdmiMATFbbch(
            );

            std::tuple<ErrorCode, uint32_t> readSpdifMATFbach(
            );

            std::tuple<ErrorCode, std::string> readSpdifMATStreamtype(
            );

            std::tuple<ErrorCode, std::vector<int32_t>> readSpdifDDPDrcmode(
            );

        ErrorCode updateSpdifDDPDrcmode(
        std::vector<int32_t> spdif_ddpdrcmode);

        

    // obj_path and set of strings that suggest the changed properties.
    void setPropertiesChangedListener(
        const std::function<void(PropertiesAttr, const std::string &)> &listener) {
        properties_changed_listeners_.emplace_back(listener);
    }

    void setObjIdMapChangedListener(
        const std::function<void(const std::unordered_map<std::string, std::unordered_set<std::string>>)> &listener) {
        obj_id_map_changed_listeners_.emplace_back(listener);
    }

 private:
    void propertiesChangedCb(const std::string &obj_path,
        const std::string &iface_name, GVariantIter *iter);

        PropertiesAttr processMatConfigIfaceResponse(
        const std::string& obj_path, GVariantIter *iter);
        PropertiesAttr processDdpConfigIfaceResponse(
        const std::string& obj_path, GVariantIter *iter);
        PropertiesAttr processStreamConfigIfaceResponse(
        const std::string& obj_path, GVariantIter *iter);
        PropertiesAttr processPcmConfigIfaceResponse(
        const std::string& obj_path, GVariantIter *iter);
    
 private:
    Dbus *dbus_;
    std::mutex mutex_;

    std::vector<std::function<void(PropertiesAttr, const std::string &)>> properties_changed_listeners_;
    std::vector<std::function<void(const std::unordered_map<std::string, std::unordered_set<std::string>>)>>
        obj_id_map_changed_listeners_;

    std::unordered_map<std::string, std::unordered_set<std::string>> obj_id_map_;
};

class MethodsHandler {
 public:
    explicit MethodsHandler(Dbus *dbus);
    ~MethodsHandler() = default;

    void setObjIdMapChangedListener(
        const std::function<void(const std::unordered_map<std::string, std::unordered_set<std::string>>)> &listener) {
        obj_id_map_changed_listeners_.emplace_back(listener);
    }
            ErrorCode
        hdmiDecodeRestart(
                std::string
                & in_arg);
     private:
    void interfacesAddedCb(const std::string &obj_path,
        const std::string &iface_name, GVariantIter *iter);

 private:
    Dbus *dbus_;
    std::mutex mutex_;

    std::vector<std::function<void(const std::unordered_map<std::string, std::unordered_set<std::string>>)>>
        obj_id_map_changed_listeners_;

    std::unordered_map<std::string, std::unordered_set<std::string>> obj_id_map_;
};

class SignalsHandler {
 public:
    explicit SignalsHandler(Dbus *dbus);
    ~SignalsHandler() = default;

        void setHdmiDetectedFormatListener(
        std::function<void(
                        const std::string &,
                        const std::string &
        )> listener) {
        hdmi_detected_format_listeners_.emplace_back(listener);
    }
        void setSpdifDetectedFormatListener(
        std::function<void(
                        const std::string &,
                        const std::string &
        )> listener) {
        spdif_detected_format_listeners_.emplace_back(listener);
    }
    
 private:

        void callHdmiDetectedFormatListeners(const std::string& obj_path, GVariant *response);
        void callSpdifDetectedFormatListeners(const std::string& obj_path, GVariant *response);
    
 private:
    Dbus *dbus_;
    std::mutex mutex_;

        std::vector<std::function<void(
                const std::string &,
                const std::string &)>> hdmi_detected_format_listeners_;
        std::vector<std::function<void(
                const std::string &,
                const std::string &)>> spdif_detected_format_listeners_;
    };
}  // namespace adk

#endif  // AUTOGEN_INTERNAL_API_INTERFACE_HANDLERS_H_