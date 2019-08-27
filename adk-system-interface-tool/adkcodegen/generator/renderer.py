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


import os
import sys
import re
import logging
from subprocess import call
from jinja2 import Template, Environment, FileSystemLoader, contextfunction
from types import SimpleNamespace
from .utils import getConstStringDef as getConstString

logger = logging.getLogger('adk_code_generator')


class Filters:
    """
    Jinja filters to format names
    """
    @staticmethod
    def lower_case_snake(x):
        return re.sub('([a-z0-9])([A-Z])', r'\1_\2', x).lower().replace(".", "_").replace("/", "_")

    @staticmethod
    def conv_func_name(x):
        return "".join([_[0].upper() + _[1:] for _ in re.split("_|\\.", x)])

    @staticmethod
    def conv_lower_camel(x):
        return x[0].lower() + x[1:]

    @staticmethod
    def remove_namespace_prefix(x):
        return x.rsplit("::", 1)[-1]

    @staticmethod
    def strip_dbus_domain_prefix(x):
        if "." in x:
            return x.split(".", 1)[-1]
        elif "/" in x:
            return x.lstrip("/").split("/", 1)[-1].lstrip("/")
        return x

    @staticmethod
    def conv_dbus_obj(x):
        return x.replace(".", "/")

    @staticmethod
    def conv_enum_name(x):
        return Filters.conv_func_name(x)

    @staticmethod
    def conv_func_name_partial(x):
        return Filters.conv_func_name(x)

    @staticmethod
    def extract_module_submodule(x):
        return "".join([_.title() for _ in x.split(".")[-2:]])

    @staticmethod
    def remove_namespace_from_type(x):
        return x.rsplit("::", 1)[-1]


@contextfunction
def get_ipc_ifaces(context, iface):
    """
    Get dbus interfaces from properties
    :param context: Jinja context
    :param iface: Property objects
    :return: List of dbus interfaces from props
    """
    ifaces = []
    for prop in iface.properties:
        try:
            iface = SimpleNamespace()
            iface.name = prop.adk_map.iface
            iface.obj_path = prop.adk_map.obj_path
            iface.svc = prop.adk_map.svc
            if iface not in ifaces:
                ifaces.append(iface)
        except Exception as e:
            logger.error("Failed to get interfaces from %s" % prop.name)
    return ifaces


@contextfunction
def get_unique_objects(context, adk_meta_data):
    """
    Get unique dbus objects from meta data
    :param context: Jinja context
    :param adk_meta_data: adk meta data
    :return: list of unique dbus objects from meta data
    """
    uniq_objects = {}
    for iface in adk_meta_data:
        if iface.svc not in uniq_objects:
            uniq_objects[iface.svc] = {}
            if iface.object_path not in uniq_objects[iface.svc]:
                uniq_objects[iface.svc][iface.object_path] = iface
    out = []
    for k, v in uniq_objects.items():
        out += list(v.values())
    return out


@contextfunction
def get_all_dbus_ifaces(context, iface_def):
    """
    Get all dbus interfaces
    :param context: Jinja caller context
    :param iface_def: Interface definition
    :return: List of all dbus interfaces
    """
    ifaces = []
    for iface, info in iface_def.items():
        for property in info.properties:
            if property.adk_map.iface not in ifaces:
                ifaces.append(property.adk_map.iface)

        for method in info.methods:
            if method.adk_map.iface not in ifaces:
                ifaces.append(method.adk_map.iface)

        for signal in info.signals:
            if signal.adk_map.iface not in ifaces:
                ifaces.append(signal.adk_map.iface)

    return ifaces


@contextfunction
def get_all_dbus_svc(context, iface_def):
    """
    Get all dbus services
    :param context: Jinja caller context
    :param iface_def: Interface definition
    :return: List of all dbus services
    """
    svc = []
    for iface, info in iface_def.items():
        for property in info.properties:
            if property.adk_map.svc not in svc:
                svc.append(property.adk_map.svc)
        for method in info.methods:
            if method.adk_map.svc not in svc:
                svc.append(method.adk_map.svc)
        for signal in info.signals:
            if signal.adk_map.svc not in svc:
                svc.append(signal.adk_map.svc)
    return svc


@contextfunction
def get_all_dbus_obj(context, iface_def):
    """
    Get all dbus object paths
    :param context: Jinja caller context
    :param iface_def: Interface definition
    :return: List of all dbus object paths
    """
    obj_path = []
    for iface, info in iface_def.items():
        for property in info.properties:
            if property.adk_map.obj_path not in obj_path:
                obj_path.append(property.adk_map.obj_path)

        for method in info.methods:
            if method.adk_map.obj_path not in obj_path:
                obj_path.append(method.adk_map.obj_path)

        for signal in info.signals:
            if signal.adk_map.obj_path not in obj_path:
                obj_path.append(signal.adk_map.obj_path)
    return obj_path


