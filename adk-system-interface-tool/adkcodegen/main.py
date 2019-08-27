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
import shutil
import logging
from collections import OrderedDict
from .generator.parser import JsonParser
from .generator.renderer import Renderer
from .generator.utils import getConstStringAttr


logger = logging.getLogger('adk_code_generator')
logger.setLevel(logging.DEBUG)

# create formatter and add it to the handlers
formatter = logging.Formatter('%(asctime)s - %(name)s - %(levelname)s - %(message)s')

# create file handler which logs even debug messages
fh = logging.FileHandler('adk_code_generator.log')
fh.setLevel(logging.INFO)
fh.setFormatter(formatter)
logger.addHandler(fh)

# create console handler with a higher log level
ch = logging.StreamHandler()
ch.setLevel(logging.INFO)
ch.setFormatter(formatter)
logger.addHandler(ch)


def generate_attr_strings(types, out):
    """
    Generate string var names for only member types
    :param types: Types dict
    :param out: Output dict
    :return: None
    """
    for tp, tp_info in types.items():
        for member in tp_info.members.keys():
            if member not in out:
                out[member] = getConstStringAttr(member)


def generate_attr_strings_user_props(iface_def, out):
    for ifname, iface in iface_def.items():
        for prop in iface.properties:
            if prop.name not in out:
                out[prop.name] = getConstStringAttr(prop.name)


def generate(user_json="UserInterfaces.json", out_dir="out"):
    """
    Generate interface handlers and attribute classes
    :param user_json: Location of user json files
    :param out_dir: The output directory
    :return:
    """
    try:
        if not os.path.exists(user_json):
            logger.error("Invalid file specified")
            return

        if not os.path.exists(out_dir):
            os.mkdir(os.path.realpath(out_dir))

        template_dir = os.path.join(os.path.dirname(os.path.abspath(__file__)), "templates")

        if not os.path.exists(template_dir):
            logger.error("Templates not found")
            return

        p = JsonParser(app_json=user_json, adk_map_json=os.path.join(os.path.dirname(os.path.abspath(__file__)), "repo", "repo.json"))
        iface_def = p.parse()
        iface_def = OrderedDict(sorted(iface_def.items(), key=lambda x: x[0]))
        sorted_types = p.sort_type_dependencies()
        attr_strings = OrderedDict()
        generate_attr_strings(sorted_types, attr_strings)
        attr_strings = OrderedDict(sorted(attr_strings.items(), key=lambda x: x[0]))
        generate_attr_strings_user_props(iface_def, attr_strings)
        attr_strings.update(OrderedDict(sorted(attr_strings.items(), key=lambda x: x[0])))

        renderer = Renderer(iface_def=iface_def, adk_types=sorted_types, attr_strings=attr_strings)

        for in_f in ["interface_handlers.cc.jinja2", "interface_handlers.h.jinja2", "attribute_classes.h.jinja2",
                     "adk_system_interface.cc.jinja2", "adk_system_interface.h.jinja2",
                     "attribute_strings.h.jinja2"]:
            try:
                logger.debug("Rendering %s ... " % in_f)
                renderer.render(os.path.join(template_dir, in_f), out_dir)
            except Exception as e:
                logger.error("Failed to process %s with exception %s" % (in_f, str(e)))
                import traceback
                traceback.print_exc()

        try:
            shutil.copy2(os.path.join(template_dir, "CMakeLists.txt"), out_dir)
        except Exception as e:
            logger.error("Failed to copy CMakeLists.txt to out dir with ex %s" % str(e))

        for in_f in ["dbus.h.jinja2", "dbus.cc.jinja2", "dbus_strings.h.jinja2"]:
            try:
                if not os.path.exists(os.path.join(out_dir, "internal_api")):
                    os.mkdir(os.path.join(out_dir, "internal_api"))
                logger.debug("Rendering %s ... " % in_f)
                renderer.render(os.path.join(template_dir, in_f), os.path.join(out_dir, "internal_api"))
            except Exception as e:
                logger.error("Failed to process %s with exception %s" % (in_f, str(e)))

        try:
            shutil.copyfile(os.path.join(template_dir, "CMakeLists_internal_api.txt"),
                            os.path.join(out_dir, "internal_api", "CMakeLists.txt"))
        except Exception as e:
            logger.error("Failed to copy CMakeLists.txt to out dir with ex %s" % str(e))

    except Exception as ex:
        logger.error("Error occured %s" % str(ex))


def main():
    import argparse
    parser = argparse.ArgumentParser(description='ADK interface Code generator')
    parser.add_argument("--user-json",
                        dest="user_json",
                        action="store",
                        default="UserInterfaces.json",
                        help="json file with user interface definitions")

    parser.add_argument("--out-dir",
                        dest="out_dir",
                        action="store",
                        default="out",
                        help="Output directory")

    args = parser.parse_args()
    generate(user_json=args.user_json, out_dir=args.out_dir)


if __name__ == "__main__":
    main()



