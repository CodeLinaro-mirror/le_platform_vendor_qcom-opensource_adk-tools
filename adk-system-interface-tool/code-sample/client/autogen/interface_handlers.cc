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

StreamConfigurationsHandler::StreamConfigurationsHandler(Dbus *dbus)
    : dbus_(dbus) {

  dbus_->setStreamConfigListener([this](GVariantIter *response_iter) -> void {
    StreamConfigurations attr =
        processHdmiConfigStreamConfigResponse(response_iter);
    for (auto &f : listeners_) {
      f(attr);
    }
  });
  readProperties();
}

void StreamConfigurationsHandler::readProperties() {
  GVariant *hdmi_configstream_config_response = dbus_->propertiesGetAll(
      adk::dbus::kHdmiConfigService, adk::dbus::kStreamConfigObjPath,
      g_variant_new("(s)", adk::dbus::kStreamConfigIface));
  if (hdmi_configstream_config_response) {
    GVariantIter *iter;
    g_variant_get(hdmi_configstream_config_response, "(a{sv})", &iter);
    processHdmiConfigStreamConfigResponse(iter);
  }
}

StreamConfigurations
StreamConfigurationsHandler::processHdmiConfigStreamConfigResponse(
    GVariantIter *response_iter) {
  g_print(
      "StreamConfigurationsHandler::processHdmiConfigStreamConfigResponse \n");
  char *key;
  GVariant *tmp = nullptr;

  std::lock_guard<std::mutex> lock(mutex_);
  attr_.clearChangedValues();

  while (g_variant_iter_loop(response_iter, "{sv}", &key, &tmp)) {
    if (std::string(key) == "DecSamplFreq") {
      attr_.setDecodedSampleFrequency(g_variant_get_uint32(tmp));
    }
    if (std::string(key) == "DecChConfig") {
      attr_.setDecoderChannelConfig(g_variant_get_uint32(tmp));
    }
  }
  if (tmp) {
    g_variant_unref(tmp);
  }

  return attr_;
}

void StreamConfigurationsHandler::updateDecoderChannelConfig(
    const uint32_t &decoder_channel_config) {
  dbus_->propertySet(
      adk::dbus::kHdmiConfigService, adk::dbus::kStreamConfigObjPath,
      g_variant_new("(ssv)", adk::dbus::kStreamConfigIface, "DecChConfig",
                    g_variant_new("u", decoder_channel_config)));
}

void MethodsHandler::decodeRestart(const std::string &format) {
  GVariantBuilder input_builder;
  g_variant_builder_init(&input_builder, G_VARIANT_TYPE("(s)"));

  g_variant_builder_add(&input_builder, "s", format.c_str());

  dbus_->gdbusMethodCall(adk::dbus::kHdmiConfigService,
                         adk::dbus::kStreamConfigObjPath,
                         adk::dbus::kStreamConfigIface, "DecodeRestart",
                         g_variant_builder_end(&input_builder));
}

SignalsHandler::SignalsHandler(Dbus *dbus) : dbus_{dbus} {
  dbus_->setDetectedFormatListener([this](GVariant *response) -> void {
    callDetectedFormatListeners(response);
  });
  dbus_->setSpdifDetectedFormatListener([this](GVariant *response) -> void {
    callSpdifDetectedFormatListeners(response);
  });
}

void SignalsHandler::callDetectedFormatListeners(GVariant *response) {
  g_print("SignalsHandler::callDetectedFormatListeners \n");

  char *detected_format_out;
  g_variant_get(response, "(s)", &detected_format_out);

  for (auto &f : detected_format_listeners_) {
    f(std::string(detected_format_out));
  }
}
void SignalsHandler::callSpdifDetectedFormatListeners(GVariant *response) {
  g_print("SignalsHandler::callSpdifDetectedFormatListeners \n");

  char *spdif_detected_format_out;
  g_variant_get(response, "(s)", &spdif_detected_format_out);

  for (auto &f : spdif_detected_format_listeners_) {
    f(std::string(spdif_detected_format_out));
  }
}

} // namespace adk