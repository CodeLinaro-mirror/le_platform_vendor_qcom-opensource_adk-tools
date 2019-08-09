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

SourceSelectionHandler::SourceSelectionHandler(Dbus *dbus)
    : dbus_(dbus) {
    dbus_->setAudiomanagerDeviceControllerListener(
        [this](GVariantIter *response_iter) -> void {
            SourceSelection attr =
                processAudiomanagerDeviceControllerResponse(response_iter);
            for (auto &f : listeners_) {
                f(attr);
            }
        });
    readProperties();
}

void SourceSelectionHandler::readProperties() {
    GVariant *audiomanager_device_controller_response = dbus_->propertiesGetAll(
        adk::dbus::kAudiomanagerService,
        adk::dbus::kAudiomanagerDeviceControllerObjPath,
        g_variant_new("(s)", adk::dbus::kAudiomanagerDeviceControllerIface));
    if (audiomanager_device_controller_response) {
        GVariantIter *iter;
        g_variant_get(audiomanager_device_controller_response, "(a{sv})", &iter);
        processAudiomanagerDeviceControllerResponse(iter);
    }
}

SourceSelection
SourceSelectionHandler::processAudiomanagerDeviceControllerResponse(
    GVariantIter *response_iter) {
    g_print(
        "SourceSelectionHandler::processAudiomanagerDeviceControllerResponse \n");
    char *key;
    GVariant *tmp = nullptr;

    std::lock_guard<std::mutex> lock(mutex_);
    attr_.clearChangedValues();

    while (g_variant_iter_loop(response_iter, "{sv}", &key, &tmp)) {
        if (std::string(key) == "CurrentSource") {
            gsize length;
            attr_.setActiveSource(
                static_cast<std::string>(g_variant_get_string(tmp, &length)));
        }
        if (std::string(key) == "AvailableSources") {
            GVariantIter available_sources_iter;
            g_variant_iter_init(&available_sources_iter, tmp);
            attr_.setAvailableSources(
                dbus_->parseArrayOfString(available_sources_iter));
        }
    }
    if (tmp) {
        g_variant_unref(tmp);
    }

    return attr_;
}

void SourceSelectionHandler::updateActiveSource(
    const std::string &active_source) {
    dbus_->propertySet(
        adk::dbus::kAudiomanagerService,
        adk::dbus::kAudiomanagerDeviceControllerObjPath,
        g_variant_new("(ssv)", adk::dbus::kAudiomanagerDeviceControllerIface,
            "CurrentSource",
            g_variant_new("s", active_source.c_str())));
}

EqualizerSettingHandler::EqualizerSettingHandler(Dbus *dbus)
    : dbus_(dbus) {
    dbus_->setAudiomanagerPresetreverbListener(
        [this](GVariantIter *response_iter) -> void {
            EqualizerSetting attr =
                processAudiomanagerPresetreverbResponse(response_iter);
            for (auto &f : listeners_) {
                f(attr);
            }
        });

    dbus_->setAudiomanagerEqualizerListener(
        [this](GVariantIter *response_iter) -> void {
            EqualizerSetting attr =
                processAudiomanagerEqualizerResponse(response_iter);
            for (auto &f : listeners_) {
                f(attr);
            }
        });
    readProperties();
}

void EqualizerSettingHandler::readProperties() {
    GVariant *audiomanager_presetreverb_response = dbus_->propertiesGetAll(
        adk::dbus::kAudiomanagerService,
        adk::dbus::kEffects28550051741838317939398820216521319727ObjPath,
        g_variant_new("(s)", adk::dbus::kAudiomanagerPresetreverbIface));
    if (audiomanager_presetreverb_response) {
        GVariantIter *iter;
        g_variant_get(audiomanager_presetreverb_response, "(a{sv})", &iter);
        processAudiomanagerPresetreverbResponse(iter);
    }
    GVariant *audiomanager_equalizer_response = dbus_->propertiesGetAll(
        adk::dbus::kAudiomanagerService,
        adk::dbus::kEffects2698691200164124579377530216521319727ObjPath,
        g_variant_new("(s)", adk::dbus::kAudiomanagerEqualizerIface));
    if (audiomanager_equalizer_response) {
        GVariantIter *iter;
        g_variant_get(audiomanager_equalizer_response, "(a{sv})", &iter);
        processAudiomanagerEqualizerResponse(iter);
    }
}

EqualizerSetting
EqualizerSettingHandler::processAudiomanagerPresetreverbResponse(
    GVariantIter *response_iter) {
    g_print(
        "EqualizerSettingHandler::processAudiomanagerPresetreverbResponse \n");
    char *key;
    GVariant *tmp = nullptr;

    std::lock_guard<std::mutex> lock(mutex_);
    attr_.clearChangedValues();

    while (g_variant_iter_loop(response_iter, "{sv}", &key, &tmp)) {
        if (std::string(key) == "CurrentPreset") {
            gsize length;
            attr_.setCurrentPreset(
                static_cast<std::string>(g_variant_get_string(tmp, &length)));
        }
    }
    if (tmp) {
        g_variant_unref(tmp);
    }

    return attr_;
}