@contextfunction
def get_dbus_iface_user_prop_map(context, iface_def):
    """
    Get All dbus interfaces referred to by a user interface class
    :param context: Jinja caller context
    :param iface_def: Interface definition
    :return: Map of user interface class and list of all dbus interfaces referred to by the class
    """
    iface_prop_map = {}
    for iface, info in iface_def.items():
        for property in info.properties:
            if property.adk_map.iface not in iface_prop_map:
                iface_prop_map[property.adk_map.iface] = [iface]
            elif iface not in iface_prop_map[property.adk_map.iface]:
                iface_prop_map[property.adk_map.iface].append(iface)
    return iface_prop_map


@contextfunction
def getConstStringDef(context, **kwargs):
    return getConstString(**kwargs)


@contextfunction
def getAttrDef(context, attr):
    return context.attr_strings[attr]


@contextfunction
def get_g_variant_type_api(context, type_name):
    """
    Get corresponding g_variant_get_* functiont be used for a given type.
    :param context: Jinja caller context
    :param type_name: c++ type
    :return: Appropriate g_variant_get_* function for the given type
    """
    api_map = {
        "int16_t": "g_variant_get_int16",
        "uint16_t": "g_variant_get_uint16",
        "int32_t": "g_variant_get_int32",
        "uint32_t": "g_variant_get_uint32",
        "int64_t": "g_variant_get_int64",
        "uint64_t": "g_variant_get_uint64",
        "double": "g_variant_get_double",
        "std::string": "g_variant_get_string",
        "bool": "g_variant_get_boolean"
    }
    return api_map[type_name]


class Renderer:
    """
    Renders Jinja templates
    """

    def __init__(self, **data):
        self.data = data

    def render(self, in_file=None, out_dir="."):
        """
        Jinja renderer
        :param in_file: Template file
        :param out_dir: Output directory
        :return:
        """
        if not in_file:
            logger.info("Nothing to render .. ")
            return

        env = Environment(loader=FileSystemLoader(os.path.dirname(os.path.realpath(in_file))), trim_blocks=True, lstrip_blocks=False)
        env.filters["lower_case_snake"] = Filters.lower_case_snake
        env.filters["conv_func_name"] = Filters.conv_func_name
        env.filters["conv_enum_name"] = Filters.conv_enum_name
        env.filters["remove_namespace_prefix"] = Filters.remove_namespace_prefix
        env.filters["strip_dbus_domain_prefix"] = Filters.strip_dbus_domain_prefix
        env.filters["conv_dbus_obj"] = Filters.conv_dbus_obj
        env.globals["get_ipc_ifaces"] = get_ipc_ifaces
        env.globals["get_unique_objects"] = get_unique_objects
        env.filters["conv_func_name_partial"] = Filters.conv_func_name_partial
        env.filters["extract_module_submodule"] = Filters.extract_module_submodule
        env.filters["conv_class_name"] = Filters.conv_enum_name
        env.globals["get_g_variant_type_api"] = get_g_variant_type_api
        env.globals["get_dbus_iface_user_prop_map"] = get_dbus_iface_user_prop_map
        env.globals["get_all_dbus_ifaces"] = get_all_dbus_ifaces
        env.globals["get_all_dbus_svc"] = get_all_dbus_svc
        env.globals["getConstStringDef"] = getConstStringDef
        env.globals["get_all_dbus_obj"] = get_all_dbus_obj
        env.globals["get_attr_id"] = getAttrDef
        env.filters["remove_namespace_from_type"] = Filters.remove_namespace_from_type
        env.filters["conv_lower_camel"] = Filters.conv_lower_camel

        out_f = os.path.join(out_dir, os.path.basename(in_file).rstrip(".jinja2"))
        tmp = env.get_template(os.path.basename(in_file))
        f = open(out_f, "w")
        f.write(tmp.render(**self.data))
        f.close()
        self.format_file_with_clang(out_f)

    @staticmethod
    def format_file_with_clang(outfile):
        """
        Use clang-format to align code as per Google standards
        :param outfile: File to format
        :return:
        """
        try:
            if sys.platform.startswith("win"):
                call([r"clang-format.exe", "-i", "-verbose", "-style=file", outfile])
            elif sys.platform.startswith("linux"):
                call([r"clang-format", "-i", "-verbose", "-style=file", outfile])
        except Exception as e:
            logger.info("Clang-formatting not applied ..")


