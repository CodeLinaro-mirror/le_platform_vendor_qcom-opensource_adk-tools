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
import os
import logging
import itertools
from copy import deepcopy

from .create_repo import TypeDescriptor, Type, DBusTypes


FORMAT = '%(asctime)-15s %(message)s'
logging.basicConfig(format=FORMAT)

logger = logging.getLogger("SearchRepository")
logger.setLevel(logging.INFO)


class UserType(Type):
    def __repr__(self):
        repr = {}
        repr["cpp_type"] = self.cpp_type
        if self.desc.is_array:
            repr["cpp_type"] = "std::vector<%s>" % self.cpp_type
        if len(self.members) > 0:
            repr["members"] = self.members
        return pprint.pformat(repr, indent=4)


class UserInterfaceCreator:
    def __init__(self, repo_json="repo.json"):

        assert os.path.exists(repo_json), "Repo not found"
        with open(repo_json, encoding='utf-8', errors='ignore') as json_data:
            self.repo = json.load(json_data, strict=False)
        self.ctx = {}
        self.AdkTypes = {}
        self.db = {}
        self.build_types()
        self.build_db()

    def build_types(self):
        for tp, tp_info in self.repo["Types"].items():
            if tp in self.AdkTypes:
                logger.debug("%s already found .. Ignoring this instance .. check" % tp)
                continue
            try:
                members = {}
                for m_name, m_info in tp_info["members"].items():
                    members[m_name] = UserType(desc=TypeDescriptor(**m_info["desc"]),
                                               cpp_type=m_info["desc"]["cpp_type"],
                                               description=m_info["description"])
                self.AdkTypes[tp] = UserType(desc=TypeDescriptor(**tp_info["desc"]),
                                             cpp_type=tp_info["desc"]["cpp_type"],
                                             description=tp_info["description"], members=members)
            except Exception as e:
                logger.error("Failed to get type %s" % e)

    def build_db(self):
        for lookup in ["properties", "methods", "signals"]:
            for key, prop in self.repo["dbus_info"][lookup].items():
                if prop["svc"] not in self.db:
                    self.db[prop["svc"]] = {}
                if prop["iface"] not in self.db[prop["svc"]]:
                    self.db[prop["svc"]][prop["iface"]] = {"properties": {}, "methods": {}, "signals": {}}
                if prop["name"] not in self.db[prop["svc"]][prop["iface"]][lookup]:
                    self.db[prop["svc"]][prop["iface"]][lookup][prop["name"]] = prop
                    self.db[prop["svc"]][prop["iface"]][lookup][prop["name"]]["adk_map_key"] = key

    def add_iface(self, iface):
        if iface not in self.ctx:
            self.ctx[iface] = {}
        else:
            logger.info("%s already present" % iface)

    def commit(self, file):
        try:
            json.dumps(self.curr_ctx, file)
        except Exception as e:
            logger.error('Failed to commit with exception %s' % str(e))

    def add_property(self, prop, adk_map_key, iface, description=None):
        if iface not in self.ctx:
            logger.error("%s not present .. adding" % iface)
            self.ctx[iface] = {}

        if prop in self.ctx[iface]:
            logger.error("%s already present in %s" % (prop, iface))
            return

        if adk_map_key not in self.repo:
            logger.error("%s not found in repo" % adk_map_key)

        self.ctx[iface][prop] = (adk_map_key, description)

    @staticmethod
    def property_dump(prop_info):
        keys = ("adk_map_key", "name", "access", "description", "supported", "svc", "iface", "obj_path")
        out = dict((k, prop_info[k]) for k in keys)
        out["type"] = prop_info["type_info"]["cpp_type"]
        if prop_info["type_info"]["is_array"]:
            out["type"] = "std::vector<%s>" % out["type"]
        return out

    @staticmethod
    def method_dump(method_info):
        out = deepcopy(method_info)
        out = {k: out[k] for k in ("name", "svc", "obj_path", "iface", "in_args", "out_args")}
        for arg_dict in [out["in_args"], out["out_args"]]:
            for k in arg_dict:
                if arg_dict[k]["type_info"]["is_array"]:
                    arg_dict[k]["type_info"]["cpp_type"] = "std::vector<%s>" % arg_dict[k]["type_info"]["cpp_type"]
                arg_dict[k]["type"] = arg_dict[k]["type_info"]["cpp_type"]
                arg_dict[k].pop("type_info")
        return out

    @staticmethod
    def signal_dump(signal_info):
        out = deepcopy(signal_info)
        out = {k: out[k] for k in ("name", "svc", "obj_path", "iface", "args")}
        for arg, arg_info in out["args"].items():
            if arg_info["type_info"]["is_array"]:
                arg_info["type_info"]["cpp_type"] = "std::vector<%s>" % arg_info["type_info"]["cpp_type"]
            arg_info["type"] = arg_info["type_info"]["cpp_type"]
            arg_info.pop("type_info")
        return out

    @staticmethod
    def process_lookup_result(dbus_info):
        out = []
        for svc, svc_info in dbus_info.items():
            for obj_path, obj_info in svc_info.items():
                for iface, iface_info in obj_info.items():
                    out += list(iface_info.values())
        return out

    def lookup_property(self, prop=None, exact=False):
        props_found = {}
        if prop:
            for repo_k, k_info in self.repo["dbus_info"]["properties"].items():
                if (not exact and (prop.lower() in k_info["name"].lower())) or (
                        exact and (prop.lower() == k_info["name"].lower())):
                    if k_info["svc"] not in props_found:
                        props_found[k_info["svc"]] = {}
                    if k_info["obj_path"] not in props_found[k_info["svc"]]:
                        props_found[k_info["svc"]][k_info["obj_path"]] = {}
                    if k_info["iface"] not in props_found[k_info["svc"]][k_info["obj_path"]]:
                        props_found[k_info["svc"]][k_info["obj_path"]][k_info["iface"]] = {}
                    props_found[k_info["svc"]][k_info["obj_path"]][k_info["iface"]][k_info["name"]] = self.property_dump(k_info)
        return self.process_lookup_result(props_found)

    def find_property(self, prop):
        return self.lookup_property(prop, exact=True)

    def lookup_method(self, meth=None, exact=False):
        methods_found = {}
        if meth:
            for repo_k, k_info in self.repo["dbus_info"]["methods"].items():
                if (not exact and (meth.lower() in k_info["name"].lower())) or (
                        exact and (meth.lower() == k_info["name"].lower())):
                    if k_info["svc"] not in methods_found:
                        methods_found[k_info["svc"]] = {}
                    if k_info["obj_path"] not in methods_found[k_info["svc"]]:
                        methods_found[k_info["svc"]][k_info["obj_path"]] = {}
                    if k_info["iface"] not in methods_found[k_info["svc"]][k_info["obj_path"]]:
                        methods_found[k_info["svc"]][k_info["obj_path"]][k_info["iface"]] = {}
                    methods_found[k_info["svc"]][k_info["obj_path"]][k_info["iface"]][k_info["name"]] = self.method_dump(k_info)
                    methods_found[k_info["svc"]][k_info["obj_path"]][k_info["iface"]][k_info["name"]]["adk_map_key"] = repo_k
        return self.process_lookup_result(methods_found)

    def find_method(self, meth):
        return self.lookup_method(meth, exact=True)

    def lookup_signal(self, sig=None, exact=False):
        signals_found = {}
        if sig:
            for repo_k, k_info in self.repo["dbus_info"]["signals"].items():
                if (not exact and (sig.lower() in k_info["name"].lower())) or (
                        exact and (sig.lower() == k_info["name"].lower())):
                    if k_info["svc"] not in signals_found:
                        signals_found[k_info["svc"]] = {}
                    if k_info["obj_path"] not in signals_found[k_info["svc"]]:
                        signals_found[k_info["svc"]][k_info["obj_path"]] = {}
                    if k_info["iface"] not in signals_found[k_info["svc"]][k_info["obj_path"]]:
                        signals_found[k_info["svc"]][k_info["obj_path"]][k_info["iface"]] = {}
                    signals_found[k_info["svc"]][k_info["obj_path"]][k_info["iface"]][k_info["name"]] = self.signal_dump(k_info)
                    signals_found[k_info["svc"]][k_info["obj_path"]][k_info["iface"]][k_info["name"]]["adk_map_key"] = repo_k
        return self.process_lookup_result(signals_found)

    def find_signal(self, sig):
        return self.lookup_signal(sig, exact=True)

    def list_all_svc(self):
        return list(self.db.keys())

    def list_all_ifaces(self):
        out = {}
        for svc, svc_info in self.db.items():
            out[svc] = list(svc_info.keys())
        return out

    def list_interface_props(self, iface):
        out = {}
        for svc, svc_info in self.db.items():
            if iface in svc_info:
                out[svc] = {prop: self.property_dump(prop_info) for prop, prop_info in
                            svc_info[iface]["properties"].items()}
        return list(out.values())

    def list_interface_methods(self, iface):
        out = {}
        for svc, svc_info in self.db.items():
            if iface in svc_info:
                out[svc] = {prop: self.method_dump(prop_info) for prop, prop_info in
                            svc_info[iface]["methods"].items()}
                return list(out.values())

    def list_interface_signals(self, iface):
        out = {}
        for svc, svc_info in self.db.items():
            if iface in svc_info:
                out[svc] = {prop: self.signal_dump(prop_info) for prop, prop_info in
                            svc_info[iface]["signals"].items()}
        return list(out.values())

    def list_all_keys(self):
        return {
            "properties": [self.property_dump(prop_info) for prop, prop_info in self.repo["dbus_info"]["properties"].items()],
            "methods": [self.method_dump(method_info) for method, method_info in self.repo["dbus_info"]["methods"].items()],
            "signals": [self.signal_dump(signal_info) for signal, signal_info in self.repo["dbus_info"]["signals"].items()]
               }

    def write_output(self, out):
        pprint.pprint(out, indent=4)
        print("\n" + "*" * 150)

    def menu(self):
        options = """
        0. Exit
        1. List services
        2. List Interfaces
        3. Find property
        4. Search Property containing word
        5. List Properties of Interface
        6. Find method
        7. Search method containing word
        8. List Methods of Interface
        9. Find Signal
        10. Search signal containing a word
        11. List Signals of Interface
        12. Get type info
        13. List All keys
        """

        while True:
            print(options)
            try:
                option = int(input("Enter your choice : "))
            except Exception as e:
                print("Invalid Input .. Try again")
                continue

            if option == 0:
                break
            elif option == 1:
                self.write_output(self.list_all_svc())
            elif option == 2:
                self.write_output(self.list_all_ifaces())
            elif option == 3:
                prop = input("Enter property to search : ")
                self.write_output(self.find_property(prop))
            elif option == 4:
                prop = input("Enter word in property to lookup : ")
                self.write_output(self.lookup_property(prop))
            elif option == 5:
                iface = input("Enter dbus interface to get properties for : ")
                self.write_output(self.list_interface_props(iface))
            elif option == 6:
                method = input("Enter method to search : ")
                self.write_output(self.find_method(method))
            elif option == 7:
                method = input("Enter word in method to lookup : ")
                self.write_output(self.lookup_method(method))
            elif option == 8:
                iface = input("Enter dbus interface to get methods for : ")
                self.write_output(self.list_interface_methods(iface))
            elif option == 9:
                sig = input("Enter signal to search : ")
                self.write_output(self.find_signal(sig))
            elif option == 10:
                sig = input("Enter word in method to lookup : ")
                self.write_output(self.lookup_signal(sig))
            elif option == 11:
                iface = input("Enter dbus interface to get signals for : ")
                self.write_output(self.list_interface_signals(iface))
            elif option == 12:
                type = input("Enter the type : ")
                try:
                    self.write_output(self.AdkTypes[type])
                except KeyError as e:
                    self.write_output("Invalid type specified")
            elif option == 13:
                self.write_output(self.list_all_keys())
            else:
                print("Invalid choice .. Try again")


def main():
    ui = UserInterfaceCreator(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "repo", "repo.json"))
    ui.menu()


if __name__ == "__main__":
    main()

