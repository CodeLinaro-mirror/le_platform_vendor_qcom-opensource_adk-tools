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
#include <csignal>
#include <cstring>
#include <functional>
#include <string>
#include <unordered_set>

#include "autogen/adk_system_interface.h"
#include "autogen/attribute_classes.h"
#include "autogen/attribute_strings.h"

using namespace adk;

void printAudiomanagerProperty(EqualizerProperty prop) {
    std::unordered_set<std::string> changed_values = prop.getChangedValues();
    g_print("printAudiomanagerproperty: equalizer number of bands: %d \n",
        prop.getNoOfBands());

    std::vector<int32_t> center_frequency = prop.getCenterFrq();
    for (auto &i : center_frequency) {
        g_print("printAudiomanagerproperty: center_frequency : %d \n", i);
    }

    std::vector<int16_t> band_level = prop.getCurBand();
    for (auto &i : band_level) {
        g_print("printAudiomanagerproperty: band_level : %d \n", i);
    }

    g_print("printAudiomanagerproperty: min band level : %d \n",
        prop.getMinBandLevel());
    g_print("printAudiomanagerproperty: max band level : %d \n",
        prop.getMaxBandLevel());
}

void sourceSelectionNotification(SourceSelection attr) {
    g_print("sourceSelectionNotification \n");
    std::unordered_set<std::string> changed_values = attr.getChangedValues();
    if (changed_values.find(std::string(kActiveSource)) != changed_values.end()) {
        std::string active_source = attr.getActiveSource();
        g_print("Active source changed: %s \n", active_source.c_str());
    }
    if (changed_values.find(std::string(kAvailableSources)) != changed_values.end()) {
        std::vector<std::string> available_sources = attr.getAvailableSources();
        for (auto &it : available_sources) {
            g_print("Available sources item: %s \n", it.c_str());
        }
    }
}

void effectsStatusNotification(EffectsStatus attr) {
    g_print("effectsStatusNotification \n");
    std::unordered_set<std::string> changed_values = attr.getChangedValues();
    if (changed_values.find(std::string(kBassboostStatus)) != changed_values.end()) {
        g_print("Bassboost status changed: %s \n",
            (attr.getBassboostStatus() ? "true" : "false"));
    }
    if (changed_values.find(std::string(kPresetReverbStatus)) != changed_values.end()) {
        g_print("PresetReverb status changed: %s \n",
            (attr.getPresetReverbStatus() ? "true" : "false"));
    }
}

void equalizerPresetNotification(EqualizerSetting attr) {
    g_print("equalizerPresetNotification \n");
    std::unordered_set<std::string> changed_values = attr.getChangedValues();
    if (changed_values.find(std::string(kCurrentPreset)) != changed_values.end()) {
        std::string current_preset = attr.getCurrentPreset();
        g_print("Equalizer current preset changed : %s \n",
            current_preset.c_str());
    }
    if (changed_values.find(std::string(kProperty)) != changed_values.end()) {
        g_print("Equalizer Property changed \n");
        printAudiomanagerProperty(attr.getProperty());
    }
}

bool startAdkSystemInterface() {
    g_print("startAdkSystemInterface");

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

    InterfaceHandlers handlers = adk_si.getHandlers();

    /*
    std::vector<EffectsEffectsInfo> supported_effects =
        handlers.supported_effects_handler->listEffects();

    for (auto &it : supported_effects) {
        std::string uuid = it.getEffectUuid();
        std::string name = it.getEffectName();
        g_print("startAdkSystemInterface name : %s \n", uuid.c_str());
        g_print("startAdkSystemInterface uuid : %s \n", name.c_str());
    }
    */

    SourceSelectionHandlerPtr source_selection_handler =
        handlers.source_selection_handler;

    source_selection_handler->setSourceSelectionListener(
        std::bind(&sourceSelectionNotification, std::placeholders::_1));
    std::string active_source = source_selection_handler->readActiveSource();
    g_print("startAdkSystemInterface: active source : %s \n",
        active_source.c_str());

    std::vector<std::string> available_sources =
        source_selection_handler->readAvailableSources();

    if (!available_sources.empty()) {
        for (auto &it : available_sources) {
            g_print("startAdkSystemInterface: available sources : %s \n", it.c_str());
        }
        std::string set_source = available_sources[1];
        source_selection_handler->updateActiveSource(set_source);
    }

    EffectsStatusHandlerPtr effects_status_handler =
        handlers.effects_status_handler;

    effects_status_handler->setEffectsStatusListener(
        std::bind(&effectsStatusNotification, std::placeholders::_1));
    bool bassboost_status = effects_status_handler->readBassboostStatus();
    g_print("startAdkSystemInterface: Bassboost status: %s \n",
        (bassboost_status ? "true" : "false"));
    bool presetreverb_status = effects_status_handler->readPresetReverbStatus();
    g_print("startAdkSystemInterface: Bassboost status: %s \n",
        (presetreverb_status ? "true" : "false"));

    effects_status_handler->updateBassboostStatus(!bassboost_status);
    effects_status_handler->updatePresetReverbStatus(!presetreverb_status);

    source_selection_handler->updateActiveSource("linein");

    EqualizerSettingHandlerPtr equalizer_property_handler =
        handlers.equalizer_setting_handler;

    equalizer_property_handler->setEqualizerSettingListener(
        std::bind(&equalizerPresetNotification, std::placeholders::_1));

    std::string current_preset = equalizer_property_handler->readCurrentPreset();
    g_print("startAdkSystemInterface: equalizer current preset: %s \n",
        current_preset.c_str());

    EqualizerProperty property = equalizer_property_handler->readProperty();
    printAudiomanagerProperty(property);

    /*
    SetCustomEqualizerPropertyHandlerPtr set_custom_equalizer_property_handler =
        handlers.set_custom_equalizer_property_handler;

    std::vector<int16_t> property_vector;
    for (int i = 0; i < 5; i++) {
        property_vector.emplace_back(i * 4);
    }
    set_custom_equalizer_property_handler->setCustomProperty(property_vector);
    */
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
