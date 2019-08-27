"""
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
"""


import sys
import re
import logging
import json
import pprint
from collections import OrderedDict

from .create_repo import DBusTypes, Type, TypeDescriptor

FORMAT = '%(asctime)-15s %(message)s'
logging.basicConfig(format=FORMAT)

logger = logging.getLogger("adk_code_generator")
logger.setLevel(logging.INFO)

AdkTypes = {}


class CustomOrderedDict(OrderedDict):
    """
    An OrderDict wrapper class to help compensate jinja dict limitations
    """
    def len(self):
        return len(self)

    def at(self, idx):
        return self[list(self.keys())[idx]]

    def keys(self):
        return list(super().keys())



class Property:
    """
    App property class
    """
    def __init__(self, **kwargs):
        self.name = kwargs["name"]
        for k, v in kwargs.items():
            setattr(self, k, v)

    @property
    def is_writable(self):
        if "w" in self.adk_map.access.lower():
            return 1
        return 0

    def __repr__(self):
        repr = {}
        for k in dir(self):
            if not k.startswith("__"):
                repr[k] = getattr(self, k)
        return pprint.pformat(repr, indent=4)


class Method:
    """
    A User Method info class
    """

    def __init__(self, **kwargs):
        self.name = kwargs["name"]
        for k, v in kwargs.items():
            setattr(self, k, v)

    def __repr__(self):
        repr = {}
        for k in dir(self):
            if not k.startswith("__"):
                repr[k] = getattr(self, k)
        return pprint.pformat(repr, indent=4)


class AppInterface:
    """
    App Interface generator class
    """
    def __init__(self, **kwargs):
        self.name = kwargs["name"]
        self.type = kwargs["type"]
        self.__prop_cache = []
        self.__method_cache = []
        self.__signal_cache = []
        self.properties = []
        self.methods = []
        self.signals = []
        for k, v in kwargs.items():
            if k == "properties":
                for prop, prop_info in v.items():
                    try:
                        if "adk_map" not in prop_info:
                            logger.error("adk_map not provided for %s::%s .. discarding" % (self.name, prop))
                            continue
                        self.__prop_cache.append(prop)
                        self.properties.append(Property(**prop_info))
                    except Exception as e:
                        logger.error("Failed to parse App property %s" % str(e))
            else:
                setattr(self, k, v)

    def add_property(self, prop, **prop_info):
        """
        Add adk-meta data property to app interface
        :param prop: Property name
        :param prop_info: Property info
        :return:
        """
        logger.debug("Adding property %s" % prop)
        if prop in self.__prop_cache:
            logger.info("%s property already present .. ignoring" % prop)
            return
        if "adk_map" not in prop_info:
            logger.error("adk_map not provided for %s::%s .. discarding" % (self.name, prop))
        self.__prop_cache.append(prop)
        prop_info["name"] = prop
        self.properties.append(Property(**prop_info))

    def add_method(self, method, **method_info):
        """
        Add adk-meta data property to app interface
        :param prop: method name
        :param prop_info: method info
        :return:
        """
        logger.debug("Adding method %s" % method)
        if method in self.__method_cache:
            logger.info("%s method already present .. ignoring" % method)
            return
        if "adk_map" not in method_info:
            logger.error("adk_map not provided for %s .. discarding" % method)
        self.__method_cache.append(method)
        method_info["name"] = method
        m = Method(**method_info)
        self.methods.append(m)

    def add_signal(self, signal, **signal_info):
        """
        Add adk-meta data property to app interface
        :param prop: signal name
        :param prop_info: signal info
        :return:
        """
        logger.debug("Adding signal %s" % signal)
        if signal in self.__signal_cache:
            logger.info("%s signal already present .. ignoring" % signal)
            return
        if "adk_map" not in signal_info:
            logger.error("adk_map not provided for %s .. discarding" % signal)
        self.__signal_cache.append(signal)
        signal_info["name"] = signal
        logger.info("Reached add_signal function")
        sig = Method(**signal_info)
        self.signals.append(sig)

    def __repr__(self):
        pprint.pformat(self.properties, indent=4)
        pprint.pformat(self.methods, indent=4)
        pprint.pformat(self.signals, indent=4)


