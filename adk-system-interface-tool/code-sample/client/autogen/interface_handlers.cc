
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

#include "interface_handlers.h"

namespace adk {

PropertiesHandler::PropertiesHandler(Dbus *dbus) :
    dbus_(dbus) {
        dbus_->setPropertiesChangedListener(
        std::bind(&PropertiesHandler::propertiesChangedCb, this,
        std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
}

void PropertiesHandler::propertiesChangedCb(const std::string &obj_path,
    const std::string &iface_name, GVariantIter *iter) {
    g_print("PropertiesHandler::propertiesChangedCb \n");
        if (iface_name == std::string(adk::dbus::kMatConfigIface)) {
        PropertiesAttr changed_properties = processMatConfigIfaceResponse(obj_path, iter);
        for (auto &f : properties_changed_listeners_) {
            f(changed_properties, obj_path);
        }
        return;
    }
        if (iface_name == std::string(adk::dbus::kDdpConfigIface)) {
        PropertiesAttr changed_properties = processDdpConfigIfaceResponse(obj_path, iter);
        for (auto &f : properties_changed_listeners_) {
            f(changed_properties, obj_path);
        }
        return;
    }
        if (iface_name == std::string(adk::dbus::kStreamConfigIface)) {
        PropertiesAttr changed_properties = processStreamConfigIfaceResponse(obj_path, iter);
        for (auto &f : properties_changed_listeners_) {
            f(changed_properties, obj_path);
        }
        return;
    }
        if (iface_name == std::string(adk::dbus::kPcmConfigIface)) {
        PropertiesAttr changed_properties = processPcmConfigIfaceResponse(obj_path, iter);
        for (auto &f : properties_changed_listeners_) {
            f(changed_properties, obj_path);
        }
        return;
    }
    }

PropertiesAttr PropertiesHandler::processMatConfigIfaceResponse(
    const std::string &obj_path, GVariantIter *iter) {
    g_print("PropertiesHandler::processKMatConfigIfaceResponse obj_path: %s \n", obj_path.c_str());
    char *key;
    GVariant *tmp = nullptr;
    PropertiesAttr changed_properties;
    bool obj_id_map_changed = false;

    std::lock_guard<std::mutex> lock(mutex_);
    changed_properties.clearChangedProperties();
    while (g_variant_iter_loop(iter, "{sv}", &key, &tmp)) {
                        if (std::string(key) == "FbbCh") {
                                                            changed_properties.setSpdifMATFbbch(g_variant_get_uint32(tmp));
                                                continue;
        }
                                                                                if (std::string(key) == "FbaCh") {
                                                            changed_properties.setHdmiMATFbach(g_variant_get_uint32(tmp));
                                                continue;
        }
                                                                if (std::string(key) == "TrueHdSync") {
                                                            changed_properties.setHdmiMATTrueHdSync(g_variant_get_uint32(tmp));
                                                continue;
        }
                                                                if (std::string(key) == "TrueHdSync") {
                                                            changed_properties.setSpdifMATTrueHdSync(g_variant_get_uint32(tmp));
                                                continue;
        }
                                                                                                                                                                                                                if (std::string(key) == "StreamType") {
                                                            gsize length;
            changed_properties.setHdmiMATStreamtype(static_cast<std::string>(g_variant_get_string(tmp, &length)));
                                                continue;
        }
                                                if (std::string(key) == "FbbCh") {
                                                            changed_properties.setHdmiMATFbbch(g_variant_get_uint32(tmp));
                                                continue;
        }
                                if (std::string(key) == "FbaCh") {
                                                            changed_properties.setSpdifMATFbach(g_variant_get_uint32(tmp));
                                                continue;
        }
                                if (std::string(key) == "StreamType") {
                                                            gsize length;
            changed_properties.setSpdifMATStreamtype(static_cast<std::string>(g_variant_get_string(tmp, &length)));
                                                continue;
        }
                                    }

    if (tmp) {
        g_variant_unref(tmp);
    }
    if (obj_id_map_changed) {
        for (auto &f : obj_id_map_changed_listeners_) {
            f(obj_id_map_);
        }
    }
    return changed_properties;
}
PropertiesAttr PropertiesHandler::processDdpConfigIfaceResponse(
    const std::string &obj_path, GVariantIter *iter) {
    g_print("PropertiesHandler::processKDdpConfigIfaceResponse obj_path: %s \n", obj_path.c_str());
    char *key;
    GVariant *tmp = nullptr;
    PropertiesAttr changed_properties;
    bool obj_id_map_changed = false;

    std::lock_guard<std::mutex> lock(mutex_);
    changed_properties.clearChangedProperties();
    while (g_variant_iter_loop(iter, "{sv}", &key, &tmp)) {
                                        if (std::string(key) == "StreamType") {
                                                            changed_properties.setSpdifDDPStreamType(g_variant_get_int32(tmp));
                                                continue;
        }
                                                if (std::string(key) == "LfeOn") {
                                                            changed_properties.setHdmiDDPLfe(g_variant_get_int32(tmp));
                                                continue;
        }
                                                                if (std::string(key) == "CustomChMap") {
                                                            changed_properties.setSpdifDDPCustomChMap(g_variant_get_uint32(tmp));
                                                continue;
        }
                                                                if (std::string(key) == "CustomChMap") {
                                                            changed_properties.setHdmiDDPCustomChMap(g_variant_get_uint32(tmp));
                                                continue;
        }
                                                if (std::string(key) == "StreamType") {
                                                            changed_properties.setHdmiDDPStreamType(g_variant_get_int32(tmp));
                                                continue;
        }
                                                if (std::string(key) == "AudioCodingMode") {
                                                            changed_properties.setHdmiDDPAudioCodingMode(g_variant_get_int32(tmp));
                                                continue;
        }
                                if (std::string(key) == "AudioCodingMode") {
                                                            changed_properties.setSpdifDDPAudioCodingMode(g_variant_get_int32(tmp));
                                                continue;
        }
                                                                if (std::string(key) == "LfeOn") {
                                                            changed_properties.setSpdifDDPLfe(g_variant_get_int32(tmp));
                                                continue;
        }
                                if (std::string(key) == "DualMono") {
                                                            changed_properties.setSpdifDDPDualMono(g_variant_get_int32(tmp));
                                                continue;
        }
                                if (std::string(key) == "DualMono") {
                                                            changed_properties.setHdmiDDPDualMono(g_variant_get_int32(tmp));
                                                continue;
        }
                                if (std::string(key) == "DrcMode") {
                                                GVariantIter property_iter;
            g_variant_iter_init(&property_iter, tmp);
            changed_properties.setHdmiDDPDrcmode(dbus_->parseArrayOfInt32(property_iter));
                                    continue;
        }
                                                                                                                                if (std::string(key) == "DrcMode") {
                                                GVariantIter property_iter;
            g_variant_iter_init(&property_iter, tmp);
            changed_properties.setSpdifDDPDrcmode(dbus_->parseArrayOfInt32(property_iter));
                                    continue;
        }
                    }

    if (tmp) {
        g_variant_unref(tmp);
    }
    if (obj_id_map_changed) {
        for (auto &f : obj_id_map_changed_listeners_) {
            f(obj_id_map_);
        }
    }
    return changed_properties;
}
PropertiesAttr PropertiesHandler::processStreamConfigIfaceResponse(
    const std::string &obj_path, GVariantIter *iter) {
    g_print("PropertiesHandler::processKStreamConfigIfaceResponse obj_path: %s \n", obj_path.c_str());
    char *key;
    GVariant *tmp = nullptr;
    PropertiesAttr changed_properties;
    bool obj_id_map_changed = false;

    std::lock_guard<std::mutex> lock(mutex_);
    changed_properties.clearChangedProperties();
    while (g_variant_iter_loop(iter, "{sv}", &key, &tmp)) {
                                                        if (std::string(key) == "DecChConfig") {
                                                            changed_properties.setHdmiDecChConfig(g_variant_get_uint32(tmp));
                                                continue;
        }
                                                                if (std::string(key) == "DecChConfig") {
                                                            changed_properties.setSpdifDecChConfig(g_variant_get_uint32(tmp));
                                                continue;
        }
                                                                                                                                if (std::string(key) == "DecSamplFreq") {
                                                            changed_properties.setHdmiDecSamplFreq(g_variant_get_uint32(tmp));
                                                continue;
        }
                                                                                                                                                                                                if (std::string(key) == "DecSamplFreq") {
                                                            changed_properties.setSpdifDecSamplFreq(g_variant_get_uint32(tmp));
                                                continue;
        }
                                                                                    }

    if (tmp) {
        g_variant_unref(tmp);
    }
    if (obj_id_map_changed) {
        for (auto &f : obj_id_map_changed_listeners_) {
            f(obj_id_map_);
        }
    }
    return changed_properties;
}
PropertiesAttr PropertiesHandler::processPcmConfigIfaceResponse(
    const std::string &obj_path, GVariantIter *iter) {
    g_print("PropertiesHandler::processKPcmConfigIfaceResponse obj_path: %s \n", obj_path.c_str());
    char *key;
    GVariant *tmp = nullptr;
    PropertiesAttr changed_properties;
    bool obj_id_map_changed = false;

    std::lock_guard<std::mutex> lock(mutex_);
    changed_properties.clearChangedProperties();
    while (g_variant_iter_loop(iter, "{sv}", &key, &tmp)) {
                                                                                                                                                        if (std::string(key) == "SamplingRate") {
                                                            changed_properties.setHdmiPCMsamplingRate(g_variant_get_uint32(tmp));
                                                continue;
        }
                                                                                                                                if (std::string(key) == "ChConfig") {
                                                            gsize length;
            changed_properties.setSpdifPCMChConfig(static_cast<std::string>(g_variant_get_string(tmp, &length)));
                                                continue;
        }
                                if (std::string(key) == "ChConfig") {
                                                            gsize length;
            changed_properties.setHdmiPCMChConfig(static_cast<std::string>(g_variant_get_string(tmp, &length)));
                                                continue;
        }
                                                                                                if (std::string(key) == "SamplingRate") {
                                                            changed_properties.setSpdifPCMsamplingRate(g_variant_get_uint32(tmp));
                                                continue;
        }
                                                                                                                    }

    if (tmp) {
        g_variant_unref(tmp);
    }
    if (obj_id_map_changed) {
        for (auto &f : obj_id_map_changed_listeners_) {
            f(obj_id_map_);
        }
    }
    return changed_properties;
}

std::tuple<ErrorCode, uint32_t> PropertiesHandler::readSpdifMATFbbch() {
    ErrorCode result = ADK_SI_OK;
    GVariant * response = nullptr;
    uint32_t spdif_matfbbch;
    std::tie(result, response) = dbus_->propertyGet(
        adk::dbus::kSpdifConfigService,
                adk::dbus::kStreamConfigObjPath,
                g_variant_new("(ss)",
            adk::dbus::kMatConfigIface,
            "FbbCh"));

    if (result == ADK_SI_OK && response) {
        GVariant *tmp;
        g_variant_get(response, "(v)", &tmp);
                                spdif_matfbbch = g_variant_get_uint32(tmp);
                                g_variant_unref(tmp);
    }
    return std::make_tuple(result, spdif_matfbbch);
}

std::tuple<ErrorCode, int32_t> PropertiesHandler::readSpdifDDPStreamType() {
    ErrorCode result = ADK_SI_OK;
    GVariant * response = nullptr;
    int32_t spdif_ddpstream_type;
    std::tie(result, response) = dbus_->propertyGet(
        adk::dbus::kSpdifConfigService,
                adk::dbus::kStreamConfigObjPath,
                g_variant_new("(ss)",
            adk::dbus::kDdpConfigIface,
            "StreamType"));

    if (result == ADK_SI_OK && response) {
        GVariant *tmp;
        g_variant_get(response, "(v)", &tmp);
                                spdif_ddpstream_type = g_variant_get_int32(tmp);
                                g_variant_unref(tmp);
    }
    return std::make_tuple(result, spdif_ddpstream_type);
}

std::tuple<ErrorCode, uint32_t> PropertiesHandler::readHdmiDecChConfig() {
    ErrorCode result = ADK_SI_OK;
    GVariant * response = nullptr;
    uint32_t hdmi_dec_ch_config;
    std::tie(result, response) = dbus_->propertyGet(
        adk::dbus::kHdmiConfigService,
                adk::dbus::kStreamConfigObjPath,
                g_variant_new("(ss)",
            adk::dbus::kStreamConfigIface,
            "DecChConfig"));

    if (result == ADK_SI_OK && response) {
        GVariant *tmp;
        g_variant_get(response, "(v)", &tmp);
                                hdmi_dec_ch_config = g_variant_get_uint32(tmp);
                                g_variant_unref(tmp);
    }
    return std::make_tuple(result, hdmi_dec_ch_config);
}

ErrorCode PropertiesHandler::updateHdmiDecChConfig(
    uint32_t hdmi_dec_ch_config) {
    
    ErrorCode result = ADK_SI_OK;
    GVariant * response = nullptr;
    std::tie(result, response) = dbus_->propertySet(
        adk::dbus::kHdmiConfigService,
                adk::dbus::kStreamConfigObjPath,
                g_variant_new("(ssv)",
            adk::dbus::kStreamConfigIface,
            "DecChConfig",
                                    g_variant_new("u", hdmi_dec_ch_config)
                        ));
    return result;
}
std::tuple<ErrorCode, int32_t> PropertiesHandler::readHdmiDDPLfe() {
    ErrorCode result = ADK_SI_OK;
    GVariant * response = nullptr;
    int32_t hdmi_ddplfe;
    std::tie(result, response) = dbus_->propertyGet(
        adk::dbus::kHdmiConfigService,
                adk::dbus::kStreamConfigObjPath,
                g_variant_new("(ss)",
            adk::dbus::kDdpConfigIface,
            "LfeOn"));

    if (result == ADK_SI_OK && response) {
        GVariant *tmp;
        g_variant_get(response, "(v)", &tmp);
                                hdmi_ddplfe = g_variant_get_int32(tmp);
                                g_variant_unref(tmp);
    }
    return std::make_tuple(result, hdmi_ddplfe);
}

std::tuple<ErrorCode, uint32_t> PropertiesHandler::readHdmiMATFbach() {
    ErrorCode result = ADK_SI_OK;
    GVariant * response = nullptr;
    uint32_t hdmi_matfbach;
    std::tie(result, response) = dbus_->propertyGet(
        adk::dbus::kHdmiConfigService,
                adk::dbus::kStreamConfigObjPath,
                g_variant_new("(ss)",
            adk::dbus::kMatConfigIface,
            "FbaCh"));

    if (result == ADK_SI_OK && response) {
        GVariant *tmp;
        g_variant_get(response, "(v)", &tmp);
                                hdmi_matfbach = g_variant_get_uint32(tmp);
                                g_variant_unref(tmp);
    }
    return std::make_tuple(result, hdmi_matfbach);
}

std::tuple<ErrorCode, uint32_t> PropertiesHandler::readSpdifDecChConfig() {
    ErrorCode result = ADK_SI_OK;
    GVariant * response = nullptr;
    uint32_t spdif_dec_ch_config;
    std::tie(result, response) = dbus_->propertyGet(
        adk::dbus::kSpdifConfigService,
                adk::dbus::kStreamConfigObjPath,
                g_variant_new("(ss)",
            adk::dbus::kStreamConfigIface,
            "DecChConfig"));

    if (result == ADK_SI_OK && response) {
        GVariant *tmp;
        g_variant_get(response, "(v)", &tmp);
                                spdif_dec_ch_config = g_variant_get_uint32(tmp);
                                g_variant_unref(tmp);
    }
    return std::make_tuple(result, spdif_dec_ch_config);
}

ErrorCode PropertiesHandler::updateSpdifDecChConfig(
    uint32_t spdif_dec_ch_config) {
    
    ErrorCode result = ADK_SI_OK;
    GVariant * response = nullptr;
    std::tie(result, response) = dbus_->propertySet(
        adk::dbus::kSpdifConfigService,
                adk::dbus::kStreamConfigObjPath,
                g_variant_new("(ssv)",
            adk::dbus::kStreamConfigIface,
            "DecChConfig",
                                    g_variant_new("u", spdif_dec_ch_config)
                        ));
    return result;
}
std::tuple<ErrorCode, uint32_t> PropertiesHandler::readSpdifDDPCustomChMap() {
    ErrorCode result = ADK_SI_OK;
    GVariant * response = nullptr;
    uint32_t spdif_ddpcustom_ch_map;
    std::tie(result, response) = dbus_->propertyGet(
        adk::dbus::kSpdifConfigService,
                adk::dbus::kStreamConfigObjPath,
                g_variant_new("(ss)",
            adk::dbus::kDdpConfigIface,
            "CustomChMap"));

    if (result == ADK_SI_OK && response) {
        GVariant *tmp;
        g_variant_get(response, "(v)", &tmp);
                                spdif_ddpcustom_ch_map = g_variant_get_uint32(tmp);
                                g_variant_unref(tmp);
    }
    return std::make_tuple(result, spdif_ddpcustom_ch_map);
}

std::tuple<ErrorCode, uint32_t> PropertiesHandler::readHdmiMATTrueHdSync() {
    ErrorCode result = ADK_SI_OK;
    GVariant * response = nullptr;
    uint32_t hdmi_mattrue_hd_sync;
    std::tie(result, response) = dbus_->propertyGet(
        adk::dbus::kHdmiConfigService,
                adk::dbus::kStreamConfigObjPath,
                g_variant_new("(ss)",
            adk::dbus::kMatConfigIface,
            "TrueHdSync"));

    if (result == ADK_SI_OK && response) {
        GVariant *tmp;
        g_variant_get(response, "(v)", &tmp);
                                hdmi_mattrue_hd_sync = g_variant_get_uint32(tmp);
                                g_variant_unref(tmp);
    }
    return std::make_tuple(result, hdmi_mattrue_hd_sync);
}

std::tuple<ErrorCode, uint32_t> PropertiesHandler::readHdmiPCMsamplingRate() {
    ErrorCode result = ADK_SI_OK;
    GVariant * response = nullptr;
    uint32_t hdmi_pcmsampling_rate;
    std::tie(result, response) = dbus_->propertyGet(
        adk::dbus::kHdmiConfigService,
                adk::dbus::kStreamConfigObjPath,
                g_variant_new("(ss)",
            adk::dbus::kPcmConfigIface,
            "SamplingRate"));

    if (result == ADK_SI_OK && response) {
        GVariant *tmp;
        g_variant_get(response, "(v)", &tmp);
                                hdmi_pcmsampling_rate = g_variant_get_uint32(tmp);
                                g_variant_unref(tmp);
    }
    return std::make_tuple(result, hdmi_pcmsampling_rate);
}

std::tuple<ErrorCode, uint32_t> PropertiesHandler::readHdmiDDPCustomChMap() {
    ErrorCode result = ADK_SI_OK;
    GVariant * response = nullptr;
    uint32_t hdmi_ddpcustom_ch_map;
    std::tie(result, response) = dbus_->propertyGet(
        adk::dbus::kHdmiConfigService,
                adk::dbus::kStreamConfigObjPath,
                g_variant_new("(ss)",
            adk::dbus::kDdpConfigIface,
            "CustomChMap"));

    if (result == ADK_SI_OK && response) {
        GVariant *tmp;
        g_variant_get(response, "(v)", &tmp);
                                hdmi_ddpcustom_ch_map = g_variant_get_uint32(tmp);
                                g_variant_unref(tmp);
    }
    return std::make_tuple(result, hdmi_ddpcustom_ch_map);
}

std::tuple<ErrorCode, uint32_t> PropertiesHandler::readSpdifMATTrueHdSync() {
    ErrorCode result = ADK_SI_OK;
    GVariant * response = nullptr;
    uint32_t spdif_mattrue_hd_sync;
    std::tie(result, response) = dbus_->propertyGet(
        adk::dbus::kSpdifConfigService,
                adk::dbus::kStreamConfigObjPath,
                g_variant_new("(ss)",
            adk::dbus::kMatConfigIface,
            "TrueHdSync"));

    if (result == ADK_SI_OK && response) {
        GVariant *tmp;
        g_variant_get(response, "(v)", &tmp);
                                spdif_mattrue_hd_sync = g_variant_get_uint32(tmp);
                                g_variant_unref(tmp);
    }
    return std::make_tuple(result, spdif_mattrue_hd_sync);
}

std::tuple<ErrorCode, int32_t> PropertiesHandler::readHdmiDDPStreamType() {
    ErrorCode result = ADK_SI_OK;
    GVariant * response = nullptr;
    int32_t hdmi_ddpstream_type;
    std::tie(result, response) = dbus_->propertyGet(
        adk::dbus::kHdmiConfigService,
                adk::dbus::kStreamConfigObjPath,
                g_variant_new("(ss)",
            adk::dbus::kDdpConfigIface,
            "StreamType"));

    if (result == ADK_SI_OK && response) {
        GVariant *tmp;
        g_variant_get(response, "(v)", &tmp);
                                hdmi_ddpstream_type = g_variant_get_int32(tmp);
                                g_variant_unref(tmp);
    }
    return std::make_tuple(result, hdmi_ddpstream_type);
}

std::tuple<ErrorCode, uint32_t> PropertiesHandler::readHdmiDecSamplFreq() {
    ErrorCode result = ADK_SI_OK;
    GVariant * response = nullptr;
    uint32_t hdmi_dec_sampl_freq;
    std::tie(result, response) = dbus_->propertyGet(
        adk::dbus::kHdmiConfigService,
                adk::dbus::kStreamConfigObjPath,
                g_variant_new("(ss)",
            adk::dbus::kStreamConfigIface,
            "DecSamplFreq"));

    if (result == ADK_SI_OK && response) {
        GVariant *tmp;
        g_variant_get(response, "(v)", &tmp);
                                hdmi_dec_sampl_freq = g_variant_get_uint32(tmp);
                                g_variant_unref(tmp);
    }
    return std::make_tuple(result, hdmi_dec_sampl_freq);
}

std::tuple<ErrorCode, int32_t> PropertiesHandler::readHdmiDDPAudioCodingMode() {
    ErrorCode result = ADK_SI_OK;
    GVariant * response = nullptr;
    int32_t hdmi_ddpaudio_coding_mode;
    std::tie(result, response) = dbus_->propertyGet(
        adk::dbus::kHdmiConfigService,
                adk::dbus::kStreamConfigObjPath,
                g_variant_new("(ss)",
            adk::dbus::kDdpConfigIface,
            "AudioCodingMode"));

    if (result == ADK_SI_OK && response) {
        GVariant *tmp;
        g_variant_get(response, "(v)", &tmp);
                                hdmi_ddpaudio_coding_mode = g_variant_get_int32(tmp);
                                g_variant_unref(tmp);
    }
    return std::make_tuple(result, hdmi_ddpaudio_coding_mode);
}

std::tuple<ErrorCode, int32_t> PropertiesHandler::readSpdifDDPAudioCodingMode() {
    ErrorCode result = ADK_SI_OK;
    GVariant * response = nullptr;
    int32_t spdif_ddpaudio_coding_mode;
    std::tie(result, response) = dbus_->propertyGet(
        adk::dbus::kSpdifConfigService,
                adk::dbus::kStreamConfigObjPath,
                g_variant_new("(ss)",
            adk::dbus::kDdpConfigIface,
            "AudioCodingMode"));

    if (result == ADK_SI_OK && response) {
        GVariant *tmp;
        g_variant_get(response, "(v)", &tmp);
                                spdif_ddpaudio_coding_mode = g_variant_get_int32(tmp);
                                g_variant_unref(tmp);
    }
    return std::make_tuple(result, spdif_ddpaudio_coding_mode);
}

std::tuple<ErrorCode, std::string> PropertiesHandler::readSpdifPCMChConfig() {
    ErrorCode result = ADK_SI_OK;
    GVariant * response = nullptr;
    std::string spdif_pcmch_config;
    std::tie(result, response) = dbus_->propertyGet(
        adk::dbus::kSpdifConfigService,
                adk::dbus::kStreamConfigObjPath,
                g_variant_new("(ss)",
            adk::dbus::kPcmConfigIface,
            "ChConfig"));

    if (result == ADK_SI_OK && response) {
        GVariant *tmp;
        g_variant_get(response, "(v)", &tmp);
                                gsize length;
        spdif_pcmch_config = static_cast<std::string>(g_variant_get_string(tmp, &length));
                                g_variant_unref(tmp);
    }
    return std::make_tuple(result, spdif_pcmch_config);
}

std::tuple<ErrorCode, std::string> PropertiesHandler::readHdmiPCMChConfig() {
    ErrorCode result = ADK_SI_OK;
    GVariant * response = nullptr;
    std::string hdmi_pcmch_config;
    std::tie(result, response) = dbus_->propertyGet(
        adk::dbus::kHdmiConfigService,
                adk::dbus::kStreamConfigObjPath,
                g_variant_new("(ss)",
            adk::dbus::kPcmConfigIface,
            "ChConfig"));

    if (result == ADK_SI_OK && response) {
        GVariant *tmp;
        g_variant_get(response, "(v)", &tmp);
                                gsize length;
        hdmi_pcmch_config = static_cast<std::string>(g_variant_get_string(tmp, &length));
                                g_variant_unref(tmp);
    }
    return std::make_tuple(result, hdmi_pcmch_config);
}

std::tuple<ErrorCode, int32_t> PropertiesHandler::readSpdifDDPLfe() {
    ErrorCode result = ADK_SI_OK;
    GVariant * response = nullptr;
    int32_t spdif_ddplfe;
    std::tie(result, response) = dbus_->propertyGet(
        adk::dbus::kSpdifConfigService,
                adk::dbus::kStreamConfigObjPath,
                g_variant_new("(ss)",
            adk::dbus::kDdpConfigIface,
            "LfeOn"));

    if (result == ADK_SI_OK && response) {
        GVariant *tmp;
        g_variant_get(response, "(v)", &tmp);
                                spdif_ddplfe = g_variant_get_int32(tmp);
                                g_variant_unref(tmp);
    }
    return std::make_tuple(result, spdif_ddplfe);
}

std::tuple<ErrorCode, int32_t> PropertiesHandler::readSpdifDDPDualMono() {
    ErrorCode result = ADK_SI_OK;
    GVariant * response = nullptr;
    int32_t spdif_ddpdual_mono;
    std::tie(result, response) = dbus_->propertyGet(
        adk::dbus::kSpdifConfigService,
                adk::dbus::kStreamConfigObjPath,
                g_variant_new("(ss)",
            adk::dbus::kDdpConfigIface,
            "DualMono"));

    if (result == ADK_SI_OK && response) {
        GVariant *tmp;
        g_variant_get(response, "(v)", &tmp);
                                spdif_ddpdual_mono = g_variant_get_int32(tmp);
                                g_variant_unref(tmp);
    }
    return std::make_tuple(result, spdif_ddpdual_mono);
}

std::tuple<ErrorCode, int32_t> PropertiesHandler::readHdmiDDPDualMono() {
    ErrorCode result = ADK_SI_OK;
    GVariant * response = nullptr;
    int32_t hdmi_ddpdual_mono;
    std::tie(result, response) = dbus_->propertyGet(
        adk::dbus::kHdmiConfigService,
                adk::dbus::kStreamConfigObjPath,
                g_variant_new("(ss)",
            adk::dbus::kDdpConfigIface,
            "DualMono"));

    if (result == ADK_SI_OK && response) {
        GVariant *tmp;
        g_variant_get(response, "(v)", &tmp);
                                hdmi_ddpdual_mono = g_variant_get_int32(tmp);
                                g_variant_unref(tmp);
    }
    return std::make_tuple(result, hdmi_ddpdual_mono);
}

std::tuple<ErrorCode, std::vector<int32_t>> PropertiesHandler::readHdmiDDPDrcmode() {
    ErrorCode result = ADK_SI_OK;
    GVariant * response = nullptr;
    std::vector<int32_t> hdmi_ddpdrcmode;
    std::tie(result, response) = dbus_->propertyGet(
        adk::dbus::kHdmiConfigService,
                adk::dbus::kStreamConfigObjPath,
                g_variant_new("(ss)",
            adk::dbus::kDdpConfigIface,
            "DrcMode"));

    if (result == ADK_SI_OK && response) {
        GVariant *tmp;
        g_variant_get(response, "(v)", &tmp);
                        GVariantIter property_iter;
        g_variant_iter_init(&property_iter, tmp);
        hdmi_ddpdrcmode = dbus_->parseArrayOfInt32(property_iter);
                        g_variant_unref(tmp);
    }
    return std::make_tuple(result, hdmi_ddpdrcmode);
}

ErrorCode PropertiesHandler::updateHdmiDDPDrcmode(
    std::vector<int32_t> hdmi_ddpdrcmode) {
        GVariantBuilder hdmi_ddpdrcmode_builder;
    g_variant_builder_init(&hdmi_ddpdrcmode_builder, G_VARIANT_TYPE_ARRAY);
    for (auto &i : hdmi_ddpdrcmode) {
                g_variant_builder_add(&hdmi_ddpdrcmode_builder, "i", i);
            }
    
    ErrorCode result = ADK_SI_OK;
    GVariant * response = nullptr;
    std::tie(result, response) = dbus_->propertySet(
        adk::dbus::kHdmiConfigService,
                adk::dbus::kStreamConfigObjPath,
                g_variant_new("(ssv)",
            adk::dbus::kDdpConfigIface,
            "DrcMode",
                        g_variant_new("ai", &hdmi_ddpdrcmode)
            ));
    return result;
}
std::tuple<ErrorCode, uint32_t> PropertiesHandler::readSpdifPCMsamplingRate() {
    ErrorCode result = ADK_SI_OK;
    GVariant * response = nullptr;
    uint32_t spdif_pcmsampling_rate;
    std::tie(result, response) = dbus_->propertyGet(
        adk::dbus::kSpdifConfigService,
                adk::dbus::kStreamConfigObjPath,
                g_variant_new("(ss)",
            adk::dbus::kPcmConfigIface,
            "SamplingRate"));

    if (result == ADK_SI_OK && response) {
        GVariant *tmp;
        g_variant_get(response, "(v)", &tmp);
                                spdif_pcmsampling_rate = g_variant_get_uint32(tmp);
                                g_variant_unref(tmp);
    }
    return std::make_tuple(result, spdif_pcmsampling_rate);
}

std::tuple<ErrorCode, std::string> PropertiesHandler::readHdmiMATStreamtype() {
    ErrorCode result = ADK_SI_OK;
    GVariant * response = nullptr;
    std::string hdmi_matstreamtype;
    std::tie(result, response) = dbus_->propertyGet(
        adk::dbus::kHdmiConfigService,
                adk::dbus::kStreamConfigObjPath,
                g_variant_new("(ss)",
            adk::dbus::kMatConfigIface,
            "StreamType"));

    if (result == ADK_SI_OK && response) {
        GVariant *tmp;
        g_variant_get(response, "(v)", &tmp);
                                gsize length;
        hdmi_matstreamtype = static_cast<std::string>(g_variant_get_string(tmp, &length));
                                g_variant_unref(tmp);
    }
    return std::make_tuple(result, hdmi_matstreamtype);
}

std::tuple<ErrorCode, uint32_t> PropertiesHandler::readSpdifDecSamplFreq() {
    ErrorCode result = ADK_SI_OK;
    GVariant * response = nullptr;
    uint32_t spdif_dec_sampl_freq;
    std::tie(result, response) = dbus_->propertyGet(
        adk::dbus::kSpdifConfigService,
                adk::dbus::kStreamConfigObjPath,
                g_variant_new("(ss)",
            adk::dbus::kStreamConfigIface,
            "DecSamplFreq"));

    if (result == ADK_SI_OK && response) {
        GVariant *tmp;
        g_variant_get(response, "(v)", &tmp);
                                spdif_dec_sampl_freq = g_variant_get_uint32(tmp);
                                g_variant_unref(tmp);
    }
    return std::make_tuple(result, spdif_dec_sampl_freq);
}

std::tuple<ErrorCode, uint32_t> PropertiesHandler::readHdmiMATFbbch() {
    ErrorCode result = ADK_SI_OK;
    GVariant * response = nullptr;
    uint32_t hdmi_matfbbch;
    std::tie(result, response) = dbus_->propertyGet(
        adk::dbus::kHdmiConfigService,
                adk::dbus::kStreamConfigObjPath,
                g_variant_new("(ss)",
            adk::dbus::kMatConfigIface,
            "FbbCh"));

    if (result == ADK_SI_OK && response) {
        GVariant *tmp;
        g_variant_get(response, "(v)", &tmp);
                                hdmi_matfbbch = g_variant_get_uint32(tmp);
                                g_variant_unref(tmp);
    }
    return std::make_tuple(result, hdmi_matfbbch);
}

std::tuple<ErrorCode, uint32_t> PropertiesHandler::readSpdifMATFbach() {
    ErrorCode result = ADK_SI_OK;
    GVariant * response = nullptr;
    uint32_t spdif_matfbach;
    std::tie(result, response) = dbus_->propertyGet(
        adk::dbus::kSpdifConfigService,
                adk::dbus::kStreamConfigObjPath,
                g_variant_new("(ss)",
            adk::dbus::kMatConfigIface,
            "FbaCh"));

    if (result == ADK_SI_OK && response) {
        GVariant *tmp;
        g_variant_get(response, "(v)", &tmp);
                                spdif_matfbach = g_variant_get_uint32(tmp);
                                g_variant_unref(tmp);
    }
    return std::make_tuple(result, spdif_matfbach);
}

std::tuple<ErrorCode, std::string> PropertiesHandler::readSpdifMATStreamtype() {
    ErrorCode result = ADK_SI_OK;
    GVariant * response = nullptr;
    std::string spdif_matstreamtype;
    std::tie(result, response) = dbus_->propertyGet(
        adk::dbus::kSpdifConfigService,
                adk::dbus::kStreamConfigObjPath,
                g_variant_new("(ss)",
            adk::dbus::kMatConfigIface,
            "StreamType"));

    if (result == ADK_SI_OK && response) {
        GVariant *tmp;
        g_variant_get(response, "(v)", &tmp);
                                gsize length;
        spdif_matstreamtype = static_cast<std::string>(g_variant_get_string(tmp, &length));
                                g_variant_unref(tmp);
    }
    return std::make_tuple(result, spdif_matstreamtype);
}

std::tuple<ErrorCode, std::vector<int32_t>> PropertiesHandler::readSpdifDDPDrcmode() {
    ErrorCode result = ADK_SI_OK;
    GVariant * response = nullptr;
    std::vector<int32_t> spdif_ddpdrcmode;
    std::tie(result, response) = dbus_->propertyGet(
        adk::dbus::kSpdifConfigService,
                adk::dbus::kStreamConfigObjPath,
                g_variant_new("(ss)",
            adk::dbus::kDdpConfigIface,
            "DrcMode"));

    if (result == ADK_SI_OK && response) {
        GVariant *tmp;
        g_variant_get(response, "(v)", &tmp);
                        GVariantIter property_iter;
        g_variant_iter_init(&property_iter, tmp);
        spdif_ddpdrcmode = dbus_->parseArrayOfInt32(property_iter);
                        g_variant_unref(tmp);
    }
    return std::make_tuple(result, spdif_ddpdrcmode);
}

ErrorCode PropertiesHandler::updateSpdifDDPDrcmode(
    std::vector<int32_t> spdif_ddpdrcmode) {
        GVariantBuilder spdif_ddpdrcmode_builder;
    g_variant_builder_init(&spdif_ddpdrcmode_builder, G_VARIANT_TYPE_ARRAY);
    for (auto &i : spdif_ddpdrcmode) {
                g_variant_builder_add(&spdif_ddpdrcmode_builder, "i", i);
            }
    
    ErrorCode result = ADK_SI_OK;
    GVariant * response = nullptr;
    std::tie(result, response) = dbus_->propertySet(
        adk::dbus::kSpdifConfigService,
                adk::dbus::kStreamConfigObjPath,
                g_variant_new("(ssv)",
            adk::dbus::kDdpConfigIface,
            "DrcMode",
                        g_variant_new("ai", &spdif_ddpdrcmode)
            ));
    return result;
}


MethodsHandler::MethodsHandler(Dbus *dbus) : dbus_(dbus) {
    dbus_->setPropertiesChangedListener(
        std::bind(&MethodsHandler::interfacesAddedCb, this,
        std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
}

void MethodsHandler::interfacesAddedCb(const std::string &obj_path,
    const std::string &iface_name, GVariantIter * /*iter*/) {
    g_print("MethodsHandler::interfacesAddedCb \n");

    bool obj_id_map_changed = false;
    std::lock_guard<std::mutex> lock(mutex_);
        if (iface_name == std::string(adk::dbus::kStreamConfigIface)) {
                            }
    
    if (obj_id_map_changed) {
        for (auto &f : obj_id_map_changed_listeners_) {
            f(obj_id_map_);
        }
    }
}

ErrorCode
MethodsHandler::hdmiDecodeRestart(
        std::string
        & in_arg) {
        GVariantBuilder input_builder;
    g_variant_builder_init(&input_builder, G_VARIANT_TYPE("(s)"));

                        g_variant_builder_add(&input_builder, "s", in_arg.c_str());
                
    ErrorCode result = ADK_SI_OK;
    GVariant *response = nullptr;
    std::tie(result, response) = dbus_->gdbusMethodCall(adk::dbus::kHdmiConfigService,
                adk::dbus::kStreamConfigObjPath,
                adk::dbus::kStreamConfigIface,
        "DecodeRestart",
                g_variant_builder_end(&input_builder)
        );

            return result;
        }

SignalsHandler::SignalsHandler(Dbus *dbus) : dbus_(dbus) {
        dbus_->setHdmiDetectedFormatListener(
        std::bind(&SignalsHandler::callHdmiDetectedFormatListeners, this,
        std::placeholders::_1, std::placeholders::_2));
        dbus_->setSpdifDetectedFormatListener(
        std::bind(&SignalsHandler::callSpdifDetectedFormatListeners, this,
        std::placeholders::_1, std::placeholders::_2));
    }

void SignalsHandler::callHdmiDetectedFormatListeners(const std::string &obj_path, GVariant* response) {
    g_print("SignalsHandler::callHdmiDetectedFormatListeners \n");
        if (!g_variant_is_of_type(response, (const GVariantType *)"(s)")) {
        return;
    }
    
                            char * hdmi_detected_format_out;
        g_variant_get(response, "(s)", &hdmi_detected_format_out);
            for (auto &f : hdmi_detected_format_listeners_) {
        f(hdmi_detected_format_out, obj_path);
    }
    
}
void SignalsHandler::callSpdifDetectedFormatListeners(const std::string &obj_path, GVariant* response) {
    g_print("SignalsHandler::callSpdifDetectedFormatListeners \n");
        if (!g_variant_is_of_type(response, (const GVariantType *)"(s)")) {
        return;
    }
    
                            char * spdif_detected_format_out;
        g_variant_get(response, "(s)", &spdif_detected_format_out);
            for (auto &f : spdif_detected_format_listeners_) {
        f(spdif_detected_format_out, obj_path);
    }
    
}
}  // namespace adk