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

PropertiesHandler::PropertiesHandler(Dbus *dbus)
    : dbus_(dbus) {
    dbus_->setPropertiesChangedListener(
        std::bind(&PropertiesHandler::propertiesChangedCb, this,
            std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
    readProperties();
}

void PropertiesHandler::propertiesChangedCb(const std::string &obj_path,
    const std::string &iface_name, GVariantIter *iter) {
    g_print("PropertiesHandler::propertiesChangedCb \n");
    if (iface_name == std::string(adk::dbus::kStreamConfigIface)) {
        processStreamConfigIfaceResponse(obj_path, iter);
        return;
    }
}

void PropertiesHandler::readProperties() {
    g_print("PropertiesHandler::readProperties\n");
    GVariant *hdmi_config_stream_config_response = dbus_->propertiesGetAll(
        adk::dbus::kHdmiConfigService,
        adk::dbus::kStreamConfigObjPath,
        g_variant_new("(s)", adk::dbus::kStreamConfigIface));

    if (hdmi_config_stream_config_response) {
        GVariantIter *iter;
        g_variant_get(hdmi_config_stream_config_response, "(a{sv})", &iter);
        processStreamConfigIfaceResponse("/com/qti/loopback/stream/config", iter);
    }
}

void PropertiesHandler::processStreamConfigIfaceResponse(
    const std::string &obj_path, GVariantIter *iter) {
    g_print("PropertiesHandler::processKStreamConfigIfaceResponse obj_path: %s \n", obj_path.c_str());
    char *key;
    GVariant *tmp = nullptr;
    std::unordered_set<std::string> changed_properties;
    bool obj_id_map_changed = false;

    std::lock_guard<std::mutex> lock(mutex_);

    while (g_variant_iter_loop(iter, "{sv}", &key, &tmp)) {
        if (std::string(key) == "DecChConfig") {
            std::unordered_set<std::string> obj_paths = obj_id_map_[std::string(adk::kHdmiDecoderChConfig)];
            if (obj_paths.find(obj_path) == obj_paths.end()) {
                obj_paths.emplace(obj_path);
                obj_id_map_[std::string(adk::kHdmiDecoderChConfig)] == obj_paths;
                obj_id_map_changed = true;
            }
            hdmi_decoder_ch_config_ = g_variant_get_uint32(tmp);
            changed_properties.emplace(adk::kHdmiDecoderChConfig);
        }
        if (std::string(key) == "DecSamplFreq") {
            std::unordered_set<std::string> obj_paths = obj_id_map_[std::string(adk::kHdmiDecodedSamplFreq)];
            if (obj_paths.find(obj_path) == obj_paths.end()) {
                obj_paths.emplace(obj_path);
                obj_id_map_[std::string(adk::kHdmiDecodedSamplFreq)] == obj_paths;
                obj_id_map_changed = true;
            }
            hdmi_decoded_sampl_freq_ = g_variant_get_uint32(tmp);
            changed_properties.emplace(adk::kHdmiDecodedSamplFreq);
        }
    }

    if (tmp) {
        g_variant_unref(tmp);
    }
    for (auto &f : properties_changed_listeners_) {
        f(changed_properties, obj_path);
    }

    if (obj_id_map_changed) {
        for (auto &f : obj_id_map_changed_listeners_) {
            f(obj_id_map_);
        }
    }
}

void PropertiesHandler::updateHdmiDecoderChConfig(
    uint32_t hdmi_decoder_ch_config) {
    dbus_->propertySet(
        adk::dbus::kHdmiConfigService,
        adk::dbus::kStreamConfigObjPath,
        g_variant_new("(ssv)",
            adk::dbus::kStreamConfigIface,
            "DecChConfig",
            g_variant_new("u", hdmi_decoder_ch_config)));
}

MethodsHandler::MethodsHandler(Dbus *dbus)
    : dbus_(dbus) {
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
        std::unordered_set<std::string> obj_paths = obj_id_map_[std::string(adk::kHdmiDecoderRestart)];
        if (obj_paths.find(obj_path) == obj_paths.end()) {
            obj_paths.emplace(obj_path);
            obj_id_map_[std::string(adk::kHdmiDecoderRestart)] = obj_paths;
            obj_id_map_changed = true;
        }
    }

    if (obj_id_map_changed) {
        for (auto &f : obj_id_map_changed_listeners_) {
            f(obj_id_map_);
        }
    }
}

void MethodsHandler::hdmiDecoderRestart(
    std::string
        &in_arg) {
    GVariantBuilder input_builder;
    g_variant_builder_init(&input_builder, G_VARIANT_TYPE("(s)"));

    g_variant_builder_add(&input_builder, "s", in_arg.c_str());

    dbus_->gdbusMethodCall(adk::dbus::kHdmiConfigService,
        adk::dbus::kStreamConfigObjPath,
        adk::dbus::kStreamConfigIface,
        "DecodeRestart",
        g_variant_builder_end(&input_builder));
}

SignalsHandler::SignalsHandler(Dbus *dbus)
    : dbus_(dbus) {
    dbus_->setHdmiDetectedFormatListener(
        std::bind(&SignalsHandler::callHdmiDetectedFormatListeners, this,
            std::placeholders::_1, std::placeholders::_2));
}

void SignalsHandler::callHdmiDetectedFormatListeners(const std::string &obj_path, GVariant *response) {
    g_print("SignalsHandler::callHdmiDetectedFormatListeners \n");
    if (!g_variant_is_of_type(response, (const GVariantType *)"(s)")) {
        return;
    }

    char *hdmi_detected_format_out;
    g_variant_get(response, "(s)", &hdmi_detected_format_out);
    for (auto &f : hdmi_detected_format_listeners_) {
        f(hdmi_detected_format_out, obj_path);
    }
}
}  // namespace adk