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

#include "attribute_strings.h"
#include <string>
#include <unordered_set>
#include <vector>

namespace adk {

class StreamConfigurations {

public:
  StreamConfigurations() = default;
  ~StreamConfigurations() = default;

  uint32_t getDecodedSampleFrequency() { return decoded_sample_frequency_; }

  void setDecodedSampleFrequency(const uint32_t &decoded_sample_frequency) {
    decoded_sample_frequency_ = decoded_sample_frequency;
    changed_values_.emplace(kDecodedSampleFrequency);
  }
  uint32_t getDecoderChannelConfig() { return decoder_channel_config_; }

  void setDecoderChannelConfig(const uint32_t &decoder_channel_config) {
    decoder_channel_config_ = decoder_channel_config;
    changed_values_.emplace(kDecoderChannelConfig);
  }

public:
  void clearChangedValues() { changed_values_.clear(); }
  std::unordered_set<std::string> getChangedValues() { return changed_values_; }

private:
  uint32_t decoded_sample_frequency_;
  uint32_t decoder_channel_config_;
  std::unordered_set<std::string> changed_values_;
};

} // namespace adk
#endif //  AUTOGEN_ATTRIBUTE_CLASSES_H_