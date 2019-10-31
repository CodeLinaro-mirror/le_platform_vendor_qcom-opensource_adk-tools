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

enum ErrorCode {
    ADK_SI_OK,
    ADK_SI_ERROR_FAILED,
    ADK_SI_ERROR_NO_SERVICE,
    ADK_SI_ERROR_NO_OBJECT,
    ADK_SI_ERROR_TIMEOUT
};


class PropertiesAttr {
 public:
    PropertiesAttr() = default;
    ~PropertiesAttr() = default;

        uint32_t getSpdifMATFbbch() {
        return spdif_matfbbch_;
    }
    void setSpdifMATFbbch(uint32_t spdif_matfbbch) {
        spdif_matfbbch_ = spdif_matfbbch;
        changed_properties_.emplace();
    }
        int32_t getSpdifDDPStreamType() {
        return spdif_ddpstream_type_;
    }
    void setSpdifDDPStreamType(int32_t spdif_ddpstream_type) {
        spdif_ddpstream_type_ = spdif_ddpstream_type;
        changed_properties_.emplace();
    }
        uint32_t getHdmiDecChConfig() {
        return hdmi_dec_ch_config_;
    }
    void setHdmiDecChConfig(uint32_t hdmi_dec_ch_config) {
        hdmi_dec_ch_config_ = hdmi_dec_ch_config;
        changed_properties_.emplace();
    }
        int32_t getHdmiDDPLfe() {
        return hdmi_ddplfe_;
    }
    void setHdmiDDPLfe(int32_t hdmi_ddplfe) {
        hdmi_ddplfe_ = hdmi_ddplfe;
        changed_properties_.emplace();
    }
        uint32_t getHdmiMATFbach() {
        return hdmi_matfbach_;
    }
    void setHdmiMATFbach(uint32_t hdmi_matfbach) {
        hdmi_matfbach_ = hdmi_matfbach;
        changed_properties_.emplace();
    }
        uint32_t getSpdifDecChConfig() {
        return spdif_dec_ch_config_;
    }
    void setSpdifDecChConfig(uint32_t spdif_dec_ch_config) {
        spdif_dec_ch_config_ = spdif_dec_ch_config;
        changed_properties_.emplace();
    }
        uint32_t getSpdifDDPCustomChMap() {
        return spdif_ddpcustom_ch_map_;
    }
    void setSpdifDDPCustomChMap(uint32_t spdif_ddpcustom_ch_map) {
        spdif_ddpcustom_ch_map_ = spdif_ddpcustom_ch_map;
        changed_properties_.emplace();
    }
        uint32_t getHdmiMATTrueHdSync() {
        return hdmi_mattrue_hd_sync_;
    }
    void setHdmiMATTrueHdSync(uint32_t hdmi_mattrue_hd_sync) {
        hdmi_mattrue_hd_sync_ = hdmi_mattrue_hd_sync;
        changed_properties_.emplace();
    }
        uint32_t getHdmiPCMsamplingRate() {
        return hdmi_pcmsampling_rate_;
    }
    void setHdmiPCMsamplingRate(uint32_t hdmi_pcmsampling_rate) {
        hdmi_pcmsampling_rate_ = hdmi_pcmsampling_rate;
        changed_properties_.emplace();
    }
        uint32_t getHdmiDDPCustomChMap() {
        return hdmi_ddpcustom_ch_map_;
    }
    void setHdmiDDPCustomChMap(uint32_t hdmi_ddpcustom_ch_map) {
        hdmi_ddpcustom_ch_map_ = hdmi_ddpcustom_ch_map;
        changed_properties_.emplace();
    }
        uint32_t getSpdifMATTrueHdSync() {
        return spdif_mattrue_hd_sync_;
    }
    void setSpdifMATTrueHdSync(uint32_t spdif_mattrue_hd_sync) {
        spdif_mattrue_hd_sync_ = spdif_mattrue_hd_sync;
        changed_properties_.emplace();
    }
        int32_t getHdmiDDPStreamType() {
        return hdmi_ddpstream_type_;
    }
    void setHdmiDDPStreamType(int32_t hdmi_ddpstream_type) {
        hdmi_ddpstream_type_ = hdmi_ddpstream_type;
        changed_properties_.emplace();
    }
        uint32_t getHdmiDecSamplFreq() {
        return hdmi_dec_sampl_freq_;
    }
    void setHdmiDecSamplFreq(uint32_t hdmi_dec_sampl_freq) {
        hdmi_dec_sampl_freq_ = hdmi_dec_sampl_freq;
        changed_properties_.emplace();
    }
        int32_t getHdmiDDPAudioCodingMode() {
        return hdmi_ddpaudio_coding_mode_;
    }
    void setHdmiDDPAudioCodingMode(int32_t hdmi_ddpaudio_coding_mode) {
        hdmi_ddpaudio_coding_mode_ = hdmi_ddpaudio_coding_mode;
        changed_properties_.emplace();
    }
        int32_t getSpdifDDPAudioCodingMode() {
        return spdif_ddpaudio_coding_mode_;
    }
    void setSpdifDDPAudioCodingMode(int32_t spdif_ddpaudio_coding_mode) {
        spdif_ddpaudio_coding_mode_ = spdif_ddpaudio_coding_mode;
        changed_properties_.emplace();
    }
        std::string getSpdifPCMChConfig() {
        return spdif_pcmch_config_;
    }
    void setSpdifPCMChConfig(std::string spdif_pcmch_config) {
        spdif_pcmch_config_ = spdif_pcmch_config;
        changed_properties_.emplace();
    }
        std::string getHdmiPCMChConfig() {
        return hdmi_pcmch_config_;
    }
    void setHdmiPCMChConfig(std::string hdmi_pcmch_config) {
        hdmi_pcmch_config_ = hdmi_pcmch_config;
        changed_properties_.emplace();
    }
        int32_t getSpdifDDPLfe() {
        return spdif_ddplfe_;
    }
    void setSpdifDDPLfe(int32_t spdif_ddplfe) {
        spdif_ddplfe_ = spdif_ddplfe;
        changed_properties_.emplace();
    }
        int32_t getSpdifDDPDualMono() {
        return spdif_ddpdual_mono_;
    }
    void setSpdifDDPDualMono(int32_t spdif_ddpdual_mono) {
        spdif_ddpdual_mono_ = spdif_ddpdual_mono;
        changed_properties_.emplace();
    }
        int32_t getHdmiDDPDualMono() {
        return hdmi_ddpdual_mono_;
    }
    void setHdmiDDPDualMono(int32_t hdmi_ddpdual_mono) {
        hdmi_ddpdual_mono_ = hdmi_ddpdual_mono;
        changed_properties_.emplace();
    }
        std::vector<int32_t> getHdmiDDPDrcmode() {
        return hdmi_ddpdrcmode_;
    }
    void setHdmiDDPDrcmode(std::vector<int32_t> hdmi_ddpdrcmode) {
        hdmi_ddpdrcmode_ = hdmi_ddpdrcmode;
        changed_properties_.emplace();
    }
        uint32_t getSpdifPCMsamplingRate() {
        return spdif_pcmsampling_rate_;
    }
    void setSpdifPCMsamplingRate(uint32_t spdif_pcmsampling_rate) {
        spdif_pcmsampling_rate_ = spdif_pcmsampling_rate;
        changed_properties_.emplace();
    }
        std::string getHdmiMATStreamtype() {
        return hdmi_matstreamtype_;
    }
    void setHdmiMATStreamtype(std::string hdmi_matstreamtype) {
        hdmi_matstreamtype_ = hdmi_matstreamtype;
        changed_properties_.emplace();
    }
        uint32_t getSpdifDecSamplFreq() {
        return spdif_dec_sampl_freq_;
    }
    void setSpdifDecSamplFreq(uint32_t spdif_dec_sampl_freq) {
        spdif_dec_sampl_freq_ = spdif_dec_sampl_freq;
        changed_properties_.emplace();
    }
        uint32_t getHdmiMATFbbch() {
        return hdmi_matfbbch_;
    }
    void setHdmiMATFbbch(uint32_t hdmi_matfbbch) {
        hdmi_matfbbch_ = hdmi_matfbbch;
        changed_properties_.emplace();
    }
        uint32_t getSpdifMATFbach() {
        return spdif_matfbach_;
    }
    void setSpdifMATFbach(uint32_t spdif_matfbach) {
        spdif_matfbach_ = spdif_matfbach;
        changed_properties_.emplace();
    }
        std::string getSpdifMATStreamtype() {
        return spdif_matstreamtype_;
    }
    void setSpdifMATStreamtype(std::string spdif_matstreamtype) {
        spdif_matstreamtype_ = spdif_matstreamtype;
        changed_properties_.emplace();
    }
        std::vector<int32_t> getSpdifDDPDrcmode() {
        return spdif_ddpdrcmode_;
    }
    void setSpdifDDPDrcmode(std::vector<int32_t> spdif_ddpdrcmode) {
        spdif_ddpdrcmode_ = spdif_ddpdrcmode;
        changed_properties_.emplace();
    }
    
