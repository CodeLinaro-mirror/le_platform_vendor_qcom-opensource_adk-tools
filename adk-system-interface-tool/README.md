# adk-system-interface

Tool that generates c++ code which provides IPC agnostic APIs that any user agent
should call to read and update the user settings

### Dependencies ###
* Python3.5 is preferred, not validated against other versions.
* The tool checks for Jinja2 module. If not present the tool tries to install
  the module.
* The tool checks for clang-format(>=5). If not present the generated code is
  not formatted according to clang-formatting

### Set up the environment ###
```
cd WORKSPACE_PATH/vendor/qcom/opensource/adk-tools/adk-system-interface-tool
virtualenv -p python3.5 venv
source venv/bin/activate
```

### Installations
The tool once installed provides three utilitiles
1. Create-repo - for generating internal repo.json that is used as a master
  database to expose user settings and adk-map keys
2. adk-find - A menu app that exposes the interfaces, properties, their types
  and keys
3. adk-codegen - Tool to generate c++ code from JSON input and Jinja2 templates.

```
pip install adkcodegen-1.0-py3-none-any.whl .
```

### Usage instructions ###
* create-repo

```
$ create-repo --help
usage: create-repo [-h] [--xml-dir XML_PATH] [--debug]

ADK interface Repository creator

optional arguments:
  -h, --help          show this help message and exit
  --xml-dir XML_PATH  Location of xmls with dbus interface definitions
  --debug             Enable debug logs

```

* adk-find menu
```
$ adk-find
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
```

* adk-codegen help

```
$ adk-codegen --help
usage: adk-codegen [-h] [--user-json USER_JSON] [--out-dir OUT_DIR]

ADK interface Code generator

optional arguments:
  -h, --help            show this help message and exit
  --user-json USER_JSON
                        json file with user interface definitions
  --out-dir OUT_DIR     Output directory

```

The --user-json option should be filled and provided by the user for generation.

--out-dir is optional and if not provided by the user the tool generates code
in the out folder of current directory.

### Current Support
* The tool currently supports all basic types for properties Read and Update.
* Arrays of basic types for properties Read and Update.
* Parsing complex types like array of basic types, a{sv}, array of a{sv},
  recursive a{sv} are also supported
* InterfacesAdded and PropertiesChanged signals for all services are subscribed
  for and the responses are parsed.

### Limitations
* The tool currently takes a single user JSON file as input. All the properties
  and method mappings required should be provided in that single file.
* Parsing of complex structures like (ssxquua{si}ns) is not supported.
* ListEffects method output is also treated similar to a structure even though
  it is a{ss} and is not supported in the current tool
* Signal matching and parsing for signals other than InterfacesAdded and
  PropertiesChanged is not supported.
* Encoding any type of complex structures other than array of basic types is not
  supported.

A sample code is provided in this project and all the instructions are in the
README.md file of the code-sample folder.
