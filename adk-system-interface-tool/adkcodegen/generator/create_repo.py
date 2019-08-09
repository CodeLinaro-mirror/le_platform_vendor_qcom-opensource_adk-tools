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


import json
import pprint
import re
import logging
from collections import OrderedDict
from types import SimpleNamespace
from .utils import generate_key as KeyGen


FORMAT = '%(asctime)-15s %(message)s'
logging.basicConfig(format=FORMAT)

logger = logging.getLogger("CreateRepository")
logger.setLevel(logging.INFO)


class DBusTypes:

    TYPE_MAP = {
        "INT16": "int16_t",
        "UINT16": "uint16_t",
        "INT32": "int32_t",
        "UINT32": "uint32_t",
        "INT64": "int64_t",
        "UINT64": "uint64_t",
        "DOUBLE": "double",
        "BYTE": "uint8_t []",
        "STRING": "std::string",
        "SIGNATURE": "std::string",
        "OBJECT_PATH": "std::string",
        "BOOLEAN": "bool",
        "ARRAY": "vector",
        "STRUCT": "Struct",
        "DICT_ENTRY": "unordered_map",
        "VARIANT": "Struct"
    }

    FMT_MAP = {
        "n": "int16_t",
        "q": "uint16_t",
        "i": "int32_t",
        "u": "uint32_t",
        "x": "int64_t",
        "t": "uint64_t",
        "d": "double",
        "y": "uint8_t []",
        "s": "std::string",
        "g": "std::string",
        "o": "std::string",
        "b": "bool",
        "a": "vector",
        "()": "Struct",
        "{}": "unordered_map",
        "v": "Struct"
    }

    CPP_NATIVE_TYPES = list(FMT_MAP.values())

    ALLOWED_FMT_CHAR = "".join(list(FMT_MAP.keys()))

    @staticmethod
    def is_supported(fmt):
        for c in fmt:
            if c not in DBusTypes.ALLOWED_FMT_CHAR:
                return False
        return True


# TODO Make this part of parse context
AdkTypes = OrderedDict()


class TypeDescriptor:
    """
    Info on Type object
    """
    def __init__(self, cpp_type, dbus_fmt=None, is_adk_type=True,
                 is_array=False, is_dict=False, key_type=None):
        self.cpp_type = cpp_type
        self.is_adk_type = is_adk_type
        if not dbus_fmt:
            self.dbus_fmt = ""
        else:
            self.dbus_fmt = dbus_fmt
        self.is_array = is_array
        self.is_dict = is_dict
        self.key_type = key_type

    def __repr__(self):
        repr = {}
        for k in ["is_array", "is_dict", "key_type", "cpp_type", "dbus_fmt", "is_adk_type"]:
            if k.startswith("__") or hasattr(k, "__call__"):
                continue
            repr[k] = getattr(self, k)
        return pprint.pformat(repr, indent=4)

    def dump(self):
        return {"is_array": self.is_array, "is_dict": self.is_dict, "key_type": self.key_type,
                "cpp_type": self.cpp_type, "dbus_fmt": self.dbus_fmt, "is_adk_type": self.is_adk_type}


class BaseType:
    """
    Base Type
    """
    def add_dependent(self, dep):
        assert isinstance(dep, BaseType), "Trying to add Invalid type as dependent"
        if dep.cpp_type not in [_.cpp_type for _ in self.dependents]:
            self.dependents.append(dep)

    def __repr__(self):
        repr = {}
        for k in ["desc", "dependents", "members", "resolved"]:
            if k.startswith("__") or hasattr(k, "__call__"):
                continue
            if k == "dependents":
                repr[k] = [_.cpp_type for _ in getattr(self, k)]
            elif k == "members":
                repr[k] = {m: t.desc for m, t in getattr(self, k).items()}
            else:
                try:
                    repr[k] = getattr(self, k)
                except:
                    pass
        return pprint.pformat(repr, indent=4)

    def dump(self):
        desc_dump = None
        if self.desc:
            desc_dump = self.desc.dump()
        return {"desc": desc_dump, "dependent_types": [_.cpp_type for _ in self.dependents],
                "member_of": self.memberOf,
                "members": {n: _.dump() for n, _ in self.members.items()},
                "order": list(self.members.keys()), "resolved": self.resolved,
                "description": self.description
                }