EqualizerSetting EqualizerSettingHandler::processAudiomanagerEqualizerResponse(
    GVariantIter *response_iter) {
    g_print("EqualizerSettingHandler::processAudiomanagerEqualizerResponse \n");
    char *key;
    GVariant *tmp = nullptr;

    std::lock_guard<std::mutex> lock(mutex_);
    attr_.clearChangedValues();

    while (g_variant_iter_loop(response_iter, "{sv}", &key, &tmp)) {
        if (std::string(key) == "Property") {
            GVariantIter property_iter;
            g_variant_iter_init(&property_iter, tmp);
            attr_.setProperty(dbus_->parseEqualizerProperty(property_iter));
        }
    }
    if (tmp) {
        g_variant_unref(tmp);
    }

    return attr_;
}

void EqualizerSettingHandler::updateCurrentPreset(
    const std::string &current_preset) {
    dbus_->propertySet(
        adk::dbus::kAudiomanagerService,
        adk::dbus::kEffects28550051741838317939398820216521319727ObjPath,
        g_variant_new("(ssv)", adk::dbus::kAudiomanagerPresetreverbIface,
            "CurrentPreset",
            g_variant_new("s", current_preset.c_str())));
}

EffectsStatusHandler::EffectsStatusHandler(Dbus *dbus)
    : dbus_(dbus) {
    dbus_->setAudiomanagerPresetreverbListener(
        [this](GVariantIter *response_iter) -> void {
            EffectsStatus attr =
                processAudiomanagerPresetreverbResponse(response_iter);
            for (auto &f : listeners_) {
                f(attr);
            }
        });

    dbus_->setAudiomanagerBassboostListener(
        [this](GVariantIter *response_iter) -> void {
            EffectsStatus attr =
                processAudiomanagerBassboostResponse(response_iter);
            for (auto &f : listeners_) {
                f(attr);
            }
        });
    readProperties();
}

void EffectsStatusHandler::readProperties() {
    GVariant *audiomanager_presetreverb_response = dbus_->propertiesGetAll(
        adk::dbus::kAudiomanagerService,
        adk::dbus::kEffects28550051741838317939398820216521319727ObjPath,
        g_variant_new("(s)", adk::dbus::kAudiomanagerPresetreverbIface));
    if (audiomanager_presetreverb_response) {
        GVariantIter *iter;
        g_variant_get(audiomanager_presetreverb_response, "(a{sv})", &iter);
        processAudiomanagerPresetreverbResponse(iter);
    }
    GVariant *audiomanager_bassboost_response = dbus_->propertiesGetAll(
        adk::dbus::kAudiomanagerService,
        adk::dbus::kEffects743083044550518559381340216521319727ObjPath,
        g_variant_new("(s)", adk::dbus::kAudiomanagerBassboostIface));
    if (audiomanager_bassboost_response) {
        GVariantIter *iter;
        g_variant_get(audiomanager_bassboost_response, "(a{sv})", &iter);
        processAudiomanagerBassboostResponse(iter);
    }
}

EffectsStatus EffectsStatusHandler::processAudiomanagerPresetreverbResponse(
    GVariantIter *response_iter) {
    g_print("EffectsStatusHandler::processAudiomanagerPresetreverbResponse \n");
    char *key;
    GVariant *tmp = nullptr;

    std::lock_guard<std::mutex> lock(mutex_);
    attr_.clearChangedValues();

    while (g_variant_iter_loop(response_iter, "{sv}", &key, &tmp)) {
        if (std::string(key) == "Enabled") {
            attr_.setPresetReverbStatus(g_variant_get_boolean(tmp));
        }
    }
    if (tmp) {
        g_variant_unref(tmp);
    }

    return attr_;
}

EffectsStatus EffectsStatusHandler::processAudiomanagerBassboostResponse(
    GVariantIter *response_iter) {
    g_print("EffectsStatusHandler::processAudiomanagerBassboostResponse \n");
    char *key;
    GVariant *tmp = nullptr;

    std::lock_guard<std::mutex> lock(mutex_);
    attr_.clearChangedValues();

    while (g_variant_iter_loop(response_iter, "{sv}", &key, &tmp)) {
        if (std::string(key) == "Enabled") {
            attr_.setBassboostStatus(g_variant_get_boolean(tmp));
        }
    }
    if (tmp) {
        g_variant_unref(tmp);
    }

    return attr_;
}

void EffectsStatusHandler::updatePresetReverbStatus(
    const bool &preset_reverb_status) {
    dbus_->propertySet(
        adk::dbus::kAudiomanagerService,
        adk::dbus::kEffects28550051741838317939398820216521319727ObjPath,
        g_variant_new(
            "(ssv)", adk::dbus::kAudiomanagerPresetreverbIface, "Enabled",
            g_variant_new("b", static_cast<uint8_t>(preset_reverb_status))));
}

void EffectsStatusHandler::updateBassboostStatus(const bool &bassboost_status) {
    dbus_->propertySet(
        adk::dbus::kAudiomanagerService,
        adk::dbus::kEffects743083044550518559381340216521319727ObjPath,
        g_variant_new(
            "(ssv)", adk::dbus::kAudiomanagerBassboostIface, "Enabled",
            g_variant_new("b", static_cast<uint8_t>(bassboost_status))));
}

}  // namespace adk