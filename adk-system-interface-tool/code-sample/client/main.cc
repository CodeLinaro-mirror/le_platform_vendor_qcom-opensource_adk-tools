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
#include <chrono>
#include <csignal>
#include <cstring>
#include <functional>
#include <string>
#include <unordered_map>
#include <unordered_set>

#include "autogen/adk_system_interface.h"
#include "autogen/attribute_classes.h"
#include "autogen/attribute_strings.h"

#include <iostream>
#ifdef _WIN32
    #include <windows.h>
#else
    #include <unistd.h>
#endif // _WIN32
using namespace adk;
using namespace std;

void sleepcp(int milliseconds);

void sleepcp(int milliseconds) // Cross-platform sleep function
{
    #ifdef _WIN32
    Sleep(milliseconds);
    #else
    usleep(milliseconds * 1000);
    #endif // _WIN32
}
bool startAdkSystemInterface() {
    g_print("startAdkSystemInterface\n");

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

    std::unordered_map<std::string, std::unordered_set<std::string>>
        properties_obj_id_map;
    std::shared_ptr<PropertiesHandler> properties_handler =
        adk_si.getPropertiesHandler();

    properties_handler->setObjIdMapChangedListener(
        [&properties_obj_id_map](const std::unordered_map<std::string, std::unordered_set<std::string>> &obj_id_map) -> void {
            properties_obj_id_map = obj_id_map;
            for (auto &prop_it : obj_id_map) {
                std::string prop_name = prop_it.first;
                for (auto &obj_id : prop_it.second) {
                    g_print(
                        "ObjIdMapChangedListenerCb: prop_name - %s, "
                        "obj_path - %s \n",
                        prop_name.c_str(), obj_id.c_str());
                }
            }
        });

    properties_handler->setPropertiesChangedListener(
        [&properties_handler](PropertiesAttr prop_attr, const std::string &obj_path) -> void {
            g_print("main::propertiesChangedCb \n");
            g_print("main::propertiesChangedCb obj_path : %s\n", obj_path.c_str());

            /* Get and Set Properties for Hdmi */

            std::unordered_set<std::string> changed_properties = prop_attr.getChangedProperties();
            if (changed_properties.find(std::string(adk::kHdmiDDPDrcmode)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb hdmi Dynamic Range Control %d \n",
                    std::vector<int32_t>(prop_attr.getHdmiDDPDrcmode()));
            }
            if (changed_properties.find(std::string(adk::kHdmiDDPDualMono)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb hdmi ddp dual mono %d \n",
                    static_cast<int>(prop_attr.getHdmiDDPDualMono()));
            }
            if (changed_properties.find(std::string(adk::kHdmiDecChConfig)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb hdmi Decode Channel Configuration %d \n",
                    static_cast<int>(prop_attr.getHdmiDecChConfig()));
            }
            if (changed_properties.find(std::string(adk::kHdmiDDPCustomChMap)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb hdmi ddp custom channel map %d \n",
                    static_cast<int>(prop_attr.getHdmiDDPCustomChMap()));
            }
            if (changed_properties.find(std::string(adk::kHdmiDDPLfe)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb hdmi ddp lfe status %d \n",
                    static_cast<int>(prop_attr.getHdmiDDPLfe()));
            }
            if (changed_properties.find(std::string(adk::kHdmiDDPAudioCodingMode)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb hdmi ddp AudioCodingMode status %d \n",
                    static_cast<int>(prop_attr.getHdmiDDPAudioCodingMode()));
            }
            if (changed_properties.find(std::string(adk::kHdmiDDPStreamType)) != changed_properties.end()) {
                std::string stream_type = prop_attr.getHdmiDDPStreamType();
                g_print("main::propertiesChangedCb hdmi ddp StreamType status %s \n",
                    stream_type.c_str());
            }
            if (changed_properties.find(std::string(adk::kHdmiDecSamplFreq)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb hdmi DecSamplFreq status %d \n",
                    static_cast<int>(prop_attr.getHdmiDecSamplFreq()));
            }
            if (changed_properties.find(std::string(adk::kHdmiPCMsamplingRate)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb hdmi pcm sampling rate status %d \n",
                    static_cast<int>(prop_attr.getHdmiPCMsamplingRate()));
            }
            if (changed_properties.find(std::string(adk::kHdmiPCMChConfig)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb hdmi pcm ChConfig status %s \n",
                    (prop_attr.getHdmiPCMChConfig()));
            }
            if (changed_properties.find(std::string(adk::kHdmiMATFbbch)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb hdmi mat fbbch status %d \n",
                    static_cast<int>(prop_attr.getHdmiMATFbbch()));
            }
            if (changed_properties.find(std::string(adk::kHdmiMATTrueHdSync)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb hdmi mat TrueHdSync status %d \n",
                    static_cast<int>(prop_attr.getHdmiMATTrueHdSync()));
            }
            if (changed_properties.find(std::string(adk::kHdmiMATStreamtype)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb hdmi mat stream type status %s \n",
                    (prop_attr.getHdmiMATStreamtype()));
            }
            if (changed_properties.find(std::string(adk::kHdmiMATFbach)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb hdmi mat Fbach status %d \n",
                    static_cast<int>(prop_attr.getHdmiMATFbach()));
            }
            if (changed_properties.find(std::string(adk::kHdmiOutputsamplingfrequency)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb hdmi Output sampling frequency status %d \n",
                    static_cast<int>(prop_attr.getHdmiOutputsamplingfrequency()));
            }
            if (changed_properties.find(std::string(adk::kHdmiDTSBitrate)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb hdmi DTS BitRate status %d \n",
                    static_cast<int>(prop_attr.getHdmiDTSBitrate()));
            }
            if (changed_properties.find(std::string(adk::kHdmiDTSEsMatrixFlag)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb hdmi DTS EsMatrix Flag status %d \n",
                    static_cast<int>(prop_attr.getHdmiDTSEsMatrixFlag()));
            }
            if (changed_properties.find(std::string(adk::kHdmiDTSXchFlag)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb hdmi DTS XchFlag status %d \n",
                    static_cast<int>(prop_attr.getHdmiDTSXchFlag()));
            }
            if (changed_properties.find(std::string(adk::kHdmiDTSX96Flag)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb hdmi DTS X96Flag status %d \n",
                    static_cast<int>(prop_attr.getHdmiDTSX96Flag()));
            }
            if (changed_properties.find(std::string(adk::kHdmiDTSDialogueNormalization)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Hdmi DTS Dialogue Normalization status %d \n",
                    static_cast<int>(prop_attr.getHdmiDTSDialogueNormalization()));
            }
            if (changed_properties.find(std::string(adk::kHdmiDTSExtensionMask)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Hdmi DTS Extension Mask %d \n",
                    static_cast<int>(prop_attr.getHdmiDTSExtensionMask()));
            }
            if (changed_properties.find(std::string(adk::kHdmiDTSProgChMask)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Hdmi DTS ProgChMask %d \n",
                    static_cast<int>(prop_attr.getHdmiDTSProgChMask()));
            }
            if (changed_properties.find(std::string(adk::kHdmiDTSXllsamplerate)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Hdmi DTS Xll samplerate %d \n",
                    static_cast<int>(prop_attr.getHdmiDTSXllsamplerate()));
            }
            if (changed_properties.find(std::string(adk::kHdmiDTSEmbeddeddownmixselect)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Hdmi DTS Embedded downmixselect %d \n",
                    static_cast<int>(prop_attr.getHdmiDTSEmbeddeddownmixselect()));
            }
            if (changed_properties.find(std::string(adk::kHdmiDTSSamplerate)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Hdmi DTS Sample rate %d \n",
                    static_cast<int>(prop_attr.getHdmiDTSSamplerate()));
            }
            if (changed_properties.find(std::string(adk::kHdmiDTSStreamType)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Hdmi DTS StreamType %d \n",
                    static_cast<int>(prop_attr.getHdmiDTSStreamType()));
            }
            if (changed_properties.find(std::string(adk::kHdmiDTSDecodeInfo)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Hdmi DTS Decode Info %d \n",
                    static_cast<int>(prop_attr.getHdmiDTSDecodeInfo()));
            }
            if (changed_properties.find(std::string(adk::kHdmiDTSProgChMask)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Hdmi DTS ProgChMask %d \n",
                    static_cast<int>(prop_attr.getHdmiDTSProgChMask()));
            }
            if (changed_properties.find(std::string(adk::kHdmiDTSCoreBitRate)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Hdmi DTS Core BitRate %d \n",
                    static_cast<int>(prop_attr.getHdmiDTSCoreBitRate()));
            }
            if (changed_properties.find(std::string(adk::kHdmiDTSObjectNum)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Hdmi DTS ObjectNum %d \n",
                    static_cast<int>(prop_attr.getHdmiDTSObjectNum()));
            }
            if (changed_properties.find(std::string(adk::kHdmiDTSDialogueControlAvailability)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Hdmi DTS Dialogue Control Availability %d \n",
                    static_cast<int>(prop_attr.getHdmiDTSDialogueControlAvailability()));
            }
            if (changed_properties.find(std::string(adk::kHdmiDTSAnalogCompensationGain)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Hdmi DTS Analog Compensation Gain %d \n",
                    static_cast<int>(prop_attr.getHdmiDTSAnalogCompensationGain()));
            }
            if (changed_properties.find(std::string(adk::kHdmiDDPSurroundex)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Hdmi DDP Surroundex %d \n",
                    static_cast<int>(prop_attr.getHdmiDDPSurroundex()));
            }
            if (changed_properties.find(std::string(adk::kHdmiDDPKaraoke)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Hdmi DDP Karaoke %d \n",
                    static_cast<int>(prop_attr.getHdmiDDPKaraoke()));
            }
            if (changed_properties.find(std::string(adk::kHdmiDDPCenterDownmixLevel)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Hdmi DDP Center Downmix Level %d \n",
                    static_cast<int>(prop_attr.getHdmiDDPCenterDownmixLevel()));
            }
            if (changed_properties.find(std::string(adk::kHdmiDDPSurroundDownmixLevel)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Hdmi DDP Surround Downmix Level %d \n",
                    static_cast<int>(prop_attr.getHdmiDDPSurroundDownmixLevel()));
            }
            if (changed_properties.find(std::string(adk::kHdmiDDPDialoguenormalization)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Hdmi DDP Dialogue normalization %d \n",
                    static_cast<int>(prop_attr.getHdmiDDPDialoguenormalization()));
            }
            if (changed_properties.find(std::string(adk::kHdmiDDPBitrate)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Hdmi DDP Bitrate %d \n",
                    static_cast<int>(prop_attr.getHdmiDDPBitrate()));
            }
            if (changed_properties.find(std::string(adk::kHdmiMATGainRequired)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Hdmi MAT GainRequired %d \n",
                    static_cast<int>(prop_attr.getHdmiMATGainRequired()));
            }
            if (changed_properties.find(std::string(adk::kHdmiMATFbaSurroundCh)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Hdmi MAT Fba SurroundEX %d \n",
                    static_cast<int>(prop_attr.getHdmiMATFbaSurroundCh()));
            }
            if (changed_properties.find(std::string(adk::kHdmiMATFbaDialogueNormalization)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Hdmi MAT Fba Dialogue Normalization %d \n",
                    static_cast<int>(prop_attr.getHdmiMATFbaDialogueNormalization()));
            }
            if (changed_properties.find(std::string(adk::kHdmiDSDSamplingrate)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Hdmi DSD Sampling rate %d \n",
                    static_cast<int>(prop_attr.getHdmiDSDSamplingrate()));
            }
            if (changed_properties.find(std::string(adk::kHdmiDSDChConfig)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Hdmi DSD ChDConfig %d \n",
                    prop_attr.getHdmiDSDChConfig());
            }
            if (changed_properties.find(std::string(adk::kHdmiDtsxDrcpercent)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Hdmi Dtsx Drcpercent %d \n",
                    (prop_attr.getHdmiDtsxDrcpercent()));
            }
            if (changed_properties.find(std::string(adk::kHdmiDAPDlbsurroundmode)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Hdmi DAP Dlbsurroundmode %d \n",
                    (prop_attr.getHdmiDAPDlbsurroundmode()));
            }
            if (changed_properties.find(std::string(adk::kHdmiDlbsurroundcenterspread)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Hdmi Dlbsurround centerspread %d \n",
                    (prop_attr.getHdmiDlbsurroundcenterspread()));
            }
            if (changed_properties.find(std::string(adk::kHdmiAacDualMonoChannelMode)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Hdmi AAC DualMono Channel Mode %d \n",
                    (prop_attr.getHdmiAacDualMonoChannelMode()));
            }

            /* Get and Set Properties for Spdif */

            if (changed_properties.find(std::string(adk::kSpdifDDPDrcmode)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif Dynamic Range Control %d \n",
                    std::vector<int32_t>(prop_attr.getSpdifDDPDrcmode()));
            }
            if (changed_properties.find(std::string(adk::kSpdifDDPDualMono)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif ddp dual mono %d \n",
                    static_cast<int>(prop_attr.getSpdifDDPDualMono()));
            }
            if (changed_properties.find(std::string(adk::kSpdifDecChConfig)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif Decode Channel Configuration %d \n",
                    static_cast<int>(prop_attr.getSpdifDecChConfig()));
            }
            if (changed_properties.find(std::string(adk::kSpdifDDPCustomChMap)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif ddp custom channel map %d \n",
                    static_cast<int>(prop_attr.getSpdifDDPCustomChMap()));
            }
            if (changed_properties.find(std::string(adk::kSpdifDDPLfe)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif ddp lfe status %d \n",
                    static_cast<int>(prop_attr.getSpdifDDPLfe()));
            }
            if (changed_properties.find(std::string(adk::kSpdifDDPAudioCodingMode)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif ddp AudioCodingMode status %d \n",
                    static_cast<int>(prop_attr.getSpdifDDPAudioCodingMode()));
            }
            if (changed_properties.find(std::string(adk::kSpdifDDPStreamType)) != changed_properties.end()) {
                std::string stream_type = prop_attr.getSpdifDDPStreamType();
                g_print("main::propertiesChangedCb Spdif ddp StreamType status %s \n",
                    stream_type.c_str());
            }
            if (changed_properties.find(std::string(adk::kSpdifDecSamplFreq)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif DecSamplFreq status %d \n",
                    static_cast<int>(prop_attr.getSpdifDecSamplFreq()));
            }
            if (changed_properties.find(std::string(adk::kSpdifPCMsamplingRate)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif pcm sampling rate status %d \n",
                    static_cast<int>(prop_attr.getSpdifPCMsamplingRate()));
            }
            if (changed_properties.find(std::string(adk::kSpdifPCMChConfig)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif pcm ChConfig status %s \n",
                    (prop_attr.getSpdifPCMChConfig()));
            }
            if (changed_properties.find(std::string(adk::kSpdifMATFbbch)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif mat fbbch status %d \n",
                    static_cast<int>(prop_attr.getSpdifMATFbbch()));
            }
            if (changed_properties.find(std::string(adk::kSpdifMATTrueHdSync)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif mat TrueHdSync status %d \n",
                    static_cast<int>(prop_attr.getSpdifMATTrueHdSync()));
            }
            if (changed_properties.find(std::string(adk::kSpdifMATStreamtype)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif mat stream type status %s \n",
                    (prop_attr.getSpdifMATStreamtype()));
            }
            if (changed_properties.find(std::string(adk::kSpdifMATFbach)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif mat Fbach status %d \n",
                    static_cast<int>(prop_attr.getSpdifMATFbach()));
            }
            if (changed_properties.find(std::string(adk::kSpdifOutputsamplingfrequency)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif Output sampling frequency status %d \n",
                    static_cast<int>(prop_attr.getSpdifOutputsamplingfrequency()));
            }
            if (changed_properties.find(std::string(adk::kSpdifDTSBitrate)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif DTS BitRate status %d \n",
                    static_cast<int>(prop_attr.getSpdifDTSBitrate()));
            }
            if (changed_properties.find(std::string(adk::kSpdifDTSEsMatrixFlag)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif DTS EsMatrix Flag status %d \n",
                    static_cast<int>(prop_attr.getSpdifDTSEsMatrixFlag()));
            }
            if (changed_properties.find(std::string(adk::kSpdifDTSXchFlag)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif DTS XchFlag status %d \n",
                    static_cast<int>(prop_attr.getSpdifDTSXchFlag()));
            }
            if (changed_properties.find(std::string(adk::kSpdifDTSX96Flag)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif DTS X96Flag status %d \n",
                    static_cast<int>(prop_attr.getSpdifDTSX96Flag()));
            }
            if (changed_properties.find(std::string(adk::kSpdifDTSDialogueNormalization)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif DTS Dialogue Normalization status %d \n",
                    static_cast<int>(prop_attr.getSpdifDTSDialogueNormalization()));
            }
            if (changed_properties.find(std::string(adk::kSpdifDTSExtensionMask)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif DTS Extension Mask %d \n",
                    static_cast<int>(prop_attr.getSpdifDTSExtensionMask()));
            }
            if (changed_properties.find(std::string(adk::kSpdifDTSProgChMask)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif DTS ProgChMask %d \n",
                    static_cast<int>(prop_attr.getSpdifDTSProgChMask()));
            }
            if (changed_properties.find(std::string(adk::kSpdifDTSXllsamplerate)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif DTS Xll samplerate %d \n",
                    static_cast<int>(prop_attr.getSpdifDTSXllsamplerate()));
            }
            if (changed_properties.find(std::string(adk::kSpdifDTSEmbeddeddownmixselect)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif DTS Embedded downmixselect %d \n",
                    static_cast<int>(prop_attr.getSpdifDTSEmbeddeddownmixselect()));
            }
            if (changed_properties.find(std::string(adk::kSpdifDTSSamplerate)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif DTS Sample rate %d \n",
                    static_cast<int>(prop_attr.getSpdifDTSSamplerate()));
            }
            if (changed_properties.find(std::string(adk::kSpdifDTSStreamType)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif DTS StreamType %d \n",
                    static_cast<int>(prop_attr.getSpdifDTSStreamType()));
            }
            if (changed_properties.find(std::string(adk::kSpdifDTSDecodeInfo)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif DTS Decode Info %d \n",
                    static_cast<int>(prop_attr.getSpdifDTSDecodeInfo()));
            }
            if (changed_properties.find(std::string(adk::kSpdifDTSProgChMask)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif DTS ProgChMask %d \n",
                    static_cast<int>(prop_attr.getSpdifDTSProgChMask()));
            }
            if (changed_properties.find(std::string(adk::kSpdifDTSCoreBitRate)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif DTS Core BitRate %d \n",
                    static_cast<int>(prop_attr.getSpdifDTSCoreBitRate()));
            }
            if (changed_properties.find(std::string(adk::kSpdifDTSObjectNum)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif DTS ObjectNum %d \n",
                    static_cast<int>(prop_attr.getSpdifDTSObjectNum()));
            }
            if (changed_properties.find(std::string(adk::kSpdifDTSDialogueControlAvailability)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif DTS Dialogue Control Availability %d \n",
                    static_cast<int>(prop_attr.getSpdifDTSDialogueControlAvailability()));
            }
            if (changed_properties.find(std::string(adk::kSpdifDTSAnalogCompensationGain)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif DTS Analog Compensation Gain %d \n",
                    static_cast<int>(prop_attr.getSpdifDTSAnalogCompensationGain()));
            }
            if (changed_properties.find(std::string(adk::kSpdifDDPSurroundex)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif DDP Surroundex %d \n",
                    static_cast<int>(prop_attr.getSpdifDDPSurroundex()));
            }
            if (changed_properties.find(std::string(adk::kSpdifDDPKaraoke)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif DDP Karaoke %d \n",
                    static_cast<int>(prop_attr.getSpdifDDPKaraoke()));
            }
            if (changed_properties.find(std::string(adk::kSpdifDDPCenterDownmixLevel)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif DDP Center Downmix Level %d \n",
                    static_cast<int>(prop_attr.getSpdifDDPCenterDownmixLevel()));
            }
            if (changed_properties.find(std::string(adk::kSpdifDDPSurroundDownmixLevel)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif DDP Surround Downmix Level %d \n",
                    static_cast<int>(prop_attr.getSpdifDDPSurroundDownmixLevel()));
            }
            if (changed_properties.find(std::string(adk::kSpdifDDPDialoguenormalization)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif DDP Dialogue normalization %d \n",
                    static_cast<int>(prop_attr.getSpdifDDPDialoguenormalization()));
            }
            if (changed_properties.find(std::string(adk::kSpdifDDPBitrate)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif DDP Bitrate %d \n",
                    static_cast<int>(prop_attr.getSpdifDDPBitrate()));
            }
            if (changed_properties.find(std::string(adk::kSpdifMATGainRequired)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif MAT GainRequired %d \n",
                    static_cast<int>(prop_attr.getSpdifMATGainRequired()));
            }
            if (changed_properties.find(std::string(adk::kSpdifMATFbaSurroundCh)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif MAT Fba SurroundEX %d \n",
                    static_cast<int>(prop_attr.getSpdifMATFbaSurroundCh()));
            }
            if (changed_properties.find(std::string(adk::kSpdifMATFbaDialogueNormalization)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif MAT Fba Dialogue Normalization %d \n",
                    static_cast<int>(prop_attr.getSpdifMATFbaDialogueNormalization()));
            }
            if (changed_properties.find(std::string(adk::kSpdifDSDSamplingrate)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif DSD Sampling rate %d \n",
                    static_cast<int>(prop_attr.getSpdifDSDSamplingrate()));
            }
            if (changed_properties.find(std::string(adk::kSpdifDSDChConfig)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif DSChD Config %d \n",
                    prop_attr.getSpdifDSDChConfig());
            }
            if (changed_properties.find(std::string(adk::kSpdifDtsxDrcpercent)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif Dtsx Drcpercent %d \n",
                    (prop_attr.getSpdifDtsxDrcpercent()));
            }
            if (changed_properties.find(std::string(adk::kSpdifDAPDlbsurroundmode)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif Dtsx Drcpercent %d \n",
                    (prop_attr.getSpdifDAPDlbsurroundmode()));
            }
            if (changed_properties.find(std::string(adk::kSpdifDlbsurroundcenterspread)) != changed_properties.end()) {
                g_print("main::propertiesChangedCb Spdif Dlb surround centerspread %d \n",
                    (prop_attr.getSpdifDlbsurroundcenterspread()));
            }
        });

    std::unordered_map<std::string, std::unordered_set<std::string>>
        methods_obj_id_map;
    std::shared_ptr<MethodsHandler> methods_handler = adk_si.getMethodsHandler();

    methods_handler->setObjIdMapChangedListener(
        [&methods_obj_id_map](const std::unordered_map<std::string, std::unordered_set<std::string>> &obj_id_map) -> void {
            methods_obj_id_map = obj_id_map;
            for (auto &prop_it : obj_id_map) {
                std::string prop_name = prop_it.first;
                for (auto &obj_id : prop_it.second) {
                    g_print(
                        "ObjIdMapChangedListenerCb: prop_name - %s, "
                        "obj_path - %s \n",
                        prop_name.c_str(), obj_id.c_str());
                }
            }
        });

    std::shared_ptr<SignalsHandler> signals_handler = adk_si.getSignalsHandler();

    /* Hdmi Handlers for Get and Set parameters */

    signals_handler->setHdmiDetectedFormatListener(
        [&signals_handler, &properties_handler, &methods_handler](const std::string &detected_format, const std::string &obj_path) -> void {
            g_print("Hdmi format detected on %s obj_path \n", obj_path.c_str());
            g_print("Hdmi Detected Format : %s \n", detected_format.c_str());

            if (detected_format == "DDP") {
                ErrorCode result = ADK_SI_OK;
                uint32_t prop_value;
                std::tie(result, prop_value) = properties_handler->readHdmiDecSamplFreq(); /* Integrated Decoder System Get Property */
                if (result == ADK_SI_OK) {
                    g_print("Hdmi Decode Sample Frequency Signal -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                std::tie(result, prop_value) = properties_handler->readHdmiOutputsamplingfrequency(); /* Integrated Decoder System Get Property */
                if (result == ADK_SI_OK) {
                    g_print("Hdmi Output Sampling Frequency -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                std::tie(result, prop_value) = properties_handler->readHdmiDDPCustomChMap();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DDP Custom Channel Map Signal -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                int32_t value;
                std::tie(result, value) = properties_handler->readHdmiDDPSurroundex();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DDP SurroundEX Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readHdmiDDPKaraoke();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DDP karaoke Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readHdmiDDPCenterDownmixLevel();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DDP Center Downmix level Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readHdmiDDPSurroundDownmixLevel();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DDP Surround Downmix level Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readHdmiDDPDialoguenormalization();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DDP Dialogue Normalization Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readHdmiDDPBitrate();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DDP BitRate Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readHdmiDDPLfe();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DDP Lfe Status Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readHdmiDecChConfig(); /* Integrated Decoder System Get Property */
                if (result == ADK_SI_OK) {
                    g_print("Hdmi Decode Channel Configuration Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readHdmiDDPDualMono();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DDP Dual Mono Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readHdmiDDPAudioCodingMode();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DDP Audio Coding Config Signal -> %d \n", static_cast<int>(value));
                }
                std::string stream_type;
                std::tie(result, stream_type) = properties_handler->readHdmiDDPStreamType();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DDP Stream Type Signal -> %s \n", stream_type.c_str());
                }
                /* HDMI DDP Set parameters */
                std::int32_t set_channel = 2;
                properties_handler->updateHdmiDecChConfig(set_channel);
                g_print("HDMI SET DDP Dec ChConfig \n");
                sleepcp(1000);
                std::int32_t set_DualMono = 2;
                properties_handler->updateHdmiDDPDualMono(set_DualMono);
                g_print("HDMI SET DDP Dual Mono \n");
                sleepcp(1000);
                bool on = true;
                bool off = false;
                properties_handler->updateHdmiDAPDlbsurroundmode(on);
                g_print("HDMI DDP SET Dlb Surround Mode On \n");
                sleepcp(1000);
                properties_handler->updateHdmiDAPDlbsurroundmode(off);
                g_print("HDMI DDP SET Dlb Surround Mode Off \n");
                bool enable = true;
                bool disable = false;
                properties_handler->updateHdmiDlbsurroundcenterspread(enable);
                g_print("HDMI DDP SET Dlb Surround Center Spread Enable \n");
                sleepcp(1000);
                properties_handler->updateHdmiDlbsurroundcenterspread(disable);
                g_print("HDMI DDP SET Dlb Surround Center Spread Disable \n");

                if (result != ADK_SI_OK) {
                    g_print("HDMI DDP Decoder Restart \n");
                    std::string format = "DDP";
                    methods_handler->hdmiDecodeRestart(format);
                }

            } else if (detected_format == "DD") {
                ErrorCode result = ADK_SI_OK;
                uint32_t prop_value;
                std::tie(result, prop_value) = properties_handler->readHdmiDecSamplFreq(); /* Integrated Decoder System Get Property */
                if (result == ADK_SI_OK) {
                    g_print("Hdmi Decode Sample Frequency Signal -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                std::tie(result, prop_value) = properties_handler->readHdmiOutputsamplingfrequency(); /* Integrated Decoder System Get Property */
                if (result == ADK_SI_OK) {
                    g_print("Hdmi Output Sampling Frequency -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                std::tie(result, prop_value) = properties_handler->readHdmiDDPCustomChMap();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DDP Custom Channel Map Signal -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                int32_t value;
                std::tie(result, value) = properties_handler->readHdmiDDPSurroundex();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DD SurroundEX Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readHdmiDDPKaraoke();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DD karaoke Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readHdmiDDPCenterDownmixLevel();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DD Center Downmix level Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readHdmiDDPSurroundDownmixLevel();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DD Surround Downmix level Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readHdmiDDPDialoguenormalization();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DD Dialogue Normalization Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readHdmiDDPBitrate();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DD BitRate Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readHdmiDDPLfe();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DD Lfe Status Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readHdmiDecChConfig(); /* Integrated Decoder System Get Property */
                if (result == ADK_SI_OK) {
                    g_print("Hdmi Decode Channel Configuration Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readHdmiDDPDualMono();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DD Dual Mono Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readHdmiDDPAudioCodingMode();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DD Audio Coding Config Signal -> %d \n", static_cast<int>(value));
                }
                std::string stream_type;
                std::tie(result, stream_type) = properties_handler->readHdmiDDPStreamType();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DD Stream Type Signal -> %s \n", stream_type.c_str());
                }
                /* HDMI DD Set parameters */
                std::int32_t set_channel = 2;
                properties_handler->updateHdmiDecChConfig(set_channel);
                g_print("HDMI SET DD Dec ChConfig \n");
                sleepcp(1000);
                std::int32_t set_DualMono = 2;
                properties_handler->updateHdmiDDPDualMono(set_DualMono);
                g_print("HDMI SET DD Dual Mono \n");
                sleepcp(1000);
                bool on = true;
                bool off = false;
                properties_handler->updateHdmiDAPDlbsurroundmode(on);
                g_print("HDMI DD SET Dlb Surround Mode On \n");
                sleepcp(1000);
                properties_handler->updateHdmiDAPDlbsurroundmode(off);
                g_print("HDMI DD SET Dlb Surround Mode Off \n");
                bool enable = true;
                bool disable = false;
                properties_handler->updateHdmiDlbsurroundcenterspread(enable);
                g_print("HDMI DD SET Dlb Surround Center Spread Enable \n");
                sleepcp(1000);
                properties_handler->updateHdmiDlbsurroundcenterspread(disable);
                g_print("HDMI DD SET Dlb Surround Center Spread Disable \n");

                if (result != ADK_SI_OK) {
                    g_print("HDMI DD Decoder Restart \n");
                    std::string format = "DD";
                    methods_handler->hdmiDecodeRestart(format);
                }

                //CR:2577527
                //std::vector<int32_t> valued{1};
                //result = properties_handler->updateHdmiDDPDrcmode(valued);

            } else if (detected_format == "PCM") {
                ErrorCode result = ADK_SI_OK;
                uint32_t prop_value;
                std::tie(result, prop_value) = properties_handler->readHdmiPCMsamplingRate();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi PCM Sampling Rate-> %lu \n", static_cast<unsigned long>(prop_value));
                }
                std::string props_value;
                std::tie(result, props_value) = properties_handler->readHdmiPCMChConfig();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi PCM ChConfig Signal -> %s \n", props_value.c_str());
                }
            } else if (detected_format == "AAC") {
                ErrorCode result = ADK_SI_OK;
                uint32_t prop_value;
                std::tie(result, prop_value) = properties_handler->readHdmiDecSamplFreq(); /* Integrated Decoder System Get Property */
                if (result == ADK_SI_OK) {
                    g_print("Hdmi Decode Sample Frequency Signal -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                std::tie(result, prop_value) = properties_handler->readHdmiOutputsamplingfrequency(); /* Integrated Decoder System Get Property */
                if (result == ADK_SI_OK) {
                    g_print("Hdmi Output Sampling Frequency -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                int32_t value;
                std::tie(result, value) = properties_handler->readHdmiDecChConfig(); /* Integrated Decoder System Get Property */
                if (result == ADK_SI_OK) {
                    g_print("Hdmi Decode Channel Configuration Signal -> %d \n", static_cast<int>(value));
                }
                std::int32_t set_channel = 2;
                properties_handler->updateHdmiDecChConfig(set_channel);
                g_print("HDMI AAC SET DecChConfig \n");
                sleepcp(1000);
                std::int32_t set_DualMono = 2;
                properties_handler->updateHdmiDDPDualMono(set_DualMono);
                g_print("HDMI AAC SET Dual Mono \n");

            } else if (detected_format == "DSD") {
                ErrorCode result = ADK_SI_OK;
                uint32_t prop_value;
                std::tie(result, prop_value) = properties_handler->readHdmiDSDSamplingrate();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DSD Decode Sampling Frequency Signal -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                int32_t props_value;
                std::tie(result, props_value) = properties_handler->readHdmiDSDChConfig();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DSD Channel Config Signal -> %d \n", props_value);
                }
                sleepcp(1000);
                std::int32_t set_channel = 2;
                properties_handler->updateHdmiDecChConfig(set_channel);
                g_print("HDMI DSD SET DecChConfig \n");
                sleepcp(1000);
                std::int32_t set_DualMono = 2;
                properties_handler->updateHdmiDDPDualMono(set_DualMono);
                g_print("HDMI DSD SET Dual Mono \n");

            } else if (detected_format == "DTS") {
                ErrorCode result = ADK_SI_OK;
                uint32_t prop_value;
                std::tie(result, prop_value) = properties_handler->readHdmiDecSamplFreq(); /* Integrated Decoder System Get Property */
                if (result == ADK_SI_OK) {
                    g_print("Hdmi Decode Sample Frequency Signal -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                std::tie(result, prop_value) = properties_handler->readHdmiOutputsamplingfrequency(); /* Integrated Decoder System Get Property */
                if (result == ADK_SI_OK) {
                    g_print("Hdmi Output Sampling Frequency -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                std::tie(result, prop_value) = properties_handler->readHdmiDTSSamplerate();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DTS Sample Rate Signal -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                std::tie(result, prop_value) = properties_handler->readHdmiDTSProgChMask();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DTS Program Channel Mask Signal -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                std::tie(result, prop_value) = properties_handler->readHdmiDTSXllsamplerate();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DTS Xllsample rateS ignal -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                int32_t value;
                std::tie(result, value) = properties_handler->readHdmiDecChConfig(); /* Integrated Decoder System Get Property */
                if (result == ADK_SI_OK) {
                    g_print("Hdmi Decode Channel Configuration Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readHdmiDTSBitrate();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DTS BitRate Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readHdmiDTSEsMatrixFlag();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DTS ES Matrix Flag Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readHdmiDTSXchFlag();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DTS Xch Flag Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readHdmiDTSX96Flag();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DTS X96 Flag Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readHdmiDTSDialogueNormalization();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DTS Dialogue Normalization Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readHdmiDTSExtensionMask();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DTS Extension Mask Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readHdmiDTSProgChMask();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DTS Prog ChMask Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readHdmiDTSEmbeddeddownmixselect();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DTS Embedded downmix select Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readHdmiDTSStreamType();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DTS Stream Type Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readHdmiDTSStreamType();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DTS Stream Type Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readHdmiDTSStreamType();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DTS Stream Type Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readHdmiDTSDecodeInfo();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DTS DecodeInfo Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readHdmiDTSCoreBitRate();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DTS CoreBitRate Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readHdmiDTSObjectNum();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DTS ObjectNum Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readHdmiDTSDialogueControlAvailability();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DTS Dialogue Control Availability Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readHdmiDTSAnalogCompensationGain();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi DTS Analog Compensatio nGain Signal -> %d \n", static_cast<int>(value));
                }

                /* HDMI DTS Set parameters */
                std::int32_t set_channel = 2;
                properties_handler->updateHdmiDecChConfig(set_channel);
                g_print("HDMI DTS SET DecChConfig \n");
                sleepcp(1000);
                std::int32_t set_DyRange = 2;
                properties_handler->updateHdmiDtsxDrcpercent(set_DyRange);
                g_print("HDMI DTS SET Dtsx Drcpercent \n");
                sleepcp(1000);
                std::int32_t set_DualMono = 2;
                properties_handler->updateHdmiDDPDualMono(set_DualMono);
                g_print("HDMI DTS SET DualMono \n");
                sleepcp(1000);

                if (result != ADK_SI_OK) {
                    g_print("HDMI DTS Decoder Restart \n");
                    std::string format = "DTS";
                    methods_handler->hdmiDecodeRestart(format);
                }
            } else if ((detected_format == "MAT") || (detected_format == "THD CH") || (detected_format == "THD ATMOS")) {
                ErrorCode result = ADK_SI_OK;
                uint32_t prop_value;
                std::tie(result, prop_value) = properties_handler->readHdmiMATFbach();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi MAT Fbach Signal -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                std::tie(result, prop_value) = properties_handler->readHdmiMATTrueHdSync();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi MAT TrueHDSync Signal -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                std::tie(result, prop_value) = properties_handler->readHdmiDecSamplFreq(); /* Integrated Decoder System Get Property */
                if (result == ADK_SI_OK) {
                    g_print("Hdmi Decode Sample Frequency Signal -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                std::tie(result, prop_value) = properties_handler->readHdmiOutputsamplingfrequency(); /* Integrated Decoder System Get Property */
                if (result == ADK_SI_OK) {
                    g_print("Hdmi Output Sampling Frequency -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                int32_t value;
                std::tie(result, value) = properties_handler->readHdmiDecChConfig(); /* Integrated Decoder System Get Property */
                if (result == ADK_SI_OK) {
                    g_print("Hdmi Decode Channel Configuration Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readHdmiMATFbbch();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi MAT Fbbch Signal -> %lu \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readHdmiMATGainRequired();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi MAT Gain Required Signal -> %lu \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readHdmiMATFbaSurroundCh();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi MAT Fba SurroundCh Signal -> %lu \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readHdmiMATFbaDialogueNormalization();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi MAT Fba Dialogue Normalization Signal -> %lu \n", static_cast<int>(value));
                }
                std::string props_value;
                std::tie(result, props_value) = properties_handler->readHdmiMATStreamtype();
                if (result == ADK_SI_OK) {
                    g_print("Hdmi MAT Stream type Signal -> %s \n", props_value.c_str());
                }

                /* HDMI MAT Set parameters */
                sleepcp(1000);
                std::int32_t set_channel = 2;
                properties_handler->updateHdmiDecChConfig(set_channel);
                g_print("HDMI SET MAT DecChConfig \n");
                sleepcp(1000);
                std::int32_t set_DualMono = 2;
                properties_handler->updateHdmiDDPDualMono(set_DualMono);
                g_print("HDMI SET MAT DualMono \n");
                sleepcp(1000);

                if (result != ADK_SI_OK) {
                    g_print("HDMI MAT Decoder Restart \n");
                    std::string format = "MAT";
                    methods_handler->hdmiDecodeRestart(format);
                }
            } else {
                g_print("*********PCM Zero Packet************\n");
                g_print("Hdmi format detected on %s obj_path \n", obj_path.c_str());
                g_print("Hdmi Detected Format : %s \n", detected_format.c_str());
            }
        });
    signals_handler->setHdmiDualMonoAACListener(
        [&signals_handler, &properties_handler](const std::string &obj_path) -> void {
            g_print("Hdmi format detected for AAC DualMono Listener %s obj_path \n", obj_path.c_str());

            ErrorCode result=ADK_SI_OK;
            uint32_t value;
            std::tie(result, value) = properties_handler->readHdmiAacDualMonoChannelMode(); /* AAC DualMono Get Property */

            if (result == ADK_SI_OK) {
                g_print("Get Hdmi AAC DualMono Channel Mode  -> %d \n", static_cast<int>(value));
            }
            std::int32_t set_channel = 0;
            properties_handler->updateHdmiAacDualMonoChannelMode(set_channel);
            g_print("Set HDMI AAC DualMono DualMono Value \n");  /* Update the Dual Mono AAC Value */
            sleepcp(3000);
            std::tie(result, value) = properties_handler->readHdmiAacDualMonoChannelMode(); /* Get AAC DualMono Get Property */
            if (result == ADK_SI_OK) {
                g_print("After SettingUp Hdmi AAC DualMono Channel mode  -> %d \n", static_cast<int>(value));
            }
            sleepcp(3000);
            std::int32_t set_channel_One = 1;
            properties_handler->updateHdmiAacDualMonoChannelMode(set_channel_One);
            g_print("Set HDMI AAC DualMono DualMono Value \n");  /* Update the Dual Mono AAC Value */
            sleepcp(3000);
            std::tie(result, value) = properties_handler->readHdmiAacDualMonoChannelMode(); /* Get AAC DualMono Get Property */
            if (result == ADK_SI_OK) {
                g_print("After SettingUp Hdmi AAC DualMono Channel mode  -> %d \n", static_cast<int>(value));
            }
            sleepcp(3000);
            std::int32_t set_channel_update = 2;
            properties_handler->updateHdmiAacDualMonoChannelMode(set_channel_update);
            g_print("Set HDMI AAC DualMono Value \n");
            sleepcp(3000);
            std::tie(result, value) = properties_handler->readHdmiAacDualMonoChannelMode(); /* AAC DualMono Get Property */
            if (result == ADK_SI_OK) {
                g_print("After Changing Hdmi AAC DualMono Channel mode  -> %d \n", static_cast<int>(value));
            }
        });

    /* Spdif Handlers for Get and Set parameters */

    signals_handler->setSpdifDetectedFormatListener(
        [&signals_handler, &properties_handler, &methods_handler](const std::string &detected_format, const std::string &obj_path) -> void {
            g_print("Spdif format detected on %s obj_path \n", obj_path.c_str());
            g_print("Spdif detected format : %s \n", detected_format.c_str());

            if (detected_format == "DDP") {
                ErrorCode result = ADK_SI_OK;
                uint32_t prop_value;
                std::tie(result, prop_value) = properties_handler->readSpdifDecSamplFreq(); /* Integrated Decoder System Get Property */
                if (result == ADK_SI_OK) {
                    g_print("Spdif Decode Sample Frequency Signal -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                std::tie(result, prop_value) = properties_handler->readSpdifOutputsamplingfrequency(); /* Integrated Decoder System Get Property */
                if (result == ADK_SI_OK) {
                    g_print("Spdif Output Sampling Frequency -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                std::tie(result, prop_value) = properties_handler->readSpdifDDPCustomChMap();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DDP Custom Channel Map Signal -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                int32_t value;
                std::tie(result, value) = properties_handler->readSpdifDDPSurroundex();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DDP SurroundEX Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readSpdifDDPKaraoke();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DDP karaoke Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readSpdifDDPCenterDownmixLevel();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DDP Center Downmix level Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readSpdifDDPSurroundDownmixLevel();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DDP Surround Downmix level Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readSpdifDDPDialoguenormalization();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DDP Dialogue Normalization Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readSpdifDDPBitrate();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DDP BitRate Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readSpdifDDPLfe();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DDP Lfe Status Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readSpdifDecChConfig(); /* Integrated Decoder System Get Property */
                if (result == ADK_SI_OK) {
                    g_print("Spdif Decode Channel Configuration Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readSpdifDDPDualMono();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DDP Dual Mono Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readSpdifDDPAudioCodingMode();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DDP Audio Coding Config Signal -> %d \n", static_cast<int>(value));
                }
                std::string stream_type;
                std::tie(result, stream_type) = properties_handler->readSpdifDDPStreamType();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DDP Stream Type Signal -> %s \n", stream_type.c_str());
                }

                /* Spdif DDP Set parameters */

                g_print("Spdif DDP DecChConfig \n");
                std::int32_t set_channel = 2;
                properties_handler->updateSpdifDecChConfig(set_channel);

                g_print("Spdif DDP Dual Mono \n");
                std::int32_t set_DualMono = 2;
                properties_handler->updateSpdifDDPDualMono(set_DualMono);

                g_print("Spdif DDP Dlb Surround Mode \n");
                bool on = true;
                bool off = false;
                properties_handler->updateSpdifDAPDlbsurroundmode(on);
                properties_handler->updateSpdifDAPDlbsurroundmode(off);

                g_print("Spdif DDP Dlb Surround Center Spread \n");
                bool enable = true;
                bool disable = false;
                properties_handler->updateSpdifDlbsurroundcenterspread(enable);
                properties_handler->updateSpdifDlbsurroundcenterspread(disable);

                if (result != ADK_SI_OK) {
                    g_print("Spdif DDP Decoder Restart \n");
                    std::string format = "DDP";
                    methods_handler->spdifDecodeRestart(format);
                }

            } else if (detected_format == "DD") {
                ErrorCode result = ADK_SI_OK;
                uint32_t prop_value;
                std::tie(result, prop_value) = properties_handler->readSpdifDecSamplFreq(); /* Integrated Decoder System Get Property */
                if (result == ADK_SI_OK) {
                    g_print("Spdif Decode Sample Frequency Signal -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                std::tie(result, prop_value) = properties_handler->readSpdifOutputsamplingfrequency(); /* Integrated Decoder System Get Property */
                if (result == ADK_SI_OK) {
                    g_print("Spdif Output Sampling Frequency -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                std::tie(result, prop_value) = properties_handler->readSpdifDDPCustomChMap();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DDP Custom Channel Map Signal -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                int32_t value;
                std::tie(result, value) = properties_handler->readSpdifDDPSurroundex();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DD SurroundEX Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readSpdifDDPKaraoke();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DD karaoke Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readSpdifDDPCenterDownmixLevel();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DD Center Downmix level Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readSpdifDDPSurroundDownmixLevel();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DD Surround Downmix level Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readSpdifDDPDialoguenormalization();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DD Dialogue Normalization Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readSpdifDDPBitrate();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DD BitRate Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readSpdifDDPLfe();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DD Lfe Status Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readSpdifDecChConfig(); /* Integrated Decoder System Get Property */
                if (result == ADK_SI_OK) {
                    g_print("Spdif Decode Channel Configuration Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readSpdifDDPDualMono();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DD Dual Mono Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readSpdifDDPAudioCodingMode();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DD Audio Coding Config Signal -> %d \n", static_cast<int>(value));
                }
                std::string stream_type;
                std::tie(result, stream_type) = properties_handler->readSpdifDDPStreamType();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DD Stream Type Signal -> %s \n", stream_type.c_str());
                }

                /* Spdif DD Set parameters */
                g_print("Spdif DD DecChConfig \n");
                std::int32_t set_channel = 2;
                properties_handler->updateSpdifDecChConfig(set_channel);

                g_print("Spdif DD Dual Mono \n");
                std::int32_t set_DualMono = 2;
                properties_handler->updateSpdifDDPDualMono(set_DualMono);

                g_print("Spdif DD Dlb Surround Mode \n");
                bool on = true;
                bool off = false;
                properties_handler->updateSpdifDAPDlbsurroundmode(on);
                properties_handler->updateSpdifDAPDlbsurroundmode(off);

                g_print("Spdif DD Dlb Surround Center Spread \n");
                bool enable = true;
                bool disable = false;
                properties_handler->updateSpdifDlbsurroundcenterspread(enable);
                properties_handler->updateSpdifDlbsurroundcenterspread(disable);

                if (result != ADK_SI_OK) {
                    g_print("Spdif DD Decoder Restart \n");
                    std::string format = "DD";
                    methods_handler->spdifDecodeRestart(format);
                }
                //CR:2577527
                //std::vector<int32_t> valued(1);
                //result = properties_handler->updateSpdifDDPDrcmode(valued);

            } else if (detected_format == "PCM") {
                ErrorCode result = ADK_SI_OK;
                uint32_t prop_value;
                std::tie(result, prop_value) = properties_handler->readSpdifPCMsamplingRate();
                if (result == ADK_SI_OK) {
                    g_print("Spdif PCM Sampling Rate-> %lu \n", static_cast<unsigned long>(prop_value));
                }
                std::string props_value;
                std::tie(result, props_value) = properties_handler->readSpdifPCMChConfig();
                if (result == ADK_SI_OK) {
                    g_print("Spdif PCM ChConfig Signal -> %s \n", props_value.c_str());
                }
            } else if (detected_format == "AAC") {
                ErrorCode result = ADK_SI_OK;
                uint32_t prop_value;
                std::tie(result, prop_value) = properties_handler->readSpdifDecSamplFreq(); /* Integrated Decoder System Get Property */
                if (result == ADK_SI_OK) {
                    g_print("Spdif Decode Sample Frequency Signal -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                std::tie(result, prop_value) = properties_handler->readSpdifOutputsamplingfrequency(); /* Integrated Decoder System Get Property */
                if (result == ADK_SI_OK) {
                    g_print("Spdif Output Sampling Frequency -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                int32_t value;
                std::tie(result, value) = properties_handler->readSpdifDecChConfig(); /* Integrated Decoder System Get Property */
                if (result == ADK_SI_OK) {
                    g_print("Spdif Decode Channel Configuration Signal -> %d \n", static_cast<int>(value));
                }

                g_print("Spdif AAC DecChConfig \n");
                std::int32_t set_channel = 2;
                properties_handler->updateSpdifDecChConfig(set_channel);

                g_print("Spdif AAC Dual Mono \n");
                std::int32_t set_DualMono = 2;
                properties_handler->updateSpdifDDPDualMono(set_DualMono);

            } else if (detected_format == "DSD") {
                ErrorCode result = ADK_SI_OK;
                uint32_t prop_value;
                std::tie(result, prop_value) = properties_handler->readSpdifDSDSamplingrate();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DSD Decode Sampling Frequency Signal -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                int32_t props_value;
                std::tie(result, props_value) = properties_handler->readSpdifDSDChConfig();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DSD Channel Config Signal -> %d \n", props_value);
                }

                g_print("Spdif AAC DecChConfig \n");
                std::int32_t set_channel = 2;
                properties_handler->updateSpdifDecChConfig(set_channel);

                g_print("Spdif AAC Dual Mono \n");
                std::int32_t set_DualMono = 2;
                properties_handler->updateSpdifDDPDualMono(set_DualMono);

            } else if (detected_format == "DTS") {
                ErrorCode result = ADK_SI_OK;
                uint32_t prop_value;
                std::tie(result, prop_value) = properties_handler->readSpdifDecSamplFreq(); /* Integrated Decoder System Get Property */
                if (result == ADK_SI_OK) {
                    g_print("Spdif Decode Sample Frequency Signal -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                std::tie(result, prop_value) = properties_handler->readSpdifOutputsamplingfrequency(); /* Integrated Decoder System Get Property */
                if (result == ADK_SI_OK) {
                    g_print("Spdif Output Sampling Frequency -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                std::tie(result, prop_value) = properties_handler->readSpdifDTSSamplerate();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DTS Sample Rate Signal -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                std::tie(result, prop_value) = properties_handler->readSpdifDTSProgChMask();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DTS Program Channel Mask Signal -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                std::tie(result, prop_value) = properties_handler->readSpdifDTSXllsamplerate();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DTS Xllsample rateS ignal -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                int32_t value;
                std::tie(result, value) = properties_handler->readSpdifDecChConfig(); /* Integrated Decoder System Get Property */
                if (result == ADK_SI_OK) {
                    g_print("Spdif Decode Channel Configuration Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readSpdifDTSBitrate();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DTS BitRate Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readSpdifDTSEsMatrixFlag();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DTS ES Matrix Flag Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readSpdifDTSXchFlag();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DTS Xch Flag Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readSpdifDTSX96Flag();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DTS X96 Flag Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readSpdifDTSDialogueNormalization();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DTS Dialogue Normalization Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readSpdifDTSExtensionMask();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DTS Extension Mask Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readSpdifDTSProgChMask();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DTS Prog ChMask Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readSpdifDTSEmbeddeddownmixselect();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DTS Embedded downmix select Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readSpdifDTSStreamType();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DTS Stream Type Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readSpdifDTSStreamType();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DTS Stream Type Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readSpdifDTSStreamType();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DTS Stream Type Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readSpdifDTSDecodeInfo();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DTS DecodeInfo Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readSpdifDTSCoreBitRate();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DTS CoreBitRate Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readSpdifDTSObjectNum();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DTS ObjectNum Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readSpdifDTSDialogueControlAvailability();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DTS Dialogue Control Availability Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readSpdifDTSAnalogCompensationGain();
                if (result == ADK_SI_OK) {
                    g_print("Spdif DTS Analog Compensation Gain Signal -> %d \n", static_cast<int>(value));
                }

                /* Spdif DTS Set parameters */

                g_print("Spdif DTS DecChConfig \n");
                std::int32_t set_channel = 2;
                properties_handler->updateSpdifDecChConfig(set_channel);

                g_print("Spdif DTS Dual Mono \n");
                std::int32_t set_DualMono = 2;
                properties_handler->updateSpdifDDPDualMono(set_DualMono);

                g_print("Spdif DTS Dtsx Drcpercent \n");
                std::int32_t set_DyRange = 2;
                properties_handler->updateSpdifDtsxDrcpercent(set_DyRange);

                if (result != ADK_SI_OK) {
                    g_print("Spdif DTS Decoder Restart \n");
                    std::string format = "DTS";
                    methods_handler->spdifDecodeRestart(format);
                }
            } else if ((detected_format == "MAT") || (detected_format == "THD CH") || (detected_format == "THD ATMOS")) {
                ErrorCode result = ADK_SI_OK;
                uint32_t prop_value;
                std::tie(result, prop_value) = properties_handler->readSpdifMATFbach();
                if (result == ADK_SI_OK) {
                    g_print("Spdif MAT Fbach Signal -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                std::tie(result, prop_value) = properties_handler->readSpdifMATTrueHdSync();
                if (result == ADK_SI_OK) {
                    g_print("Spdif MAT TrueHDSync Signal -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                std::tie(result, prop_value) = properties_handler->readSpdifDecSamplFreq(); /* Integrated Decoder System Get Property */
                if (result == ADK_SI_OK) {
                    g_print("Spdif Decode Sample Frequency Signal -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                std::tie(result, prop_value) = properties_handler->readSpdifOutputsamplingfrequency(); /* Integrated Decoder System Get Property */
                if (result == ADK_SI_OK) {
                    g_print("Spdif Output Sampling Frequency -> %lu \n", static_cast<unsigned long>(prop_value));
                }
                int32_t value;
                std::tie(result, value) = properties_handler->readSpdifDecChConfig(); /* Integrated Decoder System Get Property */
                if (result == ADK_SI_OK) {
                    g_print("Spdif Decode Channel Configuration Signal -> %d \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readSpdifMATFbbch();
                if (result == ADK_SI_OK) {
                    g_print("Spdif MAT Fbbch Signal -> %lu \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readSpdifMATGainRequired();
                if (result == ADK_SI_OK) {
                    g_print("Spdif MAT Gain Required Signal -> %lu \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readSpdifMATFbaSurroundCh();
                if (result == ADK_SI_OK) {
                    g_print("Spdif Fba Surround Ch Signal -> %lu \n", static_cast<int>(value));
                }
                std::tie(result, value) = properties_handler->readSpdifMATFbaDialogueNormalization();
                if (result == ADK_SI_OK) {
                    g_print("Spdif MAT Fba Dialogue Normalization Signal -> %lu \n", static_cast<int>(value));
                }
                std::string props_value;
                std::tie(result, props_value) = properties_handler->readSpdifMATStreamtype();
                if (result == ADK_SI_OK) {
                    g_print("Spdif MAT Stream type Signal -> %s \n", props_value.c_str());
                }

                /* Spdif MAT Set parameters */
                g_print("Spdif DTS DecChConfig \n");
                std::int32_t set_channel = 2;
                properties_handler->updateSpdifDecChConfig(set_channel);

                g_print("Spdif DTS Dual Mono \n");
                std::int32_t set_DualMono = 2;
                properties_handler->updateSpdifDDPDualMono(set_DualMono);

                if (result != ADK_SI_OK) {
                    g_print("Spdif MAT Decoder Restart \n");
                    std::string format = "MAT";
                    methods_handler->spdifDecodeRestart(format);
                }
            } else {
                g_print("*********PCM Zero Packet************\n");
                g_print("Spdif format detected on %s obj_path \n", obj_path.c_str());
                g_print("Spdif Detected Format : %s \n", detected_format.c_str());
            }
        });

    ErrorCode result = ADK_SI_OK;
    uint32_t prop_value;
    std::tie(result, prop_value) = properties_handler->readHdmiDDPCustomChMap();
    if (result == ADK_SI_OK) {
        g_print("HDMI DDP Custom ChMap %lu \n", static_cast<unsigned long>(prop_value));
    }
    int32_t value;
    std::tie(result, value) = properties_handler->readHdmiDDPLfe();
    if (result == ADK_SI_OK) {
        g_print("HDMI DDP Lfe %d \n", static_cast<int>(value));
    }
    std::tie(result, value) = properties_handler->readHdmiDDPDualMono();
    if (result == ADK_SI_OK) {
        g_print("HDMI DualMono %d \n", static_cast<int>(value));
    }

    /* External Jack Detection*/

    CreateSourceIn in_arg;
    in_arg.setEncoding("dsd");
    in_arg.setRate(44100);
    in_arg.setFormat("s24le");
    in_arg.setChannelMap("front-left,front-right");
    std::unordered_map<std::string, uint32_t> extra_configs = {{"dsd-rate", 64}};
    in_arg.setExtraConfigs(extra_configs);
    result = methods_handler->createSource(in_arg, "/org/pulseaudio/ext/qahw/port/hdmi_in");
    g_print("CreateSource result %d \n", result);

    /* Run mainloop */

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