class UnResolvedType(BaseType):
    """
    Type for which complete definition has not been found.
    """
    def __init__(self, cpp_type, dependents=None, memberOf=None, description=None):
        logger.debug("Could not resolve_deps %s for now" % cpp_type)
        self.cpp_type = cpp_type
        if not dependents:
            self.dependents = []
        else:
            self.dependents = dependents
        self.resolved = False
        self.is_adk_type = True
        self.desc = None
        self.members = {}
        self.memberOf = memberOf
        self.description = description


class Type(BaseType):
    """
    Base Type for all type identifications.
    """
    def __init__(self, desc, cpp_type=None, dependents=None, members=None, memberOf=None, description=None):
        self.desc = desc
        if not cpp_type:
            self.cpp_type = self.desc.cpp_type
        else:
            self.cpp_type = cpp_type
        if not self.desc.is_adk_type:
            self.resolved = True
        else:
            # Always resolve_deps after creation is complete
            self.resolved = False
        if not dependents:
            # Make sure each is type Type
            self.dependents = []
        else:
            self.dependents = dependents
        if not members:
            self.members = {}
        else:
            # Make sure each is type Type
            self.members = members
        self.memberOf = memberOf
        self.description = description

    @property
    def is_adk_type(self):
        return self.desc.is_adk_type

    def complete_cpp_type(self):
        if self.desc.is_array:
            return "std::vector<%s>" % self.cpp_type
        if self.desc.is_dict:
            return "std::unordered_map<%s, %s>" % (self.desc.key_type, self.cpp_type)
        return self.cpp_type

    def add_member(self, name, member):
        """
        Add member to structure (Type)
        :param name:
        :param member:
        :return:
        """
        # Check type
        if name in self.members:
            logger.debug("%s already added")
            return
        self.members[name] = member
        self.resolved &= member.resolved

    @staticmethod
    def parse_dbus_fmt(dbus_fmt):
        """
        Parse dbus type format
        :param dbus_fmt:
        :return:
        """
        is_array = False
        is_dict = False
        is_adk_type = False
        k_t = None
        t = None

        if dbus_fmt.startswith("{") or dbus_fmt.startswith("a{"):
            is_dict = True
            idx = dbus_fmt.index("{")
            k_t = DBusTypes.FMT_MAP[dbus_fmt[idx + 1]]
            if dbus_fmt[idx + 2] == "(":
                t = dbus_fmt[idx + 3:-2]
                # is_adk_type = True
                assert dbus_fmt[-2] == ")" and dbus_fmt[-1] == "}", "Invalid format"
            else:
                t = DBusTypes.FMT_MAP[dbus_fmt[idx + 2]]
                assert dbus_fmt[idx + 3] == "}", "Invalid format"

        elif dbus_fmt.startswith("("):
            t = dbus_fmt[1:-1]
            # is_adk_type = True
            assert dbus_fmt[-1] == ")", "Invalid format"

        elif dbus_fmt.startswith("/"):
            t = dbus_fmt
            # is_adk_type = True

        elif dbus_fmt.startswith("a("):
            t = dbus_fmt[2:-1]
            # is_adk_type = True
            is_array = True
            assert dbus_fmt[-1] == ")", "Invalid format"

        elif dbus_fmt.startswith("a"):
            t = DBusTypes.FMT_MAP[dbus_fmt[1:]]
            # is_adk_type = True
            is_array = True
            #assert dbus_fmt[-1] == ")", "Invalid format"

        elif dbus_fmt not in DBusTypes.FMT_MAP:
            t = dbus_fmt
            # is_adk_type = True
        else:
            t = DBusTypes.FMT_MAP[dbus_fmt]

        return TypeDescriptor(cpp_type=t, dbus_fmt=dbus_fmt, is_adk_type=is_adk_type,
                              is_array=is_array, is_dict=is_dict, key_type=k_t)

    @staticmethod
    def compute_dbus_fmt(tp):
        print ("CALLED")
        assert isinstance(tp, Type) and tp.resolved, "Invalid type for compute_dbus_fmt"
        if tp.desc.dbus_fmt:
            return tp.desc.dbus_fmt
        fmt = ""
        for mem_info in tp.members.values():
            assert mem_info.resolved, "Invalid type for compute_dbus_fmt"
            if mem_info.is_adk_type:
                fmt += + "(" + Type.compute_dbus_fmt(mem_info) + ")"
            else:
                fmt += mem_info.desc.dbus_fmt
        return fmt

    @staticmethod
    def resolve_deps(n_t):
        """
        Resolve dependencies
        :param n_t:
        :return:
        """

        assert isinstance(n_t, Type) and n_t.desc.is_adk_type, "Invalid type resolution requested"

        logger.debug("Resolving dependencies on %s ..." % n_t.cpp_type)

        for m_k, m_v in n_t.members.items():
            if not m_v.resolved:
                if len(m_v.dependents) > 0 or isinstance(AdkTypes[m_v.cpp_type], UnResolvedType):
                    logger.debug("Cant resolve %s" % n_t.cpp_type)
                    return

        for dep in n_t.dependents:
            if_any = True
            for dep_m_k, dep_m_v in dep.members.items():
                if dep_m_v.cpp_type == n_t.cpp_type:
                    dep_m_v.resolved = True
                if_any &= dep_m_v.resolved

            if if_any:
                dep.resolved = True
                if dep.desc.dbus_fmt == "":
                    dep.desc.dbus_fmt = Type.compute_dbus_fmt(dep)
                Type.resolve_deps(dep)
                logger.debug("Resolved %s" % dep.cpp_type)

        logger.debug("Resolved %s" % n_t.cpp_type)

        n_t.resolved = True
        for m_k, m_v in n_t.members.items():
            m_v.resolved = True
            if m_v.is_adk_type and m_v.desc.dbus_fmt == "":
                m_v.desc.dbus_fmt = Type.compute_dbus_fmt(m_v)


    @staticmethod
    def Create(cpp_type=None, dbus_fmt=None, members=None, memberOf=None, description=None, prefix=""):
        """
        Craete Type identifier based on Dbus format
        :param cpp_type:
        :param dbus_fmt:
        :param members:
        :param memberOf:
        :param description:
        :return:
        """
        n_t = None

        # Ideally this should never happen. Types are expected to be derived from dbus_fmt mostly
        if cpp_type in DBusTypes.CPP_NATIVE_TYPES:
            if not dbus_fmt:
                # Or derive it from FMT _MAP
                raise Exception("dbus_fmt missing")
            td = TypeDescriptor(cpp_type=cpp_type, dbus_fmt=dbus_fmt, is_adk_type=False)
            return Type(td)

        if dbus_fmt:
            td = Type.parse_dbus_fmt(dbus_fmt)
            if td.cpp_type not in DBusTypes.CPP_NATIVE_TYPES:
                td.cpp_type = prefix + td.cpp_type
            if memberOf:
                n_t = Type(td, description=description, memberOf=memberOf.cpp_type)
            else:
                n_t = Type(td, description=description)
            if td.is_adk_type:
                if td.cpp_type in AdkTypes and isinstance(AdkTypes[td.cpp_type], UnResolvedType):
                    n_t.dependents = AdkTypes[td.cpp_type].dependents
                else:
                    if td.cpp_type not in AdkTypes:
                        if memberOf:
                            AdkTypes[td.cpp_type] = UnResolvedType(td.cpp_type, memberOf=memberOf.cpp_type)
                        else:
                            AdkTypes[td.cpp_type] = UnResolvedType(td.cpp_type)
                    if not memberOf:
                        # For cases that can be typedefed
                        if td.cpp_type != n_t.cpp_type:
                            AdkTypes[td.cpp_type].add_dependent(n_t)
                    else:
                        assert isinstance(memberOf, Type), "Invalid arg type"
                        AdkTypes[td.cpp_type].add_dependent(memberOf)
        elif members:
            if len(members) > 0:
                td = TypeDescriptor(cpp_type=cpp_type, is_adk_type=True)
                if td.cpp_type not in DBusTypes.CPP_NATIVE_TYPES:
                    td.cpp_type = prefix + td.cpp_type
                n_t = Type(td, description=description)
                if n_t.cpp_type in AdkTypes and isinstance(AdkTypes[n_t.cpp_type], UnResolvedType):
                    n_t.dependents = AdkTypes[n_t.cpp_type].dependents

                # Ignore dbus_fmt
                mem = OrderedDict()
                resolved = True
                if not dbus_fmt:
                    fmt = ""
                for n, m in members.items():
                    m_t = Type.Create(dbus_fmt=m["cpp_type"], members=None, memberOf=n_t, description=m.get("description"), prefix=prefix)
                    if m_t.is_adk_type:
                        if isinstance(AdkTypes[m_t.cpp_type], UnResolvedType) or not AdkTypes[m_t.cpp_type].resolved:
                            resolved = False
                        else:
                            if not dbus_fmt:
                                fmt += "(" + m_t.desc.dbus_fmt + ")"
                    else:
                        if not dbus_fmt:
                            fmt += m_t.desc.dbus_fmt
                    n_t.add_member(n, m_t)
                    mem[n] = m_t
                n_t.resolved = resolved
                if n_t.resolved and not dbus_fmt:
                    n_t.desc.dbus_fmt = fmt

        else:
            raise Exception("Invalid args")

        return n_t