class JsonParser:
    """
    Parse input json files that would then get used for rendering Jinja templates
    """

    iface_types = {}

    @classmethod
    def register(cls, iface_cls):
        """
        register all the support IPC types
        :param iface_cls: JsonParser
        :return: None
        """
        cls.iface_types.setdefault(iface_cls.ID, iface_cls)

    def __init__(self, app_json=None, adk_map_json=None):
        """
        Initialize with the input json files
        :param app_json:
        :param adk_map_json:
        """
        self.app_json_file = app_json
        self.adk_map_json_file = adk_map_json
        self.iface_def = {}
        self.meta_key_idx = []
        self.adk_map_extras = {"dbus": {}}

    def build_types(self, json_dict):
        """
        Build AdkTypes
        :param json_dict: Json dictionary from repo.json
        :return:
        """
        for tp, tp_info in json_dict.items():
            if tp in AdkTypes:
                logger.debug("%s already found .. Ignoring this instance .. check" % tp)
                continue
            try:
                members = OrderedDict()
                for m_name in tp_info["order"]:
                    m_info = tp_info["members"][m_name]
                    members[m_name] = Type(desc=TypeDescriptor(**m_info["desc"]),
                                           cpp_type=m_info["desc"]["cpp_type"],
                                           description=m_info["description"])
                AdkTypes[tp] = Type(desc=TypeDescriptor(**tp_info["desc"]),
                                    cpp_type=tp_info["desc"]["cpp_type"],
                                    description=tp_info["description"], members=members)
            except Exception as e:
                logger.error("Failed to get type %s" % e)

    def sort_type_dependencies(self):
        """
        Perform a kind of topological Sort AdkTypes, such that dependencies get to be declared first
        :return: Ordered Dictionary of sorted types
        """
        def sort_dep(tp, out):
            if tp.cpp_type in out:
                return
            for mem, mem_info in tp.members.items():
                if mem_info.is_adk_type:
                    if mem_info.cpp_type in out:
                        continue
                    sort_dep(mem_info, out)
                    out[mem_info.cpp_type] = mem_info
            if tp.cpp_type in out:
                logger.debug("Cyclic dependency detected")
            out[tp.cpp_type] = tp

        used_types = []
        for iface, iface_info in self.iface_def.items():
            if iface_info.type == "method":
                for arg in iface_info.methods[0].adk_map.in_args.values():
                    if arg.is_adk_type and arg.cpp_type in AdkTypes and arg.cpp_type not in used_types:
                        used_types.append(AdkTypes[arg.cpp_type])
                for arg in iface_info.methods[0].adk_map.out_args.values():
                    if arg.is_adk_type and arg.cpp_type in AdkTypes and arg.cpp_type not in used_types:
                        used_types.append(AdkTypes[arg.cpp_type])
            if iface_info.type == "signal":
                for arg in iface_info.signals[0].adk_map.args.values():
                    if arg.is_adk_type and arg.cpp_type is AdkTypes and arg.cpp_type not in used_types:
                        used_types.append(AdkTypes[arg.cpp_type])

            for prop in iface_info.properties:
                if prop.adk_map.is_adk_type and (prop.adk_map.detail.type_info.cpp_type in AdkTypes) and (
                        prop.adk_map.detail.type_info.cpp_type not in used_types):
                    used_types.append(AdkTypes[prop.adk_map.detail.type_info.cpp_type])

        sorted_types = OrderedDict()
        for tp in used_types:
            sort_dep(tp, sorted_types)

        return sorted_types

    def parse(self):
        """
        Does the parsing
        """
        with open(self.app_json_file, encoding='utf-8', errors='ignore') as json_data:
            app_dict = json.load(json_data, strict=False)

        with open(self.adk_map_json_file, encoding='utf-8', errors='ignore') as json_data:
            adk_map_json_dict = json.load(json_data, strict=False)

        self.build_types(adk_map_json_dict["Types"])

        if "properties" in app_dict.keys():
            for iface, iface_info in app_dict["properties"].items():
                self.iface_def[iface] = AppInterface(name=iface, type="property")
                for prop, prop_info in iface_info["properties"].items():

                    if "adk_map" not in prop_info:
                        logger.error("adk_map missing for %s::%s" % (iface, prop))
                        continue

                    if prop_info["adk_map"] not in adk_map_json_dict["dbus_info"]["properties"]:
                        logger.info("Not generating for %s::%s , as no such entry is present in adk-meta-data provided" % (iface, prop))
                        logger.error(" prop_info['adk_map'] : %s" % prop_info["adk_map"])
                        continue

                    logger.info("Generating for %s::%s" % (iface, prop))

                    try:
                        _prop_info = adk_map_json_dict["dbus_info"]["properties"][prop_info["adk_map"]]
                        if not _prop_info["supported"]:
                            logger.error("Property %s is not supported .. Skipping" % prop_info["adk_map"])
                            continue
                        _prop_info.pop("supported")
                        prop_info["adk_map"] = JsonParser.iface_types["dbus"]("property", **_prop_info)
                        self.iface_def[iface].add_property(prop, **prop_info)
                    except Exception as e:
                        logger.error("Parsing for %s failed with exception %s" % (iface, str(e)))
                        raise e

        if "methods" in app_dict.keys():
            for method, method_info in app_dict["methods"].items():
                if "adk_map" not in method_info:
                    logger.error("adk_map missing for %s" % method)
                    continue

                if method_info["adk_map"] not in adk_map_json_dict["dbus_info"]["methods"]:
                    logger.info("Not generating for %s, as no such entry is present in adk-meta-data provided" % method)
                    logger.error("method_info['adk_map'] : %s" % method_info["adk_map"])
                    continue

                logger.info("Generating for method %s" % method)
                try:
                    _meth_info = adk_map_json_dict["dbus_info"]["methods"][method_info["adk_map"]]
                    if not _meth_info["supported"]:
                        logger.error("Method %s is not supported .. Skipping" % method_info["adk_map"])
                        continue
                    _meth_info.pop("supported")
                    method_info["adk_map"] = JsonParser.iface_types["dbus"]("method", **_meth_info)
                    self.iface_def[method] = AppInterface(name=method, type="method")
                    self.iface_def[method].add_method(method, **method_info)
                except Exception as e:
                    logger.error("Parsing for %s failed with exception %s" % (method, str(e)))
                    raise e

        if "signals" in app_dict.keys():
            for signal, signal_info in app_dict["signals"].items():
                if "adk_map" not in signal_info:
                        logger.error("adk_map missing for %s" % signal)
                        continue

                if signal_info["adk_map"] not in adk_map_json_dict["dbus_info"]["signals"]:
                    logger.info("Not generating for %s, as no such entry is present in adk-meta-data provided" % signal)
                    logger.error("signal_info['adk_map'] : %s" % signal_info["adk_map"])
                    continue

                logger.info("Generating for signal %s" % method)
                try:
                    _sig_info = adk_map_json_dict["dbus_info"]["signals"][signal_info["adk_map"]]
                    if not _sig_info["supported"]:
                        logger.error("Signal %s is not supported .. Skipping" % signal_info["adk_map"])
                        continue
                    _sig_info.pop("supported")
                    signal_info["adk_map"] = JsonParser.iface_types["dbus"]("signal", **_sig_info)
                    self.iface_def[signal] = AppInterface(name=signal, type="signal")
                    self.iface_def[signal].add_signal(signal, **signal_info)
                except Exception as e:
                    logger.error("Parsing for %s failed with exception %s" % (signal, str(e)))
                    raise e

        return self.iface_def


