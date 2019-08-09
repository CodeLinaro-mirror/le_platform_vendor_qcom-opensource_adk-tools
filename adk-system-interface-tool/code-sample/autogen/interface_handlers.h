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
#include <unordered_map>
#include <vector>

// #include "adk_ipc.h"
#include "attribute_classes.h"
#include "internal_api/dbus.h"

namespace adk {

class SourceSelectionHandler {
 public:
    explicit SourceSelectionHandler(Dbus *dbus);
    ~SourceSelectionHandler() = default;

    std::string readActiveSource() { return attr_.getActiveSource(); }
    void updateActiveSource(const std::string &active_source);
    std::vector<std::string> readAvailableSources() {
        return attr_.getAvailableSources();
    }

    void setSourceSelectionListener(
        const std::function<void(const SourceSelection &)> &listener) {
        listeners_.emplace_back(listener);
    }

    SourceSelection getAllAttributes() { return attr_; }

 private:
    void readProperties();
    SourceSelection
    processAudiomanagerDeviceControllerResponse(GVariantIter *response_iter);

 private:
    std::vector<std::function<void(const SourceSelection &)>> listeners_;

    SourceSelection attr_;
    Dbus *dbus_;

    std::mutex mutex_;
};

class EqualizerSettingHandler {
 public:
    explicit EqualizerSettingHandler(Dbus *dbus);
    ~EqualizerSettingHandler() = default;

    std::string readCurrentPreset() { return attr_.getCurrentPreset(); }
    void updateCurrentPreset(const std::string &current_preset);
    EqualizerProperty readProperty() { return attr_.getProperty(); }

    void setEqualizerSettingListener(
        const std::function<void(const EqualizerSetting &)> &listener) {
        listeners_.emplace_back(listener);
    }

    EqualizerSetting getAllAttributes() { return attr_; }

 private:
    void readProperties();
    EqualizerSetting
    processAudiomanagerPresetreverbResponse(GVariantIter *response_iter);
    EqualizerSetting
    processAudiomanagerEqualizerResponse(GVariantIter *response_iter);

 private:
    std::vector<std::function<void(const EqualizerSetting &)>> listeners_;

    EqualizerSetting attr_;
    Dbus *dbus_;

    std::mutex mutex_;
};

class EffectsStatusHandler {
 public:
    explicit EffectsStatusHandler(Dbus *dbus);
    ~EffectsStatusHandler() = default;

    bool readPresetReverbStatus() { return attr_.getPresetReverbStatus(); }
    void updatePresetReverbStatus(const bool &preset_reverb_status);
    bool readBassboostStatus() { return attr_.getBassboostStatus(); }
    void updateBassboostStatus(const bool &bassboost_status);

    void setEffectsStatusListener(
        const std::function<void(const EffectsStatus &)> &listener) {
        listeners_.emplace_back(listener);
    }

    EffectsStatus getAllAttributes() { return attr_; }

 private:
    void readProperties();
    EffectsStatus
    processAudiomanagerPresetreverbResponse(GVariantIter *response_iter);
    EffectsStatus
    processAudiomanagerBassboostResponse(GVariantIter *response_iter);

 private:
    std::vector<std::function<void(const EffectsStatus &)>> listeners_;

    EffectsStatus attr_;
    Dbus *dbus_;

    std::mutex mutex_;
};

class MethodsHandler {
 public:
    explicit MethodsHandler(Dbus *dbus)
        : dbus_{dbus} {}
    ~MethodsHandler() = default;

 private:
    Dbus *dbus_;
};

}  // namespace adk

#endif  // AUTOGEN_INTERNAL_API_INTERFACE_HANDLERS_H_