def Formatter(name):
    """
    Remove redundant repetitive characters to be used to generate keys
    :param name:
    :return:
    """
    return str(name).lower().replace(".", "_").lstrip("qti_qualcomm_com")


class DBusService:
    """
    Dbus info Hierarchy starts here
    """

    def __init__(self, name, root_object="/"):
        self.name = name
        self.objects = {}

        # Find a use later
        # self.add_object(root_object)

    def add_object(self, obj):
        if isinstance(obj, DBusService.Object):
            if obj.path not in self.objects:
                self.objects[obj.path] = obj
                self.objects[obj.path].service = self
            else:
                logger.debug("Object %s already added" % obj.path)

    def __repr__(self):
        repr = {}
        for k in ["name", "objects"]:
            repr[k] = getattr(self, k)

        return pprint.pformat(repr, indent=4)

    def dump(self):
        out = {"key": KeyGen(self.name)}
        for path, obj in self.objects.items():
            out[path] = obj.dump()
        return out

    class Object:
        """
        Dbus object info
        """
        def __init__(self, path, *interfaces, **kwargs):
            self.path = path
            self.service = kwargs.get("service", None)
            self.interfaces = {}
            for iface in interfaces:
                self.add_interface(iface)

        def add_interface(self, iface):
            if not isinstance(iface, DBusService.Interface):
                logger.error("Invalid arg %s" % str(iface))
            else:
                if iface.name not in self.interfaces:
                    self.interfaces[iface.name] = iface
                    self.interfaces[iface.name].obj = self
                else:
                    logger.debug("Interface %s already added" % iface.name)

        def get_interface(self, iface_name):
            return self.interfaces.get(iface_name)

        def __repr__(self):
            repr = {}
            for k in ["path", "interfaces"]:
                repr[k] = getattr(self, k)
            return pprint.pformat(repr, indent=4)

        def dump(self):
            out = {}
            for name, iface in self.interfaces.items():
                out[name] = iface.dump()
            return out

    class Interface:
        """
        Dbus interface info
        """
        def __init__(self, name, obj=None, properties=None, methods=None, signals=None):
            self.name = name
            self.obj = obj
            self.properties = {}
            self.methods = {}
            self.signals = {}

            if properties:
                for prop in properties:
                    if isinstance(prop, DBusService.Property):
                        self.add_property(prop)

            if methods:
                for method in methods:
                    if isinstance(method, DBusService.Method):
                        self.methods.append(method)

            if signals:
                for signal in signals:
                    if isinstance(signal, DBusService.Signal):
                        self.signal.append(signal)

        def add_property(self, prop):
            if isinstance(prop, DBusService.Property):
                if prop.name not in self.properties:
                    self.properties[prop.name] = prop
                    self.properties[prop.name].iface = self
                    logger.info("Added new property %s" % prop.name)
                    return True
                else:
                    logger.error("Property %s already added" % prop.name)
            return False

        def add_signal(self, signal):
            if isinstance(signal, DBusService.Signal):
                if signal.name not in self.signals:
                    self.signals[signal.name] = signal
                    self.signals[signal.name].iface = self
                    logger.debug("Added new signal %s" % signal.name)
                    return True
                else:
                    logger.error("Signal %s already added" % signal.name)
            return False

        def add_method(self, method):
            if isinstance(method, DBusService.Method):
                if method.name not in self.methods:
                    self.methods[method.name] = method
                    self.methods[method.name].iface = self
                    logger.info("Added new method %s" % method.name)
                    return True
                else:
                    logger.error("Method %s already added" % method.name)
            return False

        def __repr__(self):
            repr = {}
            for k in ["methods"]:
                repr[k] = getattr(self, k).keys()
            return pprint.pformat(repr, indent=4)

        def dump(self):
            out = {"Properties": {}, "Methods": {}, "Signals": {}}
            for name, prop in self.properties.items():
                out["Properties"][name] = prop.dump()

            for name, method in self.methods.items():
                out["Methods"][name] = method.dump()

            for name, signal in self.signals.items():
                out["Signals"][name] = signal.dump()

            return out

    class Property:
        """
        Dbus property class
        """

        def __init__(self, name, iface=None, cpp_type=None, type_desc=None, dbus_fmt="", access="r", description=None):
            self.name = name
            self.iface = iface
            self.dbus_fmt = dbus_fmt
            self.cpp_type = cpp_type
            self.type_desc = type_desc
            self.access = access
            self.description = description

        @property
        def is_writable(self):
            if "w" in self.access.lower():
                return 1
            return 0

        def __repr__(self):
            repr = {}
            for k in ["name", "iface", "cpp_type", "type_info", "dbus_fmt", "access", "description"]:
                v = getattr(self, k)
                # Below is to avoid infinite recursion when logger.debuging
                if isinstance(v, DBusService.Interface):
                    v = v.name
                repr[k] = v
            return pprint.pformat(repr, indent=4)

        def dump(self):
            type_desc_dump = None
            if isinstance(self.type_desc, TypeDescriptor):
                type_desc_dump = self.type_desc.dump()
            return {
                "name": self.name,
                "dbus_fmt": self.dbus_fmt,
                "type_info": type_desc_dump,
                "access": self.access,
                "description": self.description
            }

    class Method:
        """
        Dbus Method info
        """

        def __init__(self, name, iface=None, in_args=None, out_args=None, in_args_dbus_fmt=None, out_args_dbus_fmt=None,
                     description=None):
            self.name = name
            self.iface = iface
            self.in_args = OrderedDict()
            self.out_args = OrderedDict()
            self.description = description
            self.in_args_dbus_fmt = ""
            self.out_args_dbus_fmt = ""

            if in_args_dbus_fmt:
                self.in_args_dbus_fmt = in_args_dbus_fmt
            if out_args_dbus_fmt:
                self.out_args_dbus_fmt = out_args_dbus_fmt

            if in_args:
                for arg in in_args:
                    assert isinstance(list(arg.values())[0], TypeDescriptor), "Invalid Argument type"
                    self.in_args.update(arg)

            if out_args:
                for arg in out_args:
                    assert isinstance(list(arg.values())[0], TypeDescriptor), "Invalid Argument type"
                    self.out_args.update(arg)

        def __repr__(self):
            repr = {}
            for k in ["name", "iface", "in_args", "out_args", "description"]:
                v = getattr(self, k)
                # Below is to avoid infinite recursion when logger.debuging
                if isinstance(v, DBusService.Interface):
                    v = v.name
                repr[k] = v
            return pprint.pformat(repr, indent=4)

        def dump(self):
            return {
                "name": self.name, "in_args": OrderedDict(((k, {"type_info": v.dump()}) for k, v in self.in_args.items())),
                "in_order": list(self.in_args.keys()),
                "out_args": OrderedDict(((k, {"type_info": v.dump()}) for k, v in self.out_args.items())),
                "out_order": list(self.out_args.keys()),
                "description": self.description
            }

    class Signal:
        """
        Dbus Signal info
        """
        def __init__(self, name, iface=None, associated_property=None, args=None, description=None):
            self.name = name
            self.iface = iface
            self.associated_property = associated_property
            self.args = {}
            self.description = description

            if args:
                for arg in args.values():
                    assert isinstance(arg, TypeDescriptor), "Invalid Argument type"
                self.args = args

        def __repr__(self):
            repr = {}
            for k in ["name", "iface", "associated_property", "args", "description"]:
                v = getattr(self, k)
                # Below is to avoid infinite recursion when logger.debuging
                if isinstance(v, DBusService.Interface):
                    v = v.name
                repr[k] = v
            return pprint.pformat(repr, indent=4)

        def dump(self):
            return {
                "name": self.name,
                "args": {k: {"type_info": v.dump()} for k, v in self.args.items()},
                "description": self.description
            }


