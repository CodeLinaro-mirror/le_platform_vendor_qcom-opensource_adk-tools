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

#include <functional>
#include <gio/gio.h>
#include <glib.h>
#include <memory>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

// #include "adk_ipc.h"
#include "attribute_classes.h"
#include "internal_api/dbus.h"

namespace adk {

class StreamConfigurationsHandler {
public:
  explicit StreamConfigurationsHandler(Dbus *dbus);
  ~StreamConfigurationsHandler() = default;

  uint32_t readDecodedSampleFrequency() {
    return attr_.getDecodedSampleFrequency();
  }
  uint32_t readDecoderChannelConfig() {
    return attr_.getDecoderChannelConfig();
  }
  void updateDecoderChannelConfig(const uint32_t &decoder_channel_config);

  void setStreamConfigurationsListener(
      const std::function<void(const StreamConfigurations &)> &listener) {
    listeners_.emplace_back(listener);
  }

  StreamConfigurations getAllAttributes() { return attr_; }

private:
  void readProperties();
  StreamConfigurations
  processHdmiConfigStreamConfigResponse(GVariantIter *response_iter);

private:
  std::vector<std::function<void(const StreamConfigurations &)>> listeners_;

  StreamConfigurations attr_;
  Dbus *dbus_;

  std::mutex mutex_;
};

class MethodsHandler {
public:
  explicit MethodsHandler(Dbus *dbus) : dbus_{dbus} {}
  ~MethodsHandler() = default;

  void decodeRestart(const std::string &format);

private:
  Dbus *dbus_;
};

class SignalsHandler {
public:
  explicit SignalsHandler(Dbus *dbus);
  ~SignalsHandler() = default;

  void setDetectedFormatListener(
      const std::function<void(const std::string &)> &listener) {
    detected_format_listeners_.emplace_back(listener);
  }
  void setSpdifDetectedFormatListener(
      const std::function<void(const std::string &)> &listener) {
    spdif_detected_format_listeners_.emplace_back(listener);
  }

private:
  void callDetectedFormatListeners(GVariant *response);
  void callSpdifDetectedFormatListeners(GVariant *response);

private:
  Dbus *dbus_;
  std::vector<std::function<void(const std::string &)>>
      detected_format_listeners_;
  std::vector<std::function<void(const std::string &)>>
      spdif_detected_format_listeners_;
};
} // namespace adk

#endif // AUTOGEN_INTERNAL_API_INTERFACE_HANDLERS_H_