class BaseInterfaceInfo:
    """
    Base Interface class for all IPC types
    """
    def __init__(self, name, **iface_info):
        self.name = name
        for k, v in iface_info.items():
            setattr(self, k, v)

    def __repr__(self):
        repr = {}
        for k in dir(self):
            if not k.startswith("_"):
                repr[k] = getattr(self, k)
        return pprint.pformat(repr, indent=4)


@JsonParser.register
class DbusInterfaceInfo(BaseInterfaceInfo):
    """
    Dbus interface class
    """
    ID = "dbus"

    class _DbusBase:
        """
        Dbus Property and Method common block
        """

        def __eq__(self, other):
            try:
                for k in dir(self):
                    if not k.startswith("_"):
                        if getattr(self, k) != getattr(other, k):
                            return False
                return True
            except:
                return False

        def __repr__(self):
            repr = {}
            for k in dir(self):
                if not k.startswith("_"):
                    repr[k] = getattr(self, k)
            return pprint.pformat(repr, indent=4)

    class _Property(_DbusBase):
        """
        adk map property class
        """
        def __init__(self, name, svc, obj_path, iface, dbus_fmt, type_info=None, access="read", description=None):
            self.name = name
            self.svc = svc
            self.obj_path = obj_path
            self.iface = iface
            self.dbus_fmt = dbus_fmt
            assert not type_info or isinstance(type_info, TypeDescriptor), "Invalid type_info argument"
            # TODO : Remove this hack
            if type_info.cpp_type not in DBusTypes.CPP_NATIVE_TYPES:
                type_info.is_adk_type = True
            self.type_info = type_info
            self.access = access
            self.description = description

        @property
        def cpp_type(self):
            """
            Returns a fully constructed c++ type based on type_info
            :return:
            """
            if self.type_info.is_array:
                return "std::vector<%s>" % self.type_info.cpp_type
            if self.type_info.is_dict:
                return "std::unordered_map<%s, %s>" % (self.type_info.key_type, self.type_info.cpp_type)
            return self.type_info.cpp_type

    class _Method(_DbusBase):
        """
        adk map Method class
        """

        def __init__(self, name, svc, obj_path, iface, in_args=None, in_order=None, out_args=None, out_order=None,
                     description=None):
            self.name = name
            self.svc = svc
            self.obj_path = obj_path
            self.iface = iface
            self.in_args = CustomOrderedDict()
            self.in_order = in_order
            self.out_args = CustomOrderedDict()
            self.out_order = out_order
            self.in_arg_dbus_fmt = ""
            self.out_arg_dbus_fmt = ""

            if in_args:
                for name, arg_type_info in in_args.items():
                    assert not arg_type_info or isinstance(arg_type_info, TypeDescriptor), "Invalid type_info argument"
                    if arg_type_info.cpp_type not in DBusTypes.CPP_NATIVE_TYPES:
                        arg_type_info.is_adk_type = True
                    self.in_args[name] = arg_type_info
                    if arg_type_info.cpp_type in AdkTypes:
                        if arg_type_info.dbus_fmt:
                            self.in_arg_dbus_fmt += arg_type_info.dbus_fmt
                        else:
                            if arg_type_info.is_array:
                                self.in_arg_dbus_fmt += "a(%s)" % AdkTypes[arg_type_info.cpp_type].desc.dbus_fmt
                            else:
                                self.in_arg_dbus_fmt += AdkTypes[arg_type_info.cpp_type].desc.dbus_fmt
                    else:
                        if arg_type_info.is_array:
                            self.in_arg_dbus_fmt += "%s" % arg_type_info.dbus_fmt
                        else:
                            self.in_arg_dbus_fmt += arg_type_info.dbus_fmt
            if out_args:
                for name, arg_type_info in out_args.items():
                    assert not arg_type_info or isinstance(arg_type_info, TypeDescriptor), "Invalid type_info argument"
                    if arg_type_info.cpp_type not in DBusTypes.CPP_NATIVE_TYPES:
                        arg_type_info.is_adk_type = True
                    self.out_args[name] = arg_type_info

                    if arg_type_info.cpp_type in AdkTypes:
                        if arg_type_info.dbus_fmt:
                            self.out_arg_dbus_fmt += arg_type_info.dbus_fmt
                        else:
                            if arg_type_info.is_array:
                                self.out_arg_dbus_fmt += "a(%s)" % AdkTypes[arg_type_info.cpp_type].desc.dbus_fmt
                            else:
                                self.out_arg_dbus_fmt += AdkTypes[arg_type_info.cpp_type].desc.dbus_fmt
                    else:
                        if arg_type_info.is_array:
                            self.out_arg_dbus_fmt += "%s" % arg_type_info.dbus_fmt
                        else:
                            self.out_arg_dbus_fmt += arg_type_info.dbus_fmt

            self.description = description

    class _Signal(_DbusBase):
        """
        adk map Signal class
        """

        def __init__(self, name, svc, obj_path, iface, args=None, order=None,
                     description=None):
            self.name = name
            self.svc = svc
            self.obj_path = obj_path
            self.iface = iface
            self.args = CustomOrderedDict()
            self.order = order
            self.arg_dbus_fmt = ""

            if args:
                for name, arg_type_info in args.items():
                    assert not arg_type_info or isinstance(arg_type_info, TypeDescriptor), "Invalid type_info argument"
                    if arg_type_info.cpp_type not in DBusTypes.CPP_NATIVE_TYPES:
                        arg_type_info.is_adk_type = True
                    self.args[name] = arg_type_info

                    if arg_type_info.cpp_type in AdkTypes:
                        if arg_type_info.dbus_fmt:
                            self.arg_dbus_fmt += arg_type_info.dbus_fmt
                        else:
                            if arg_type_info.is_array:
                                self.arg_dbus_fmt += "a(%s)" % AdkTypes[arg_type_info.cpp_type].desc.dbus_fmt
                            else:
                                self.arg_dbus_fmt += AdkTypes[arg_type_info.cpp_type].desc.dbus_fmt
                    else:
                        if arg_type_info.is_array:
                            self.arg_dbus_fmt += "%s" % arg_type_info.dbus_fmt
                        else:
                            self.arg_dbus_fmt += arg_type_info.dbus_fmt

            self.description = description


    def __init__(self, prop_type, **iface_info):
        self.name = iface_info["name"]
        if prop_type == "property":
            iface_info["type_info"] = TypeDescriptor(**iface_info["type_info"])
            # pylint: disable=protected-access
            self.detail = type(self)._Property(**iface_info)

        elif prop_type == "method":
            in_args, out_args = {}, {}
            if "in_args" in iface_info:
                for name, arg_type_info in iface_info["in_args"].items():
                    in_args[name] = TypeDescriptor(**arg_type_info["type_info"])
            if "out_args" in iface_info:
                for name, arg_type_info in iface_info["out_args"].items():
                    out_args[name] = TypeDescriptor(**arg_type_info["type_info"])

            iface_info["in_args"] = in_args
            iface_info["out_args"] = out_args
            # pylint: disable=protected-access
            self.detail = type(self)._Method(**iface_info)

        elif prop_type == "signal":
            args = {}
            if "args" in iface_info:
                for name, arg_type_info in iface_info["args"].items():
                    args[name] = TypeDescriptor(**arg_type_info["type_info"])

            iface_info["args"] = args
            # pylint: disable=protected-access
            self.detail = type(self)._Signal(**iface_info)

    def __getattr__(self, k):
        if hasattr(self.detail, k):
            return getattr(self.detail, k)
        elif hasattr(self.detail.type_info, k):
            return getattr(self.detail.type_info, k)
        return object.__getattr__(self, k)

    def __eq__(self, other):
        return (self.detail == other.detail) and (self.name == other.name)