class DbusXmlParser:
    """
    Parses xmls that can be stored in a structured repository
    """

    DEFAULT_XMLNS = "http://adkcodegen/dbus_interface"
    ADK_TYPE_XMLNS = "http://adkcodegen/dbus_interface/adk_types"

    def __init__(self, *files):
        self.to_parse = list(*files)
        self.parsed_files = []
        self.desc_t = {}
        self.ctx = SimpleNamespace()
        self.clear_context()

    def clear_context(self):
        self.ctx.curr_file = None
        self.ctx.root = None
        self.ctx.namespace = ""

    def parse_property(self, prop_elem):

        prop_name = prop_elem.get("name")
        attrs = {}
        for attr in prop_elem.findall("{%s}attr" % DbusXmlParser.ADK_TYPE_XMLNS):
            n, t = self.parse_attr(attr)
            attrs[n] = {"cpp_type": t, "description": attr.get("description")}

        if len(attrs) > 0:
            new_t = Type.Create(cpp_type=prop_name, members=attrs)
            if prop_elem.get("override_fmt"):
                new_t.desc.dbus_fmt = prop_elem.get("override_fmt")
                if new_t.desc.dbus_fmt.startswith("a"):
                    new_t.desc.is_array = True
                elif "{" in new_t.desc.dbus_fmt and "}" in new_t.desc.dbus_fmt:
                    new_t.desc.is_dict = True
                    new_t.desc.is_array = False

        else:
            n, t = self.parse_attr(prop_elem)
            new_t = Type.Create(dbus_fmt=t)
            if prop_elem.get("override_fmt"):
                new_t.desc.dbus_fmt = prop_elem.get("override_fmt")

        if prop_name in AdkTypes and AdkTypes[prop_name].cpp_type != new_t.cpp_type:
            logger.debug("Conflicting types found for same property %s .. Ignoring this instance" % prop_name)
            return

        if new_t.is_adk_type:
            Type.resolve_deps(new_t)

        cpp_type = new_t.cpp_type
        if not new_t.is_adk_type:
            cpp_type = new_t.desc.cpp_type

        return DBusService.Property(prop_name,
                                    dbus_fmt=new_t.desc.dbus_fmt,
                                    cpp_type=cpp_type,
                                    type_desc=new_t.desc,
                                    access=prop_elem.get("access"),
                                    description=prop_elem.get("description"))

    def parse_method(self, meth_elem):
        out = {"in": [], "out": []}
        method_name = meth_elem.get("name")

        for arg in meth_elem.findall("{%s}arg" % DbusXmlParser.DEFAULT_XMLNS):
            n, t = self.parse_attr(arg)
            t = Type.Create(dbus_fmt=t)

            if t.cpp_type not in DBusTypes.CPP_NATIVE_TYPES:
                if t.cpp_type not in AdkTypes:
                    AdkTypes[t.cpp_type] = t
                Type.resolve_deps(AdkTypes[t.cpp_type])
                t.resolved = AdkTypes[t.cpp_type].resolved
                if arg.get("override_fmt"):
                    t.desc.dbus_fmt = arg.get("override_fmt")
                else:
                    t.desc.dbus_fmt = ""
            out[arg.get("direction")].append({arg.get("name"): t.desc})

            return DBusService.Method(name=method_name, in_args=out["in"], out_args=out["out"],
                                      description=meth_elem.get("description"))

    def parse_signal(self, sig_elem, iface):
        args = {}
        sig_name = sig_elem.get("name")
        if sig_elem.get("property"):
            try:
                iface.find(
                    "./{%s}property[@name='%s']" % (DbusXmlParser.DEFAULT_XMLNS, sig_elem.get("property")))
            except:
                logger.debug("Failed to find %s " % sig_elem.get("property"))
                return

        for arg in sig_elem.findall("{%s}arg" % DbusXmlParser.DEFAULT_XMLNS):
            n, t = self.parse_attr(arg)

            t = Type.Create(dbus_fmt=t)
            if t.cpp_type not in DBusTypes.CPP_NATIVE_TYPES:
                if t.cpp_type not in AdkTypes:
                    AdkTypes[t.cpp_type] = t
                Type.resolve_deps(AdkTypes[t.cpp_type])
                t.resolved = AdkTypes[t.cpp_type].resolved
            args[n] = t.desc

            return DBusService.Signal(name=sig_name, associated_property=sig_elem.get("property"), args=args,
                                      description=sig_elem.get("description"))

    def parse_attr(self, attr, **namespace):
        """
        Parses adk:attr / attr tag
        :param attr:
        :param namespace:
        :return:
        """
        _n = attr.get("name")
        _t = attr.get("type")
        if not namespace:
            namespace = {"adk": DbusXmlParser.ADK_TYPE_XMLNS}
        # There must be a better way
        _n_t = ""
        start_pos = 0
        for xpath in re.finditer(r'\([\.]?/.*?\)', _t):
            _n_t += _t[start_pos:xpath.start()]
            logger.debug("Search for %s " % xpath.group().strip("(").strip(")"))
            try:
                if xpath.group().startswith("(."):
                    # Use relative path
                    _n_t += "(" + self.ctx.namespace + attr.find(xpath.group().strip("(").strip(")"), namespace).get("name") + ")"
                else:
                    _n_t += "(" + self.ctx.namespace + self.ctx.root.find("./" + xpath.group().strip("(").strip(")"), namespace).get("name") + ")"
            except Exception as e:
                _n_t = re.search(r'@name=[\'"](.*?)[\'"]', _t).group(1)
                logger.debug("Using %s as unresolved type for now" % _n_t)
                return _n, _n_t
            start_pos = xpath.end()
        if start_pos > 0:
            return _n, _n_t + _t[start_pos:]
        else:
            return _n, _t

    def parse(self, file="", key_discovered_cb=None):
        """
        XML parsing starts here
        :param file:
        :return:
        """
        import xml.etree.ElementTree as ET
        if file not in self.parsed_files and file not in self.to_parse:
            self.to_parse.append(file)

        for f in self.to_parse:
            if len(f.strip()) == 0:
                continue
            logger.info("PARSE %s" % f)
            self.ctx.curr_file = f
            try:
                xml = ET.parse(f)
                # Assuming the file follows dbus introspection formatting.
                root = xml.getroot()
                logger.debug(root.tag)
                if root.tag != "{%s}node" % DbusXmlParser.DEFAULT_XMLNS:
                    logger.debug("Incorrect root node")
                    continue
                self.ctx.root = root
                self.ctx.namespace = root.get("namespace")
                if self.ctx.namespace:
                    self.ctx.namespace = self.ctx.namespace.title()
                else:
                    self.ctx.namespace = ""

                for adk_type in root.findall("adk:types/adk:type", {"adk": DbusXmlParser.ADK_TYPE_XMLNS}):
                    name = adk_type.get("name")
                    attrs = {}
                    for attr in adk_type.findall("adk:attr", {"adk": DbusXmlParser.ADK_TYPE_XMLNS}):
                        n, t = self.parse_attr(attr)
                        attrs[n] = {"cpp_type": t, "description": attr.get("description", None)}

                    if len(attrs) > 0:
                        AdkTypes[self.ctx.namespace + name] = Type.Create(cpp_type=name, members=attrs,
                                                                          description=adk_type.get("description"),
                                                                          prefix=self.ctx.namespace)
                    else:
                        AdkTypes[self.ctx.namespace + name] = Type.Create(dbus_fmt=adk_type.get("type"),
                                                                          description=adk_type.get("description"),
                                                                          prefix=self.ctx.namespace)

                    Type.resolve_deps(AdkTypes[self.ctx.namespace + name])

                if root.get("name") not in self.desc_t:
                    self.desc_t[root.get("name")] = DBusService(root.get("name"))

                for x_obj in root.findall("{%s}object" % DbusXmlParser.DEFAULT_XMLNS):
                    obj = DBusService.Object(x_obj.get("path"), service=self.desc_t[root.get("name")])
                    self.desc_t[root.get("name")].add_object(obj)

                    for interface in x_obj.findall("{%s}interface" % DbusXmlParser.DEFAULT_XMLNS):
                        iface = DBusService.Interface(interface.get("name"), obj=obj)

                        for ch in interface.getchildren():
                            if ch.tag == "{%s}property" % DbusXmlParser.DEFAULT_XMLNS:
                                new_prop = self.parse_property(ch)
                                if iface.add_property(new_prop):
                                    if key_discovered_cb:
                                        key_discovered_cb(new_prop)
                            elif ch.tag == "{%s}signal" % DbusXmlParser.DEFAULT_XMLNS:
                                new_sig = self.parse_signal(ch)
                                if iface.add_property(new_sig):
                                    if key_discovered_cb:
                                        key_discovered_cb(new_sig)
                            elif ch.tag == "{%s}method" % DbusXmlParser.DEFAULT_XMLNS:
                                new_method = self.parse_method(ch)
                                if iface.add_method(new_method):
                                    if key_discovered_cb:
                                        key_discovered_cb(new_method)

                        obj.add_interface(iface)
                    self.desc_t[root.get("name")].add_object(obj)

            except Exception as e:
                import traceback
                traceback.print_exc()
                logger.error("FAILED to parse %s with error %s" % (f, str(e)))


