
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

PropertiesHandler::PropertiesHandler(Dbus *dbus) : dbus_(dbus) {
  dbus_->setPropertiesChangedListener(std::bind(
      &PropertiesHandler::propertiesChangedCb, this, std::placeholders::_1,
      std::placeholders::_2, std::placeholders::_3));
}

void PropertiesHandler::propertiesChangedCb(const std::string &obj_path,
                                            const std::string &iface_name,
                                            GVariantIter *iter) {
  g_print("PropertiesHandler::propertiesChangedCb \n");
  if (iface_name == std::string(adk::dbus::kDdpConfigIface)) {
    PropertiesAttr changed_properties =
        processDdpConfigIfaceResponse(obj_path, iter);
    for (auto &f : properties_changed_listeners_) {
      f(changed_properties, obj_path);
    }
    return;
  }
}

PropertiesAttr
PropertiesHandler::processDdpConfigIfaceResponse(const std::string &obj_path,
                                                 GVariantIter *iter) {
  g_print("PropertiesHandler::processKDdpConfigIfaceResponse obj_path: %s \n",
          obj_path.c_str());
  char *key;
  GVariant *tmp = nullptr;
  PropertiesAttr changed_properties;
  bool obj_id_map_changed = false;

  std::lock_guard<std::mutex> lock(mutex_);
  changed_properties.clearChangedProperties();
  while (g_variant_iter_loop(iter, "{sv}", &key, &tmp)) {
    if (std::string(key) == "CustomChMap") {
      std::unordered_set<std::string> obj_paths =
          obj_id_map_[std::string(adk::kHdmiDDPCustomChMap)];
      if (obj_paths.find(obj_path) == obj_paths.end()) {
        obj_paths.emplace(obj_path);
        obj_id_map_[std::string(adk::kHdmiDDPCustomChMap)] == obj_paths;
        obj_id_map_changed = true;
      }
      changed_properties.setHdmiDDPCustomChMap(g_variant_get_uint32(tmp));
      continue;
    }
    if (std::string(key) == "DualMono") {
      std::unordered_set<std::string> obj_paths =
          obj_id_map_[std::string(adk::kHdmiDDPDualMono)];
      if (obj_paths.find(obj_path) == obj_paths.end()) {
        obj_paths.emplace(obj_path);
        obj_id_map_[std::string(adk::kHdmiDDPDualMono)] == obj_paths;
        obj_id_map_changed = true;
      }
      changed_properties.setHdmiDDPDualMono(g_variant_get_int32(tmp));
      continue;
    }
    if (std::string(key) == "LfeOn") {
      std::unordered_set<std::string> obj_paths =
          obj_id_map_[std::string(adk::kHdmiDDPLfe)];
      if (obj_paths.find(obj_path) == obj_paths.end()) {
        obj_paths.emplace(obj_path);
        obj_id_map_[std::string(adk::kHdmiDDPLfe)] == obj_paths;
        obj_id_map_changed = true;
      }
      changed_properties.setHdmiDDPLfe(g_variant_get_int32(tmp));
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

uint32_t PropertiesHandler::readHdmiDDPCustomChMap() {
  GVariant *response = dbus_->propertyGet(
      adk::dbus::kHdmiConfigService, adk::dbus::kStreamConfigObjPath,
      g_variant_new("(ss)", adk::dbus::kDdpConfigIface, "CustomChMap"));

  if (response) {
    GVariant *tmp;
    uint32_t hdmi_ddpcustom_ch_map;
    g_variant_get(response, "(v)", &tmp);
    hdmi_ddpcustom_ch_map = g_variant_get_uint32(tmp);
    g_variant_unref(tmp);
    return hdmi_ddpcustom_ch_map;
  }
  return 0;
}

int32_t PropertiesHandler::readHdmiDDPDualMono() {
  GVariant *response = dbus_->propertyGet(
      adk::dbus::kHdmiConfigService, adk::dbus::kStreamConfigObjPath,
      g_variant_new("(ss)", adk::dbus::kDdpConfigIface, "DualMono"));

  if (response) {
    GVariant *tmp;
    int32_t hdmi_ddpdual_mono;
    g_variant_get(response, "(v)", &tmp);
    hdmi_ddpdual_mono = g_variant_get_int32(tmp);
    g_variant_unref(tmp);
    return hdmi_ddpdual_mono;
  }
  return 0;
}

int32_t PropertiesHandler::readHdmiDDPLfe() {
  GVariant *response = dbus_->propertyGet(
      adk::dbus::kHdmiConfigService, adk::dbus::kStreamConfigObjPath,
      g_variant_new("(ss)", adk::dbus::kDdpConfigIface, "LfeOn"));

  if (response) {
    GVariant *tmp;
    int32_t hdmi_ddplfe;
    g_variant_get(response, "(v)", &tmp);
    hdmi_ddplfe = g_variant_get_int32(tmp);
    g_variant_unref(tmp);
    return hdmi_ddplfe;
  }
  return 0;
}

MethodsHandler::MethodsHandler(Dbus *dbus) : dbus_(dbus) {
  dbus_->setPropertiesChangedListener(
      std::bind(&MethodsHandler::interfacesAddedCb, this, std::placeholders::_1,
                std::placeholders::_2, std::placeholders::_3));
}

void MethodsHandler::interfacesAddedCb(const std::string &obj_path,
                                       const std::string &iface_name,
                                       GVariantIter * /*iter*/) {
  g_print("MethodsHandler::interfacesAddedCb \n");

  bool obj_id_map_changed = false;
  std::lock_guard<std::mutex> lock(mutex_);
  if (iface_name == std::string(adk::dbus::kStreamConfigIface)) {
    std::unordered_set<std::string> obj_paths =
        obj_id_map_[std::string(adk::kHdmiDecodeRestart)];
    if (obj_paths.find(obj_path) == obj_paths.end()) {
      obj_paths.emplace(obj_path);
      obj_id_map_[std::string(adk::kHdmiDecodeRestart)] = obj_paths;
      obj_id_map_changed = true;
    }
  }

  if (obj_id_map_changed) {
    for (auto &f : obj_id_map_changed_listeners_) {
      f(obj_id_map_);
    }
  }
}

void MethodsHandler::hdmiDecodeRestart(std::string &in_arg) {
  GVariantBuilder input_builder;
  g_variant_builder_init(&input_builder, G_VARIANT_TYPE("(s)"));

  g_variant_builder_add(&input_builder, "s", in_arg.c_str());

  dbus_->gdbusMethodCall(adk::dbus::kHdmiConfigService,
                         adk::dbus::kStreamConfigObjPath,
                         adk::dbus::kStreamConfigIface, "DecodeRestart",
                         g_variant_builder_end(&input_builder));
}

SignalsHandler::SignalsHandler(Dbus *dbus) : dbus_(dbus) {
  dbus_->setHdmiDetectedFormatListener(
      std::bind(&SignalsHandler::callHdmiDetectedFormatListeners, this,
                std::placeholders::_1, std::placeholders::_2));
  dbus_->setSpdifDetectedFormatListener(
      std::bind(&SignalsHandler::callSpdifDetectedFormatListeners, this,
                std::placeholders::_1, std::placeholders::_2));
}

void SignalsHandler::callHdmiDetectedFormatListeners(
    const std::string &obj_path, GVariant *response) {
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
void SignalsHandler::callSpdifDetectedFormatListeners(
    const std::string &obj_path, GVariant *response) {
  g_print("SignalsHandler::callSpdifDetectedFormatListeners \n");
  if (!g_variant_is_of_type(response, (const GVariantType *)"(s)")) {
    return;
  }

  char *spdif_detected_format_out;
  g_variant_get(response, "(s)", &spdif_detected_format_out);
  for (auto &f : spdif_detected_format_listeners_) {
    f(spdif_detected_format_out, obj_path);
  }
}
} // namespace adk