    void clearChangedProperties() { changed_properties_.clear(); }
    std::unordered_set<std::string> getChangedProperties() { return changed_properties_; }

 private:
        uint32_t spdif_matfbbch_;
        int32_t spdif_ddpstream_type_;
        uint32_t hdmi_dec_ch_config_;
        int32_t hdmi_ddplfe_;
        uint32_t hdmi_matfbach_;
        uint32_t spdif_dec_ch_config_;
        uint32_t spdif_ddpcustom_ch_map_;
        uint32_t hdmi_mattrue_hd_sync_;
        uint32_t hdmi_pcmsampling_rate_;
        uint32_t hdmi_ddpcustom_ch_map_;
        uint32_t spdif_mattrue_hd_sync_;
        int32_t hdmi_ddpstream_type_;
        uint32_t hdmi_dec_sampl_freq_;
        int32_t hdmi_ddpaudio_coding_mode_;
        int32_t spdif_ddpaudio_coding_mode_;
        std::string spdif_pcmch_config_;
        std::string hdmi_pcmch_config_;
        int32_t spdif_ddplfe_;
        int32_t spdif_ddpdual_mono_;
        int32_t hdmi_ddpdual_mono_;
        std::vector<int32_t> hdmi_ddpdrcmode_;
        uint32_t spdif_pcmsampling_rate_;
        std::string hdmi_matstreamtype_;
        uint32_t spdif_dec_sampl_freq_;
        uint32_t hdmi_matfbbch_;
        uint32_t spdif_matfbach_;
        std::string spdif_matstreamtype_;
        std::vector<int32_t> spdif_ddpdrcmode_;
    
    std::unordered_set<std::string> changed_properties_;
};




}  // namespace adk
#endif  //  AUTOGEN_ATTRIBUTE_CLASSES_H_