def main():
    import os
    import argparse

    data = {"properties": OrderedDict(), "methods": OrderedDict(), "signals": OrderedDict()}

    def key_discovered(item):
        if isinstance(item, DBusService.Property):
            key = KeyGen(item.iface.obj.service.name, obj_path=item.iface.obj.path, iface=item.iface.name,
                         prop=item.name)
            data["properties"][key] = item.dump()
            data["properties"][key].update({"svc": item.iface.obj.service.name, "obj_path": item.iface.obj.path,
                                            "iface": item.iface.name, "supported": True})
        elif isinstance(item, DBusService.Method):
            key = KeyGen(item.iface.obj.service.name, obj_path=item.iface.obj.path, iface=item.iface.name,
                         method=item.name)
            data["methods"][key] = item.dump()
            data["methods"][key].update({"svc": item.iface.obj.service.name, "obj_path": item.iface.obj.path,
                                         "iface": item.iface.name, "supported": True})
        elif isinstance(item, DBusService.Signal):
            key = KeyGen(item.iface.obj.service.name, obj_path=item.iface.obj.path, iface=item.iface.name,
                         sig=item.name)
            data["signals"][key] = item.dump()
            data["signals"][key].update({"svc": item.iface.obj.service.name, "obj_path": item.iface.obj.path,
                                         "iface": item.iface.name, "supported": True})

    parser = argparse.ArgumentParser(description='ADK interface Repository creator')
    parser.add_argument("--xml-dir",
                        dest="xml_path",
                        action="store",
                        default="xmls",
                        help="Location of xmls with dbus interface definitions")

    parser.add_argument("--debug",
                        dest="debug",
                        action="store_true",
                        default=False,
                        help="Enable debug logs")

    args = parser.parse_args()

    if args.debug:
        logger.setLevel(logging.DEBUG)

    xmlparser = DbusXmlParser([os.path.join(args.xml_path, x) for x in os.listdir(args.xml_path)])
    xmlparser.parse(key_discovered_cb=key_discovered)
    dump_dict = {"Types": {k: v.dump() for k, v in AdkTypes.items()}}
    logger.debug("***************")
    dump_dict["dbus_info"] = data
    f = open("repo.json", "w")
    f.write(json.dumps(dump_dict, indent=4))
    f.close()


if __name__ == "__main__":
    main()
