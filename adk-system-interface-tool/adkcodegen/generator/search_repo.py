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
            repr["is_array"] = True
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
        for lookup in ["properties", "methods"]:
            for key, prop in self.repo["dbus_info"][lookup].items():
                if prop["svc"] not in self.db:
                    self.db[prop["svc"]] = {}
                if prop["iface"] not in self.db[prop["svc"]]:
                    self.db[prop["svc"]][prop["iface"]] = {"properties": {}, "methods": {}}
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

    def lookup_property(self, prop=None):
        props_found = {}
        if prop:
            for repo_k, k_info in self.repo["dbus_info"]["properties"].items():
                if prop.lower() in k_info["name"].lower():
                    props_found[k_info["name"]] = k_info
                    props_found[k_info["name"]]["adk_map_key"] = repo_k
        return props_found

    def find_property(self, prop):
        for repo_k, k_info in self.repo["dbus_info"]["properties"].items():
            if prop.lower() == k_info["name"].lower():
                return k_info

    def lookup_method(self, meth=None):
        methods_found = {}
        if meth:
            for repo_k, k_info in self.repo["dbus_info"]["methods"].items():
                if meth.lower() in k_info["name"].lower():
                    methods_found[k_info["name"]] = deepcopy(k_info)
                    for arg_dict in [methods_found[k_info["name"]]["in_args"], methods_found[k_info["name"]]["out_args"]]:
                        for k in arg_dict:
                            is_array = arg_dict[k]["type_info"]["is_array"]
                            arg_dict[k]["type_info"] = {"cpp_type": arg_dict[k]["type_info"]["cpp_type"]}
                            if is_array:
                                arg_dict[k]["type_info"]["is_array"] = True
                    methods_found[k_info["name"]]["adk_map_key"] = repo_k
        return methods_found

    def find_method(self, meth):
        for repo_k, k_info in self.repo["dbus_info"]["methods"].items():
            if meth.lower() == k_info["name"].lower():
                for arg_dict in [k_info["in_args"], k_info["out_args"]]:
                    for k in arg_dict:
                        is_array = arg_dict[k]["type_info"]["is_array"]
                        arg_dict[k]["type_info"] = {"cpp_type": arg_dict[k]["type_info"]["cpp_type"]}
                        if is_array:
                            arg_dict[k]["type_info"]["is_array"] = True
                return k_info

    def list_all_svc(self):
        return list(self.db.keys())

    def list_all_ifaces(self):
        return list(itertools.chain(*[list(self.db[svc].keys()) for svc in self.db]))

    def list_interface_props(self, iface):
        for svc, svc_info in self.db.items():
            if iface in svc_info:
                return svc_info[iface]["properties"]

    def list_interface_methods(self, iface):
        for svc, svc_info in self.db.items():
            if iface in svc_info:
                return svc_info[iface]["methods"]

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
        9. Get type info
        """

        while True:
            print (options)
            try:
                option = int(input("Enter your choice : "))
            except Exception as e:
                print ("Invalid Input .. Try again")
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
                prop = input("Enter method to search : ")
                self.write_output(self.find_method(prop))
            elif option == 7:
                prop = input("Enter word in method to lookup : ")
                self.write_output(self.lookup_method(prop))
            elif option == 8:
                iface = input("Enter dbus interface to get methods for : ")
                self.write_output(self.list_interface_methods(iface))
            elif option == 9:
                type = input("Enter the type : ")
                try:
                    self.write_output(self.AdkTypes[type])
                except KeyError as e:
                    self.write_output("Invalid type specified")
            else:
                print("Invalid choice .. Try again")


def main():
    ui = UserInterfaceCreator(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "repo", "repo.json"))
    ui.menu()


if __name__ == "__main__":
    main()

