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

#ifndef AUTOGEN_ATTRIBUTE_CLASSES_H_
#define AUTOGEN_ATTRIBUTE_CLASSES_H_

#include <string>
#include <unordered_set>
#include <vector>
#include "attribute_strings.h"

namespace adk {

class EqualizerProperty {
 public:
    EqualizerProperty() = default;
    ~EqualizerProperty() = default;

    uint16_t getNoOfBands() { return no_of_bands_; }

    void setNoOfBands(const uint16_t &no_of_bands) {
        no_of_bands_ = no_of_bands;
        changed_values_.emplace(kNoOfBands);
    }
    std::vector<int16_t> getCurBand() { return cur_band_; }

    void setCurBand(const std::vector<int16_t> &cur_band) {
        cur_band_ = cur_band;
        changed_values_.emplace(kCurBand);
    }
    int16_t getMaxBandLevel() { return max_band_level_; }

    void setMaxBandLevel(const int16_t &max_band_level) {
        max_band_level_ = max_band_level;
        changed_values_.emplace(kMaxBandLevel);
    }
    std::vector<int32_t> getCenterFrq() { return center_frq_; }

    void setCenterFrq(const std::vector<int32_t> &center_frq) {
        center_frq_ = center_frq;
        changed_values_.emplace(kCenterFrq);
    }
    int16_t getMinBandLevel() { return min_band_level_; }

    void setMinBandLevel(const int16_t &min_band_level) {
        min_band_level_ = min_band_level;
        changed_values_.emplace(kMinBandLevel);
    }

 public:
    void clearChangedValues() { changed_values_.clear(); }
    std::unordered_set<std::string> getChangedValues() { return changed_values_; }

 private:
    uint16_t no_of_bands_;
    std::vector<int16_t> cur_band_;
    int16_t max_band_level_;
    std::vector<int32_t> center_frq_;
    int16_t min_band_level_;

    std::unordered_set<std::string> changed_values_;
};

class SourceSelection {
 public:
    SourceSelection() = default;
    ~SourceSelection() = default;

    std::string getActiveSource() { return active_source_; }

    void setActiveSource(const std::string &active_source) {
        active_source_ = active_source;
        changed_values_.emplace(kActiveSource);
    }
    std::vector<std::string> getAvailableSources() { return available_sources_; }

    void setAvailableSources(const std::vector<std::string> &available_sources) {
        available_sources_ = available_sources;
        changed_values_.emplace(kAvailableSources);
    }

 public:
    void clearChangedValues() { changed_values_.clear(); }
    std::unordered_set<std::string> getChangedValues() { return changed_values_; }

 private:
    std::string active_source_;
    std::vector<std::string> available_sources_;

    std::unordered_set<std::string> changed_values_;
};

class EqualizerSetting {
 public:
    EqualizerSetting() = default;
    ~EqualizerSetting() = default;

    std::string getCurrentPreset() { return current_preset_; }

    void setCurrentPreset(const std::string &current_preset) {
        current_preset_ = current_preset;
        changed_values_.emplace(kCurrentPreset);
    }
    EqualizerProperty getProperty() { return property_; }

    void setProperty(const EqualizerProperty &property) {
        property_ = property;
        changed_values_.emplace(kProperty);
    }

 public:
    void clearChangedValues() { changed_values_.clear(); }
    std::unordered_set<std::string> getChangedValues() { return changed_values_; }

 private:
    std::string current_preset_;
    EqualizerProperty property_;

    std::unordered_set<std::string> changed_values_;
};

class EffectsStatus {
 public:
    EffectsStatus() = default;
    ~EffectsStatus() = default;

    bool getPresetReverbStatus() { return preset_reverb_status_; }

    void setPresetReverbStatus(const bool &preset_reverb_status) {
        preset_reverb_status_ = preset_reverb_status;
        changed_values_.emplace(kPresetReverbStatus);
    }
    bool getBassboostStatus() { return bassboost_status_; }

    void setBassboostStatus(const bool &bassboost_status) {
        bassboost_status_ = bassboost_status;
        changed_values_.emplace(kBassboostStatus);
    }

 public:
    void clearChangedValues() { changed_values_.clear(); }
    std::unordered_set<std::string> getChangedValues() { return changed_values_; }

 private:
    bool preset_reverb_status_;
    bool bassboost_status_;

    std::unordered_set<std::string> changed_values_;
};

}  // namespace adk
#endif  //  AUTOGEN_ATTRIBUTE_CLASSES_H_